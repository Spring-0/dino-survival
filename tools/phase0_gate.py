"""Check the current Phase 0 candidate and append the verdict to a local ledger."""

import argparse
from datetime import datetime, timezone
import hashlib
import json
from pathlib import Path
import subprocess
from uuid import uuid4

GATES = ("scope", "build", "asset_review", "fixture_qa", "human_approval")


def git(root, *args):
    result = subprocess.run(
        ["git", "-C", str(root), *args], capture_output=True, text=True
    )
    if result.returncode:
        raise ValueError(result.stderr.strip() or f"Git command failed: {args[0]}")
    return result.stdout.strip()


def audit_file(directory, filename):
    if not isinstance(filename, str) or not filename:
        raise ValueError("Evidence must name a file in the audit directory.")
    path = (directory / filename).resolve()
    if path.parent != directory or not path.is_file():
        raise ValueError(f"Missing or invalid audit file: {filename}")
    if path.stat().st_size == 0:
        raise ValueError(f"Empty audit file: {filename}")
    return path


def sha256(path):
    with path.open("rb") as source:
        return hashlib.file_digest(source, "sha256").hexdigest()


def check(root, directory, manifest_name):
    event = {
        "timestamp": datetime.now(timezone.utc).isoformat(),
        "run_id": uuid4().hex,
        "action": "phase0_gate",
        "manifest": manifest_name,
        "status": "blocked",
        "evidence": {},
    }
    try:
        event["candidate"] = git(root, "rev-parse", "--verify", "HEAD")
        event["base"] = git(root, "rev-parse", "--verify", "refs/heads/main")
        if event["candidate"] == event["base"]:
            raise ValueError("Use a candidate branch with a change beyond main.")
        git(root, "merge-base", "--is-ancestor", event["base"], event["candidate"])
        if git(root, "status", "--porcelain", "--untracked-files=all"):
            raise ValueError("Commit candidate changes before running the gate.")

        manifest = audit_file(directory, manifest_name)
        event["manifest_sha256"] = sha256(manifest)
        records = json.loads(manifest.read_text(encoding="utf-8-sig"))
        if not isinstance(records, dict) or any(
            records.get(ref) != event[ref] for ref in ("candidate", "base")
        ):
            raise ValueError("Manifest must match the current candidate and main SHAs.")
        decisions = records.get("gates")
        if not isinstance(decisions, dict):
            raise ValueError("Manifest must contain gate decisions.")

        for gate in GATES:
            decision = decisions.get(gate)
            if not isinstance(decision, dict) or decision.get("status") != "pass":
                raise ValueError(f"Gate needs a pass: {gate}")
            evidence = audit_file(directory, decision.get("evidence"))
            if evidence in (manifest, (directory / "audit.jsonl").resolve()):
                raise ValueError(f"Gate needs a separate evidence file: {gate}")
            event["evidence"][gate] = {"file": evidence.name, "sha256": sha256(evidence)}
        event["status"] = "ready_for_human_merge"
    except (OSError, ValueError) as error:
        event["reason"] = str(error)
    return event


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("manifest", help="Manifest filename in .local/audit")
    args = parser.parse_args()
    try:
        root = Path(git(Path.cwd(), "rev-parse", "--show-toplevel")).resolve()
        directory = root / ".local" / "audit"
        directory.mkdir(parents=True, exist_ok=True)
        directory = directory.resolve()
        event = check(root, directory, args.manifest)
        with (directory / "audit.jsonl").open("a", encoding="utf-8") as ledger:
            ledger.write(json.dumps(event) + "\n")
    except (OSError, ValueError) as error:
        parser.exit(2, f"Gate could not record a result: {error}\n")
    print(json.dumps(event, indent=2))
    return 0 if event["status"] == "ready_for_human_merge" else 1


if __name__ == "__main__":
    raise SystemExit(main())