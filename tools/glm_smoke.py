"""Try one fixed prompt on Runpod's hosted GLM-5.3 API."""

import argparse
from http.client import HTTPSConnection, HTTPException
import json
import os

HOST = "api.runpod.ai"
ENDPOINT = "/v2/b1dd8hy2hqo1nb/openai/v1/chat/completions"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--send", action="store_true", help="Send one billable request")
    args = parser.parse_args()
    if not args.send:
        print(f"Dry run: https://{HOST}{ENDPOINT}, glm-5.3, fixed synthetic prompt.")
        print("Use --send with RUNPOD_API_KEY set after approving one request.")
        return 0
    api_key = os.environ.get("RUNPOD_API_KEY", "").strip()
    if not api_key:
        parser.exit(2, "Set RUNPOD_API_KEY in the local environment.\n")

    payload = {
        "model": "glm-5.3",
        "messages": [{"role": "user", "content": "Reply with the single word READY."}],
        "max_tokens": 128,
        "reasoning_effort": "low",
    }
    connection = HTTPSConnection(HOST, timeout=45)
    try:
        connection.request(
            "POST",
            ENDPOINT,
            body=json.dumps(payload),
            headers={"Authorization": f"Bearer {api_key}", "Content-Type": "application/json"},
        )
        response = connection.getresponse()
        if response.status != 200:
            parser.exit(1, f"Runpod returned HTTP {response.status}.\n")
        result = json.loads(response.read())
        content = result["choices"][0]["message"]["content"]
    except (OSError, HTTPException, ValueError, TypeError, KeyError, IndexError) as error:
        parser.exit(1, f"Model request failed ({type(error).__name__}).\n")
    finally:
        connection.close()

    if not isinstance(content, str) or content.strip().upper() != "READY":
        parser.exit(1, "API responded, but the smoke test expected READY.\n")
    print("GLM-5.3 replied READY.")
    usage = result.get("usage")
    if isinstance(usage, dict) and isinstance(usage.get("total_tokens"), int):
        print(f"Reported tokens: {usage['total_tokens']}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())