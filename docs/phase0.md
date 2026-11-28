# Phase 0 setup and review

## Review queue

| Item | Decision |
| --- | --- |
| Epic UE 5.8 | Approve the Launcher download and review its terms. Use Unreal MCP and All Toolsets in the disposable fixture. |
| soft-ue-cli | Review a pinned release and its dependencies only if Epic’s toolsets miss a required widget operation. |
| Zymis, Aura, REA | Defer. Phase 0 has no dependency on them. |

## Editor smoke

1. Start Unreal MCP on demand in the fixture with `ModelContextProtocol.StartServer 8000`. Leave Tool Search on.
2. Run `py -3.12 tools/unreal_mcp_probe.py`. Review the advertised tools and discover the relevant toolsets.
3. Review [the proposed config](examples/unreal-mcp.toml) before copying it to `.codex/config.toml`. In Codex, verify `/mcp`, query selection, then approve cube spawn and Widget Blueprint operations individually.
4. Save, reopen, capture evidence, and stop the server.

[Unreal MCP setup](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor?application_version=5.8) · [Codex MCP configuration](https://developers.openai.com/codex/mcp)

## Agent and LLM orchestration

Human-approved scope → Codex author → separate read-only reviewer → fixture QA → gate → human merge. Run roles in separate sessions for Phase 0. The gate checks evidence and candidate identity. It does not launch models or merge. Trial Zymis later only if coordinating recurring runs becomes costly.

### Gate input

From the candidate worktree, put the manifest and its evidence in `.local/audit/`. Use the current `main` and candidate SHA. Reference a local text report or log per gate. Attach captures through the relevant report. The human writes the approval evidence after inspecting the candidate.

```json
{
  "candidate": "<candidate commit SHA>",
  "base": "<main commit SHA>",
  "gates": {
    "scope": {"status": "pass", "evidence": "scope.md"},
    "build": {"status": "pass", "evidence": "build.log"},
    "asset_review": {"status": "pass", "evidence": "review.md"},
    "fixture_qa": {"status": "pass", "evidence": "qa.md"},
    "human_approval": {"status": "pass", "evidence": "approval.md"}
  }
}
```

Run `py -3.12 tools/phase0_gate.py phase0.json`. Exit 0 records readiness for a human merge. Exit 1 records a block. Exit 2 indicates the script could not record a verdict. The ledger is `.local/audit/audit.jsonl`. Keep one gate writer per worktree.

## Optional GLM-5.3 API trial

Use Runpod’s hosted API for a second-reviewer experiment. It offers a 262K context and lists $0.77 input and $2.42 output per million tokens. Runpod’s self-host recipe starts at 8× H200. Z.ai’s direct API supports up to 1M context, which this review workflow does not require. [Runpod GLM-5.3](https://www.runpod.io/models/zai-org-glm-5-3) · [Z.ai GLM-5.3](https://docs.z.ai/guides/llm/glm-5.3)

The [official Playground](https://www.runpod.io/models/zai-org-glm-5-3) is the shortest interactive route. To verify API access, set `RUNPOD_API_KEY` locally and run `py -3.12 tools/glm_smoke.py --send` after approving a billable request. It sends one fixed synthetic prompt. Without `--send`, it runs offline. After connectivity is proven, compare confirmed findings and cost on a human-approved diff before making GLM a recurring reviewer.