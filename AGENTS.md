# ArkScale

Read [the roadmap](docs/roadmap.md) for the current phase and its exit criteria. Phase 0 is infrastructure only. Start gameplay work after the human records the Phase 0 decision.

Work one targeted implementation milestone at a time. Define a playable or testable outcome and its acceptance criteria before editing. Split each milestone into small, independently verifiable changes. Keep later systems in the roadmap until their milestone begins.

Manage the context budget by reading only the relevant specifications, files, and log excerpts. Leave room to build and verify the active change. Before a context reset, record the current candidate, checks completed, and next unfinished step in the task or review record.

The first playable build for the user is a controllable character in a small 3D map with a basic inventory. One pickup is enough to demonstrate the inventory.

The project uses original specifications, source, art, text, branding, and UI. Use publicly documented Unreal interfaces and approved black-box observations of normal gameplay when evaluating genre mechanics. Implementation and QA consume reviewed ArkScale specifications. Use the clean-room skill when deciding whether reference material belongs in the project.

Each scoped change has a dedicated branch or worktree and independently reviewable commits. The editor belongs to one writer at a time. Reviewers and QA report findings against a specific candidate commit. The human owns design approval and the merge decision.

Repository skills live under `.agents/skills`. Use the gate skill to prepare or review a candidate, the editor and UI skill for Unreal changes, and the clean-room skill for mechanics research or source intake.

Use [arkscale-brief-reports](.agents/skills/arkscale-brief-reports/SKILL.md) for every human-facing report. Keep reports to 200 words or fewer.
