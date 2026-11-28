---
name: arkscale-review-gates
description: Prepare or review an ArkScale candidate for a human merge decision, including Phase 0 editor smoke evidence, binary asset review, QA results, and audit records.
---

Read [the roadmap](../../../docs/roadmap.md) for gate definitions and the current phase.

- Bind the ticket, scope, evidence, and review verdict to the candidate commit and tested Unreal build. Record the base and new head after changes. Re-run affected checks and renew the final decision against the new head.
- Inspect the actual changed package list. For Unreal assets, use editor diff or a designer inspection and capture the runtime result where relevant. A Git LFS pointer alone cannot establish asset correctness.
- Record failed, blocked, and inapplicable checks explicitly. A tool crash, missing artifact, skipped required test, or unresolved blocker leaves the candidate unapproved. Keep failed attempts in the ledger after a retry.
- Record a compact summary of actions and evidence with the gate outcome. Keep raw logs, prompts, and captures local until reviewed for secrets and redistribution.
- The reviewer assesses an immutable candidate with read-only access. The QA role reports observed behavior. A human records sign-off and merges.
