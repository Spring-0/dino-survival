"""Discover tools on a local Unreal MCP server without invoking them."""

import argparse
from http.client import HTTPConnection, HTTPException
import json
from time import monotonic


class Probe:
    def __init__(self, port):
        self.port = port
        self.headers = {
            "Accept": "application/json, text/event-stream",
            "Content-Type": "application/json",
        }

    def post(self, method, request_id=None, params=None):
        message = {"jsonrpc": "2.0", "method": method}
        if request_id is not None:
            message["id"] = request_id
        if params is not None:
            message["params"] = params

        connection = HTTPConnection("127.0.0.1", self.port, timeout=5)
        try:
            connection.request("POST", "/mcp", json.dumps(message), self.headers)
            response = connection.getresponse()
            if response.status != (202 if request_id is None else 200):
                raise ValueError(f"{method} returned HTTP {response.status}.")
            if request_id is None:
                return None

            session = response.getheader("Mcp-Session-Id")
            if session:
                self.headers["Mcp-Session-Id"] = session
            if response.headers.get_content_type() == "text/event-stream":
                reply = self.stream_reply(response, request_id)
            else:
                reply = json.loads(response.read())
            if reply.get("id") != request_id or "result" not in reply:
                error = reply.get("error", {})
                raise ValueError(f"{method} failed: {error.get('message', 'invalid reply')}")
            return reply["result"]
        finally:
            connection.close()

    @staticmethod
    def stream_reply(response, request_id):
        data = []
        deadline = monotonic() + 10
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
                    return reply
                data.clear()
        raise ValueError("No matching MCP response in the event stream.")

    def discover(self):
        hello = self.post(
            "initialize",
            1,
            {
                "protocolVersion": "2025-03-26",
                "capabilities": {},
                "clientInfo": {"name": "ArkScale MCP probe", "version": "0.1"},
            },
        )
        self.headers["MCP-Protocol-Version"] = hello["protocolVersion"]
        self.post("notifications/initialized")
        tools = []
        params = {}
        for request_id in range(2, 22):
            page = self.post("tools/list", request_id, params)
            tools.extend(tool["name"] for tool in page["tools"])
            cursor = page.get("nextCursor")
            if not cursor:
                return {"server": hello["serverInfo"], "tools": sorted(tools)}
            params = {"cursor": cursor}
        raise ValueError("Tool discovery exceeded 20 pages.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8000)
    args = parser.parse_args()
    try:
        result = Probe(args.port).discover()
        if not result["tools"]:
            raise ValueError("The server reported an empty tool catalog.")
    except (OSError, HTTPException, ValueError, KeyError, TypeError, AttributeError) as error:
        parser.exit(1, f"MCP discovery failed: {error}\n")
    print(json.dumps(result, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())