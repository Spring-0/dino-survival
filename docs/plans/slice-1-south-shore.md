# Plan: Slice 1 â€” South Shore starter biome

Status: APPROVED by the human owner (2026-11-28). This approval also records knowledge notes K-CZ and K-MCP as APPROVED for implementation use. Owner decides every future merge and scope change. Planning and review roles use Z.ai: GLM 5.3 (non-Flash), per owner note.
Branches: planning on `glm/slice-1-plan`; implementation milestones get dedicated branches (`codex/m<N>-<name>`) from `main` after the human approves this plan.
Citations: [K-CZ](../knowledge/2026-11-28-coastal-start-zone.md), [K-MCP](../knowledge/2026-11-28-unreal-mcp-58.md), [roadmap](../roadmap.md), [tooling](../tooling.md).

## Goal

One playable Windows build: the player spawns in an original coastal starter biome (beach, treeline, river mouth) with primitive tools, a buildable shelter, an original creature roster of five behavior classes across six entries, and a working gather â†’ craft â†’ shelter â†’ cook â†’ tame loop, single-player, one session (persistence deferred). Original art, text, branding, and UI throughout; no reference code or content.

## Acceptance criteria (human-checked)

1. Fresh session: player spawns on the beach, moves, sprints, jumps, swims short distances without clipping (M2).
2. Punch a tree and a rock node, harvest wood/thatch/stone/flint/fiber; items appear in inventory; CommonUI inventory opens/closes with keyboard and controller, preserves contents, and blocks double-pickup (M3â€“M4).
3. Craft stone pick, stone hatchet, spear, torch, campfire, thatch set; placing and crafting raises player level and reveals level-gated recipes; place the campfire, cook raw meat, and eat berries and cooked meat to restore hunger/health (M4).
4. Encounter all creature behavior classes in their documented style (ambient, skittish, retaliating, minor-aggressive ranged-spit threat, ambient fish/shell); the spitter attacks on sight at close range; killing a creature yields harvestable raw meat, and shoreclams are hand-collectable; the player can die and respawn at the placed sleeping bag (M5â€“M6).
5. Knock out the ambient bird and the skittish herbivore with club/slingshot, feed berries, watch the tame complete; tamed skittish herbivore follows and can be ridden with its saddle (M7).
6. Packaged Win64 build runs the full scripted loop; frame time on the dev machine stays within a recorded baseline budget (M8).

## Roadmap delta â€” human decision required

The roadmap puts creatures in Phase 4, after multiplayer (Phase 2) and region systems (Phase 3). The owner's first deliverable pulls a minimal creature set forward into the first playable slice, single-player, and defers multiplayer, persistence, and world streaming. Consequences: save/replication costs arrive later (creature state, tamed ownership, world state must be designed replication-ready but untested in multiplayer), and Phase 2â€“4 merge later with more content to regression-test. Recommendation: accept the reorder; keep every data model replicated-shape from day one (state on components, authority-friendly).

## Content spec (original names; K-CZ citations)

| ArkScale name | Role | Behavior | Notes |
| --- | --- | --- | --- |
| Scruffowl | Ambient bird (K-CZ-24) | Passive, flees when hit | First KO tame; egg layer later |
| Creststrider | Skittish herbivore (K-CZ-24) | Flees on approach | Bola + club/slingshot tame; first rideable pack mount |
| Trihorn grazer | Retaliating grazer (K-CZ-24) | Docile until attacked, herd assist | Berry gatherer, defensive mount |
| Frillspitter | Minor carnivore threat (K-CZ-24) | Aggressive at close range, spit | Teaches melee defense |
| Riverfish + shoreclam | Ambient food/shells (K-CZ-24) | Harmless | Cooked-food loop; shell = small bonus resource (K-CZ-09) |

Items include-line (K-CZ-25): stone pick, stone hatchet, torch, spear, wooden club, slingshot, bola, thatch set (foundation, wall, ceiling, doorframe, door), campfire, sleeping bag, storage box, mortar & pestle, narcotics, two original berry types (one food, one narcotic), raw/cooked meat, Creststrider saddle. Defer: bow + stone arrows, tranq arrows, cloth/hide armor, waterskin (no thirst system this slice), metal tier, crops, kibble, rafts, thief species.

Environment: ~600 Ã— 600 m playable: beach arc, treeline band, river mouth with visual water bodies (drinking and temperature systems are deferred to a later slice), offshore shelf with fish (K-CZ-01/02). Day/night cycle for lighting and visibility only; the night-chill mechanic from K-CZ-04 is deferred. Wild levels 1â€“40 band, 5-step (K-CZ-13).

## Systems architecture (original, replication-ready shapes)

- **Data-first content.** `ASItemDefinition`, `ASRecipeDefinition`, `ASCreatureDefinition` as UPrimaryDataAsset classes; all items/recipes/species are assets, not code branches. Species stats, drops, food preferences, torpor thresholds live in data.
- **Player.** `ASCharacter` (Enhanced Input, third person), survival stats component (health, hunger, stamina), XP/level component (harvesting, crafting, and kills grant XP; level gates recipe visibility), interaction trace component.
- **Items and inventory.** Inventory component holding `{ItemId, Count}` entries; pickup actors; crafting menu reads recipe assets; engram-lite = level-gated recipe visibility (K-CZ-17). CommonUI inventory screen on a project-owned screen stack; keyboard + controller navigation.
- **Harvesting.** Resource node actors (tree, rock, bush) with yield tables per tool class; punch = bare hands, tools bias yields (K-CZ-06).
- **Creatures.** Shared `ASCreatureBase` pawn + StateTree AI (idle/wander, flee, retaliate, aggressive-approach) parameterized by `ASCreatureDefinition`; torpor component + unconscious state + feeding tray inventory for knockout taming (K-CZ-19); tamed state: follow/stop, ride for Creststrider.
- **World.** Landscape blockout, Water plugin river/lake, instanced foliage, spawn-volume-driven creature spawning with weights (K-CZ-10), directional-sun day/night cycle.
- **HUD.** Survival stat bars, hotbar subset (pick/hatchet/spear/torch/food), prompts. CommonUI; original visual identity.

## Milestones (one branch each; candidate SHAs in ledger; five-gate review per [roadmap](../roadmap.md))

| # | Branch | Deliverable | Exit check |
| --- | --- | --- | --- |
| M1 | `codex/phase-0-smoke` | Phase 0 remainder: Codex â†” editor bridge proof on ArksSmoke fixture (probe tools, spawn cube, open/save fixture Widget Blueprint, save/reopen persistence, stop server) + deliberately blocked gate, then full gate and human merge | Phase 0 human acceptance per [roadmap](../roadmap.md) |
| M2 | `codex/m2-movement-map` | South Shore blockout + player movement/swim | AC 1; packaged dev-build smoke |
| M3 | `codex/m3-inventory-pickup` | Item defs, inventory component, CommonUI inventory, one pickup | Roadmap Phase 1 checks |
| M4 | `codex/m4-harvest-craft` | Nodes, tools, recipes, placement (campfire, thatch), cooking, hunger loop | AC 2â€“3 |
| M5 | `codex/m5-creatures-passive` | Scruffowl, Creststrider, Trihorn, fish + spawn volumes | AC 4 (passive half) |
| M6 | `codex/m6-threat-death` | Frillspitter aggression, player death/respawn/sleeping bag | AC 4 (threat half) |
| M7 | `codex/m7-taming` | Torpor, knockout taming, follow, saddle + ride | AC 5 |
| M8 | `codex/m8-slice-integration` | Full-loop scripted playtest, performance baseline (Unreal Insights), packaged build | AC 6; slice review |

## Orchestration (model â†’ effort mapping)

| Role | Model (provider kilo) | Effort |
| --- | --- | --- |
| Orchestrator, spec writer | Z.ai: GLM 5.3 | high for plans/specs |
| Independent plan/code reviewer | Z.ai: GLM 5.3 | high |
| Researcher (standing role, owner decision 2026-11-29) | Z.ai: GLM 5.3 (Flash for quick lookups) | researches missing elements, better implementations, libraries/premade assets; posts proposals to the PM, who has final say; accepted proposals are recorded and injected into future agent briefings |
| Quick lookups, mechanical research | Z.ai: GLM 5.3 Flash | low |
| Implementation (C++/Blueprint author) | OpenAI: GPT-6.2 Sol (owner decision 2026-11-28: Sol for all coding and agent work â€” quarter of Astra's cost; Codex-variant models retired) | medium default; high for StateTree/AI and taming state machines |
| Complex problems or hard reasoning (fallback) | OpenAI: GPT-6.2 Astra | high; max only for hard-to-reverse decisions |
| Mechanical edits (renames, config, INI) | OpenAI: GPT-6.2 Sol | low |
| QA evidence review | Z.ai: GLM 5.3 | high; human performs playtest acceptance |

Owner scope note (2026-11-29): the player inventory UI system comprises the inventory screen, a crafting menu (empty placeholder until recipes/items land), player stats display, and later the upgrade/engram view. M3 ships the inventory screen + empty crafting placeholder; stats and upgrades arrive with M4+.

This review is the GLM second-reviewer trial from [phase0](../phase0.md): judge it on confirmed findings versus cost before making GLM a recurring reviewer. Codex desktop app runs editor writes from the trusted smoke worktree root with `.codex/config.toml` already configured (K-MCP-07). Editor write access stays with one writer per session. GLM never edits engine packages; review is read-only against candidate SHAs. Audit ledger: `.local/audit/audit.jsonl` per worktree, written by one process; at each human merge the verdict plus evidence filenames are copied into the Git review record (commit message or merged docs note) so the trail is reconstructable from the repository alone.

Human approval protocol (owner decision 2026-11-28): approval is recorded by the owner accepting (merging) the candidate's GitHub PR on https://github.com/Spring-0/dino-survival. Every candidate branch is pushed and opened as a PR; the orchestrator tracks open PRs and treats a merged PR as the human_approval gate pass, writing `.local/audit/approval.md` citing the PR URL and merge SHA; PR feedback or rejection blocks the candidate and is addressed before a new PR.

## Risks and open questions

1. **Experimental bridge.** Epic's MCP is experimental; toolsets cover ~830 tools but PIE-runtime verification is weak (K-MCP-05). Fallback: soft-ue-cli 1.45.0 for PIE widget checks; native editor for anything both miss.
2. **Creature reorder consequences** above â€” needs explicit human sign-off.
3. **First-person vs third-person** â€” plan assumes third person; ArkScale owns this choice (design decision, K-CZ style).
4. **Performance envelope unknown.** M8 records the first frame-time/memory baseline; budgets get set there, not before.
5. **Water plugin** is experimental; if it blocks, fall back to flat-water planes and record the limitation.
6. **Codex trust** for the smoke worktree root must be granted once in the Codex app (human action).

## M4 implementation brief (PM-accepted researcher proposals, 2026-11-29)

Bindings for all M4 agents (from the standing researcher's proposals, PM-ruled on the board):

1. Stats and progression: plain components, GAS-shaped â€” `UASStatsComponent` (health/hunger/stamina: Current/Max floats, clamped mutators, `OnStatChanged` multicast, hunger decay timer, authority-only writes, replication-ready) + `UASXPComponent` (XP, level, level-gated recipe visibility per K-CZ-17). GAS deferred; migration triggers recorded: Phase 2 multiplayer prediction, or M7 stacked torpor effects â€” then port stat names into an AttributeSet mechanically.
2. Harvesting: `UASHarvestable` interface (Blueprintable) with `Execute_ApplyHarvestHit(Instigator, ToolTag, Hit)`; detection via `Actor->Implements<UASHarvestable>()` and calls via `IASHarvestable::Execute_...` â€” casting to the interface is FORBIDDEN (silent nullptr for BP implementations; hard convention for implementation and review agents). `AASResourceNode` with yield tables (`ToolTag, TSoftObjectPtr<UASItemDefinition> Item, Min/MaxCount, Weight`), `HitsToDeplete`, respawn timer; tree/rock/bush are data-only BP subclasses. Tool class is a GameplayTag (`Item.Tool.Hand/Pick/Hatchet`) on `UASItemDefinition`. Melee sweep trace (punching/tools) is separate from the interact trace (pickups/campfire).
3. Crafting: `UASRecipeDefinition : UPrimaryDataAsset` (RecipeId, ingredients with counts, result + count, RequiredPlayerLevel, StationTag Hand/Campfire/Mortar, bHiddenUntilLevel), discovered via Asset Manager (scan rule for ASRecipeDefinition under /Game/Data/Recipes) â€” extends the M3 item-asset pattern. DataRegistry deferred; do not re-research. GameplayTags replace the FName Category fallback on items (ItemId FName remains the save/rep key).
4. Blockout assets: Kenney Nature Kit + Survival Kit (CC0; optional Food Kit) replace cube placeholders (harvest nodes, campfire/torch/shelter visuals). One uniform import scale (~5x, miniature-scale models). Item icons are generated by rendering the item meshes â€” no third icon style. Provenance per clean-room skill: pack URL, license text, download SHA-256, imported-file manifest (docs record). Verify pack contents before import. No Fab packs this slice.
5. Scope additions (gap audit): tool equipping + hotbar subset (pick/hatchet/spear/torch/food) + equip-from-inventory + hand-socket attach + shared swing montage with placeholder animations â€” explicit M4 scope (AC 2â€“3 need it). Tuning: an original tuning spec (stat drain rates, starvation behavior, XP per action, level thresholds, player level band, cook time, fuel burn) is drafted in this milestone's docs and approved with the M4 PR â€” agents must not invent numbers. Narcotics: moved to M7 (torpor consumer), original recipe narcoberries + fiber, no spoilage system this slice; sleeping-bag single-use semantics are decided in the M6 brief.
6. Build pipeline: all C++ builds go through `tools/uebuild.ps1` (machine-wide queue lock; stall watchdog that kills only our process tree when the UBT log shows executor completion without exit, auto-retry once for the verified "Target is up to date" path; pins `-DDC=InstalledNoZenLocalFallback`). Serial `-j1` stays until the watchdog is proven; the `-j4` experiment is deferred.
7. Deferred-by-decision: DataRegistry, GAS, Fab art, third-party icon sets, audio (Kenney CC0 audio considered at M8), death-inventory policy (M6 brief), persistence (owner-deferred; M8 build is single-session by design).

## Presentation backlog (owner notes 2026-11-29, post-M3 playtest)

- Swim animations: the mannequin walks through water (no swim state in the template AnimBP). Target: M8 slice polish (or earlier if an anim pass lands); pair with the swim-depth tuning from the movement spec.
- Mouse-wheel perspective zoom: scroll fully in -> first person; scroll out -> third person with a bounded zoom range relative to the player. Target: M4 camera polish (needs a wheel input action + boom-length/FP logic on ASCharacter).

## Version record

UE 5.8 CL-58902052 Â· Git LFS 3.5.1 Â· Python 3.12.10 Â· FASTBuild v1.20 (required for UBT builds on this machine, see K-MCP-17) Â· Codex desktop app (CLI in `AppData\Local\OpenAI\Codex\bin`; app default model `gpt-6.2-sol` is unrelated to project tasks â€” project tasks pin the models above) Â· baseline `d3c69bf` Â· ArksSmoke fixture project exists in worktree `arkscale-wt-phase0` on branch `codex/phase-0-smoke` with `ModelContextProtocol`, `AllToolsets`, `CommonUI` enabled in `ArksSmoke.uproject`.

## Zen blocker (2026-11-28) â€” resolved for this machine

Editor launch stalled at `LogZenServiceInstance: Waiting for ZenServer to be ready...` (reproduced twice; zenserver listened and answered HTTP on 8558 while the editor's readiness probe never sent a request). Resolution: launch the editor with the engine-documented cache graph `-DDC=InstalledNoZenLocalFallback`, which skips ZenLocal entirely (BaseEngine.ini `[DerivedDataCacheGraphs]`). With this flag the editor loaded, the MCP server started on port 8000, and tool discovery succeeded. The zen hang remains an open engine-level question; if it recurs on other launches, fall back to this flag permanently and record it in the audit ledger.

