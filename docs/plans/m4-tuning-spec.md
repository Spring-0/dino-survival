# M4 Tuning Spec — South Shore slice (original values)

Status: DRAFT for approval with the M4 PR. Every value is an original ArkScale
number; K-CZ notes informed only the shape of choices (tool-yield bias K-CZ-06,
level-gated recipes K-CZ-17, first-hour loop K-CZ-22/23), never the numbers.
Section headers name the test hook where each value plugs in.

## 1. Player stats → `UASStatsComponent` defaults

| Stat | Value |
| --- | --- |
| Max health / hunger / stamina | 100 / 100 / 100 |
| Hunger decay (idle) | 0.10/s |
| Hunger decay multiplier, walk / sprint | ×1.5 / ×3.0 |
| Starvation drain (hunger = 0) | 0.5 HP/s |
| Stamina drain, sprinting | 10/s |
| Stamina regen, idle / moving | 15/s / 6/s |
| Health regen while hunger ≥ 80 | 0.5 HP/s |
| Berry | +8 hunger |
| Cooked meat | +30 hunger, +5 HP |
| Raw meat | +10 hunger, no heal |

Rationale: full hunger lasts ≈17 min idle and starvation kills in ≈3 min, so
food pressures the arc without rushing it; well-fed regen makes a lit campfire
feel safe.

## 2. XP and levels → `UASXPComponent` thresholds

- XP per harvest hit: tree 2, rock 2, bush 1; per craft 2; per kill 10
  (placeholder, retuned per creature in M5/M6) — all granted via AddXP.
- Cumulative XP to reach level: L1 0 · L2 30 · L3 80 · L4 150 · L5 250 ·
  L6 400 · L7 600 · L8 850 · L9 1150 · L10 1500. M4 player level band 1–10.
- Recipe gates (`RequiredPlayerLevel`): pick 1, torch 1, hatchet 2, spear 2,
  campfire 2, thatch foundation/wall/ceiling/doorframe/door 2, sleeping bag 3,
  storage box 3, mortar & pestle 5; narcotics defer to M7.

Rationale: ~2 min of punching reaches L2 and hut construction carries the
player to L4–5 near minute 25–30; level ratios taper ~2×→~1.3× so late levels
stay stretch goals.

## 3. Harvest → `AASResourceNode` yield tables

| Node | Tool tag | Hits | Yield per hit | Respawn |
| --- | --- | --- | --- | --- |
| Tree | Hand | 8 | 1 wood; 1 thatch at 30% | 180 s |
| Tree | Hatchet | 4 | 3 wood | 180 s |
| Tree | Pick | 4 | 2 thatch, 1 wood | 180 s |
| Rock | Hand | 6 | 1 stone | 240 s |
| Rock | Pick | 3 | 2 flint, 1 stone | 240 s |
| Rock | Hatchet | 3 | 3 stone; 1 flint at 25% | 240 s |
| Bush | Hand | 3 | 2 fiber, 1–2 berries | 90 s |

Rationale: hands are slow and thin so the first tool feels transformative;
pick biases flint/thatch and hatchet wood/stone (K-CZ-06 shape, own numbers);
bushes respawn fastest to anchor the berry loop.

## 4. Crafting costs → `UASRecipeDefinition` ingredients

| Recipe | Cost |
| --- | --- |
| Stone pick | 1 flint, 2 wood, 5 fiber |
| Stone hatchet | 1 flint, 3 wood, 5 fiber |
| Spear | 1 flint, 6 wood, 8 fiber |
| Torch | 1 wood, 2 fiber |
| Campfire | 8 stone, 6 wood, 4 fiber |
| Thatch foundation | 12 thatch, 2 wood, 4 fiber |
| Thatch wall | 8 thatch, 2 wood, 3 fiber |
| Thatch ceiling | 8 thatch, 3 wood, 3 fiber |
| Thatch doorframe + door | 6 + 4 thatch, 2 wood, 4 fiber |
| Sleeping bag | 20 fiber |
| Storage box | 12 wood, 6 thatch |

Waterskin deferred (no thirst this slice). Rationale: a one-room hut ≈62
thatch ≈8 pick-felled trees — a 10–15 min mid-session stretch that still
leaves time for tools, spear, and cooking.

## 5. Campfire → cook/fuel settings on the campfire actor

- Cook time per raw meat: 20 s; fuel 45 s per wood, max 4 loaded; light
  radius 800 units (placeholder, visual-only, retuned with the lighting pass).
- Rationale: cooking 3 meat fits one fuel load and ~1 min — a real pause,
  not a chore.

## 6. Death and respawn (M6 input)

- M2c/M4: no penalty; respawn at Kill-Z. M6 proposal (undecided): drop
  inventory at a lootable corpse; sleeping bag becomes the single-use
  respawn anchor.

## Tuning-review checklist (playtester)

- First pick + hatchet crafted within ~5 min of punching.
- A food stop roughly every 10 min, never twice in 5 min.
- Sprint = ~10 s bursts; stamina refills while walking between nodes.
- Level 5 (mortar visible) lands near hut completion, ~minute 25–30.
- Hut + campfire + spear + cooked meat by minute 45–60.
