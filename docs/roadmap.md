# Windows setup and implementation roadmap

The repository starts with planning documents and shared skills. Phase 0 is pending. The installation and smoke-test steps below are the work to perform next.

## Ordered Windows setup

| Step | Install and configure | Working result and fallback |
| --- | --- | --- |
| 1. Git baseline | Verify Git for Windows and install Git LFS if `git lfs version` fails. Run `git lfs install --local`. Review the repository guidance and ignore rules and commit the planning baseline on `main`. Keep Unreal packages in LFS and generated files outside Git. Create `codex/phase-0-smoke` from the baseline. With a hosted remote, set access controls for `main` and check LFS storage quotas before expanding asset intake. | A clean status after the baseline commit. A fixture package matches the LFS attributes, and a fresh checkout can materialize and open it once the smoke branch is available. LFS adds storage and merge constraints. Assign a single owner per package and use host-supported locks if concurrent binary editing becomes a problem. [Git LFS](https://git-lfs.com/) |
| 2. Engine and compiler | Install the latest available UE 5.8 Launcher hotfix, the Epic-supported Visual Studio C++ toolchain and Windows SDK. Record the exact Engine Build ID and compiler/SDK versions. Create a blank disposable smoke project inside the smoke worktree, with a fixture level and Widget Blueprint. Enable CommonUI and verify its CommonInput dependency. Keep any template samples subject to their terms. | The editor opens the fixture, and the stock project can build its Win64 Development Editor target. A fixture Widget Blueprint compiles and opens. Use an installed 5.7 hotfix only if a blocking toolchain issue justifies it and use the soft-ue-cli route there. [Engine installation](https://dev.epicgames.com/documentation/unreal-engine/install-unreal-engine?application_version=5.8) · [Windows compiler requirements](https://dev.epicgames.com/documentation/unreal-engine/hardware-and-software-specifications-for-unreal-engine?application_version=5.8) |
| 3. Epic editor bridge | Enable Unreal MCP and All Toolsets in the disposable project. Restart. Leave autostart off, run `ModelContextProtocol.StartServer 8000` in the editor console and use the endpoint below. Limit the active toolsets after testing. Start Codex from the trusted local repo root in the same Windows host. | `/mcp` shows the tools. Codex can query the selected actor in the intended project and spawn a named cube. Inventory the tools before assuming a Widget Blueprint operation is supported. The endpoint is unauthenticated and experimental. Keep it on loopback, serialize operations, and stop it after use. [Epic Unreal MCP](https://dev.epicgames.com/documentation/unreal-engine/unreal-mcp-in-unreal-editor?application_version=5.8) · [Codex MCP configuration](https://developers.openai.com/codex/mcp) |
| 4. UMG bridge fallback | If needed, create a project-local Python virtual environment and install a reviewed, pinned `soft-ue-cli[mcp]` release. Run `soft-ue-cli setup <UE-project-path>`, review its proposed `.uproject` and plugin changes, rebuild, and run `soft-ue-cli check-setup`. Connect Codex via STDIO using the virtual environment executable and the `mcp-serve` argument. Confirm the Unreal bridge binds locally. | The tool can inspect the fixture, apply a minimal tree change, compile, save, reopen, and supply a PIE capture. If the plugin fails, retain the Epic connection for supported operations and review the UI via the editor. Record the fallback and have the human decide whether the smoke scope is still met. [soft-ue-cli installation and UMG commands](https://github.com/softdaddy-o/soft-ue-cli) |
| 5. Git review and audit | Use local Git and role-specific Codex sessions. The author has one named worktree and editor write access. The independent reviewer receives the immutable candidate and criteria with read-only access. QA tests the candidate separately where practical. Only the human merges. Keep evidence and the ledger in `.local/audit/` outside source control. | A deliberate failing check blocks the candidate and remains in the ledger after a successful retry. The reviewer can identify the exact changed packages and the human can reconstruct each decision from the ledger and Git. This is the initial orchestration layer. Zymis adds provider, Windows and integration work and is deferred. |
| 6. Approved knowledge | Begin with approved Markdown specs and decisions in `docs/knowledge/` as evidence is approved. Retrieve by ID, heading or tagged term via `rg -n -- <query> docs/knowledge` and open only matching notes. Introduce a read-only STDIO MCP server only after direct search produces a measurable shortfall. Start it with the absolute approved corpus path and expose bounded search and fetch operations. REA and SDK dumps are excluded from the initial corpus. | An implementation session can cite the versioned requirement and its test. Before enabling an MCP version, confirm it returns the same canonical note and rejects requests outside the approved corpus. Fallback is direct Git and Markdown search. |
| 7. Autopilot trial | Download the matching Windows UE 5.8 ZIP from Aura. Extract its `Autopilot/` into the UE project `Plugins/`, enable it if required, restart and complete onboarding. Use an Aura account or the documented BYOK path, review which project context is sent and choose the sharing setting, then run `autopilot connect codex` and verify what it changed in Codex settings. Keep this as a separate, opt-in QA environment. | Run a bounded fixture exploration in PIE and attach the report to the tested commit. In Phase 1 ask it to walk, pick up the item and open the inventory. Treat findings as leads until corroborated. If plugin compatibility, service access, cost, or reliability fail, use Unreal automation plus a repeatable human playtest. [Autopilot install, onboarding and Codex integration](https://github.com/ramenvr/autopilot) |

For Epic’s bridge, add this machine-local entry to `.codex/config.toml` in the trusted repository root. Restart the client once configured. `codex mcp list` confirms registration. An actual actor query confirms the tools are reachable. Stop the server from the editor console with `ModelContextProtocol.StopServer`.

```toml
[mcp_servers.arks_unreal]
url = "http://127.0.0.1:8000/mcp"
```

For soft-ue-cli, the corresponding entry uses `command` pointing to the absolute `soft-ue-cli.exe` in the virtual environment and `args = ["mcp-serve"]`. Keep only the intended bridge active for editor writes. When the knowledge server exists, add a separate STDIO entry under `[mcp_servers.arks_knowledge]` with `command` and `args` set to the pinned server executable and its approved corpus path. From Codex, search by term or ID, fetch the selected notes, and cite each note’s revision in the resulting specification or review.

## Minimal review pipeline

**Scope approval → author commit → build and checks → independent review → QA evidence → human decision and merge.**

A ticket defines the paths, inputs and exit criteria. Keep one purpose per branch and one independently reviewable change per commit. Retain author commits when merging so the reviewer’s candidate can be traced. Record the base and candidate SHAs and identify any later merge SHA. If the candidate or target base changes in a way that affects the tested result, refresh the checks and decision. A reviewer or QA agent can create a separate review artifact or propose a fix in another branch. Any fix folded into the candidate goes through the gate again.

| Gate | Evidence required |
| --- | --- |
| Design and provenance | Human-approved scope and criteria. Source and asset rights are traceable. The candidate fulfills an ArkScale-owned specification. |
| Build and automation | Relevant target build, Blueprint compilation, deterministic Unreal checks and log results. Use UnrealBuildTool/RunUAT and engine automation as appropriate to the phase. Record reasons for inapplicable checks. |
| Diff and assets | Review of changed paths and relevant source/config. For binary assets include editor diff or inspection, package list, and relevant designer/PIE captures. Reviewer reports blockers against the candidate SHA. |
| Playtest | Reproducible scenario, from starting conditions through assertions. Human verifies player-facing behavior and presentation. Attach Autopilot observations when available. |
| Merge | Human checks applicable gates, resolves blockers and records the outcome against the candidate. Block on missing required evidence, failed checks, or an unresolved review finding. |

Use one JSON object per line in `.local/audit/audit.jsonl`. Record timestamp in UTC, run and task IDs, role, base/candidate SHA where available, Unreal and bridge versions, tool/action summary, affected paths, outcome, evidence paths and human decision when applicable. Append events for scope, editor actions and results, checks, review, QA, denial/retry and disposition. Store redacted logs or captures separately and reference filenames or hashes. One process or person writes the ledger. Local JSONL is editable, so preserve the result with the immutable reviewed candidate and an access-controlled artifact copy or sanitized Git review record when publishing a PR. The prototype ledger depends on manual capture and does not provide automatic event coverage.

## Phase 0 — Infrastructure smoke test

**Goal.** Demonstrate a repeatable, auditable path from a local Codex request to a human merge decision for an Unreal editor change.

- **Deliverables.** Pinned tool versions, a disposable fixture level and Widget Blueprint, a candidate branch, a reviewer report, logs and captures, and an audit ledger with a denied attempt and its follow-up.
- **Human acceptance.** See Codex query the editor and spawn a single named cube through the chosen MCP bridge. Open the fixture Widget Blueprint through the bridge and test a minimal designer change, or record the exact limitation and approve the alternate route explicitly. Compile and save the intended packages, reopen them to verify persistence, and confirm only the expected packages changed. Deliberately omit required review or test evidence to observe a blocked decision, then add the evidence and complete a human-controlled merge of the smoke artifacts or their approved record. Verify that the history ties both outcomes to the tested candidate or candidates. No custom gameplay code is required.
- **Roles and gates.** Human maintainer sets scope and decides. Codex author performs editor operations. Independent reviewer evaluates the diff and captures. QA operator reopens fixtures and checks logs. Use design/provenance, build/automation, diff/assets and merge gates. Mark gameplay playtest inapplicable and record the editor fixture verification.

## Phase 1 — First playable handoff

**Goal.** Deliver a Windows build where the user can control a character in a small 3D world and use a basic survival inventory.

Implement in order. Verify each change before starting the next.

1. **Movement and map.** Package a small 3D map and verify the character can move around it.
2. **Pickup and inventory.** Add one item type and one pickup. Show the item and quantity in an original CommonUI inventory with a recognizable survival-game layout.
3. **Handoff.** Run the packaged build from a fresh session. Walk to the item, pick it up once, confirm the inventory shows one item, then close it and resume movement. Check that opening the inventory again preserves the item and that the pickup cannot be collected twice.

Crafting and item inspection belong in a later milestone. Multiplayer, persistence, world streaming, building, creatures, and taming stay in their planned phases.

**Roles and gates.** Gameplay and UI authors take scoped changes. The independent reviewer, QA, and human maintainer apply all five gates.

## After the slice — Full 3D open-world game

The release target is an original, persistent, streamed 3D world with traversal, gathering, inventory and equipment, crafting, player stats and progression, base building, creature ecology and taming, and server-authoritative multiplayer. Early prototypes should establish target hardware, player count, world density, network and frame-time budgets, and content throughput before those commitments grow.

| Milestone | Deliverables and human acceptance | Roles and review |
| --- | --- | --- |
| Phase 2. Persistent multiplayer foundation | Stand up a dedicated server with two clients. Exercise simultaneous pickup and shared inventory interactions, reconnect, then restart the server and verify item ownership and saved state. Capture bandwidth and server tick baselines. | Networking and persistence authors, independent reviewer, QA and human maintainer. Apply all five gates. |
| Phase 3. Survival systems in one region | Ship a playable region with gathering, equipment, recipes, player stats and a first building loop. In a multiplayer playtest, gather resources, craft an item, place a base component, and verify correct costs, ownership and persistence. | Systems, UI and level authors, QA and human design reviewer. Apply all five gates. |
| Phase 4. World, creatures and taming | Expand to connected, streamed 3D regions with original creature AI, encounters and a taming loop. Cross streaming boundaries, tame a creature and recover it after reconnect or restart. Measure frame time, memory, server tick and replication under the agreed test load. | World, AI, content and performance authors, QA and human playtest lead. Apply all five gates. |
| Phase 5. Release readiness | Integrate progression and populate the world with original content. Run server soak, save migration and recovery tests, and a full progression playtest on target hardware. Verify repeatable builds, content licenses and server setup before release. | Release, content, performance and QA roles, with human release approval. Apply all five gates. |

## Uncertainties and disagreements

- Zymis’s public package confirms a framework and documents its own claims. The exact `audit.jsonl` contract, Windows and UE integration, audit coverage, five-gate behavior, subscription compatibility, security properties and safe disabling of autonomous retries/merge remain unverified here.
- No council has demonstrated a decision-quality gain on this project. Cross-vendor access and budget are untested. The similarly named MCP packages are distinct. The roles above refer to the linked PyPI distribution.
- Z.ai’s model limits and benchmark claims do not verify effective context, provider-specific caps, Terminal-Bench 3.0 or DeepSWE performance on ArkScale tasks, or permission to share this repository with another provider. Test on approved records first.
- The REA Unreal request remains open. No supported route from UE packages to reliable behavior specs was verified. Dumpspace and Dumper-7 are poor inputs for a clean-room game design even when metadata is available.
- The source identity, maintenance, and fit of the proposed `ike` and `cq-knowledge` projects were not established. The claimed 82% savings is unverified and would not establish retrieval accuracy.
- Epic’s 5.8 bridge is experimental. Actual tool registration, Widget Blueprint open/save and designer coverage, the preferred hotfix on this PC, and soft-ue-cli and Aura compatibility on that patch need live testing. dcc-mcp-unreal’s value for a solo UE-only workflow remains unproven.
- Autopilot is real, but its repeatability, billing, data handling and Windows/UE behavior on ArkScale are untested. Its exploration report does not replace deterministic and human checks.
- The vendor descriptions do not verify that GIS or Ninja Inventory meet ArkScale’s exact crafting, save and replication requirements or that their licenses permit the intended open-source and AI-assisted workflow. Lyra’s patterns are worth studying. Its full stack would be a disproportionate starting dependency.
- Volumetric UI and GPU instancing are techniques to evaluate against measured needs. Pity timers and loot disclosure are product-policy questions. None belongs in the first slice as a general CommonUI requirement. The project also needs separate decisions on asset licensing, hosting, target hardware, player counts, and long-term performance.

### Next three actions

1. Commit the planning baseline, verify Git LFS, and create the Phase 0 branch and fixture project on a pinned UE 5.8 hotfix.
2. Connect local Codex to Epic’s Unreal MCP and run the cube and Widget Blueprint checks. Try pinned soft-ue-cli for any missing UMG operation.
3. Record a blocked gate, obtain an independent review and human approval on the smoke candidate, and verify the ledger before starting the playable slice.
