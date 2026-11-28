"""Call one tool on a local Unreal MCP server and print the JSON result.

Discovery helpers:
  unreal_mcp_call.py --list-toolsets
  unreal_mcp_call.py --describe-toolset NAME
Invocation:
  unreal_mcp_call.py --toolset NAME --tool NAME --args '{"json":"args"}'
"""

import argparse
from http.client import HTTPConnection, HTTPException
import json
from time import monotonic


class Client:
    def __init__(self, port):
        self.port = port
        self.headers = {
            "Accept": "application/json, text/event-stream",
            "Content-Type": "application/json",
        }
        hello = self.post(
            "initialize",
            1,
            {
                "protocolVersion": "2025-03-26",
                "capabilities": {},
                "clientInfo": {"name": "ArkScale MCP caller", "version": "0.1"},
            },
        )
        self.headers["MCP-Protocol-Version"] = hello["protocolVersion"]
        self.post("notifications/initialized")

    def post(self, method, request_id=None, params=None):
        message = {"jsonrpc": "2.0", "method": method}
        if request_id is not None:
            message["id"] = request_id
        if params is not None:
            message["params"] = params
        connection = HTTPConnection("127.0.0.1", self.port, timeout=120)
        try:
            connection.request("POST", "/mcp", json.dumps(message), self.headers)
            response = connection.getresponse()
            if response.status != (202 if request_id is None else 200):
                raise ValueError(f"{method} returned HTTP {response.status}.")
            session = response.getheader("Mcp-Session-Id")
            if session:
                self.headers["Mcp-Session-Id"] = session
            if request_id is None:
                return None
            if response.headers.get_content_type() == "text/event-stream":
                reply = self.stream_reply(response, request_id)
            else:
                reply = json.loads(response.read())
            if reply.get("id") != request_id or ("result" not in reply and request_id is not None):
                error = reply.get("error", {})
                raise ValueError(f"{method} failed: {error.get('message', 'invalid reply')}")
            return reply.get("result")
        finally:
            connection.close()

    @staticmethod
    def stream_reply(response, request_id):
        data = []
        deadline = monotonic() + 115
        while monotonic() < deadline:
            line = response.readline()
            if not line:
                break
            line = line.decode("utf-8").rstrip("\r\n")
            if line.startswith("data:"):
                data.append(line[5:].lstrip(" "))
            elif not line and data:
                reply = json.loads("\n".join(data))
                if reply.get("id") == request_id:
                    return reply.get("result", reply)
                data.clear()
        raise ValueError("No matching MCP response in the event stream.")

    def next_id(self):
        self._id = getattr(self, "_id", 1) + 1
        return self._id


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8000)
    parser.add_argument("--list-toolsets", action="store_true")
    parser.add_argument("--describe-toolset")
    parser.add_argument("--toolset")
    parser.add_argument("--tool")
    parser.add_argument("--args", default="{}")
    args = parser.parse_args()
    try:
        client = Client(args.port)
        if args.list_toolsets:
            result = client.post("tools/call", client.next_id(), {"name": "list_toolsets", "arguments": {}})
        elif args.describe_toolset:
            result = client.post(
                "tools/call",
                client.next_id(),
                {"name": "describe_toolset", "arguments": {"toolset_name": args.describe_toolset}},
            )
        elif args.toolset and args.tool:
            result = client.post(
                "tools/call",
                client.next_id(),
                {
                    "name": "call_tool",
                    "arguments": {
                        "toolset_name": args.toolset,
                        "tool_name": args.tool,
                        "arguments": json.loads(args.args),
                    },
                },
            )
        else:
            parser.exit(2, "Choose --list-toolsets, --describe-toolset, or --toolset with --tool.\n")
        print(json.dumps(result, indent=2))
    except (OSError, HTTPException, ValueError, KeyError, TypeError, json.JSONDecodeError) as error:
        parser.exit(1, f"MCP call failed: {error}\n")


if __name__ == "__main__":
    raise SystemExit(main())
