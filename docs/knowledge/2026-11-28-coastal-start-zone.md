# Knowledge note: Coastal start zone (South Shore reference)

- ID prefix: K-CZ
- Date researched: 2026-11-28
- Applicable reference product: ARK: Survival Ascended (UE5 remake), patch line v98.x, The Island map, spawn region "South Zone 2". ASE used only where ASA data is absent.
- Rights status: public gameplay documentation and guides, re-expressed in original language. No expressive text copied. Item and creature names are short factual labels.
- Status: APPROVED for implementation use by the human owner, 2026-11-28 (recorded with slice plan approval).
- Sources: ark.wiki.gg (Spawn Locations, Engrams, Taming, creature pages, Getting Started), dododex.com, itemlevel.net, primagames.com, g-portal.com guide, ase.gg, accessed 2026-11-28.

## Geography

- K-CZ-01 (observation, high): South Zone 2 is the south-central coastline of The Island (about lat 82, lon 58), offshore Southern Islets nearby, forested tracts inland, a river crossing to the sea.
- K-CZ-02 (observation, high): Small surface metal deposits and metal-bearing river rocks exist within this zone — richer in early metal than most southern spawns.
- K-CZ-03 (observation, high): Danger is directional: beach daylight is comparatively safe; raptors and therizinosaurs occupy the forest interior; river hosts piranhas and crocodilians; megalodons patrol open water.
- K-CZ-04 (observation, high): Southern climate is warm; temperature is not survival-critical there. Night adds a mild chill where a campfire or cloth clothing helps.
- K-CZ-05 (inference): The intended experience is a threat gradient — safe shore, escalating risk inland and upstream — rather than uniform danger.

## Resources

- K-CZ-06 (observation, high): Trees yield wood and thatch (tool choice biases one); bushes yield fiber plus berry types (mejo, narco, stim, azul, tinto); rock nodes yield stone and flint (pick biases flint, hatchet biases stone).
- K-CZ-07 (observation, high): Creatures yield raw meat and hide; trilobites on southern beaches yield chitin, oil, and small silica-pearl amounts; coastal fish supply fish meat.
- K-CZ-08 (observation, medium): Dense silica-pearl shallows are documented elsewhere (northwest, deep ocean, near Herbivore Island), not in this zone; early pearls here come via trilobites.
- K-CZ-09 (design decision space): A hand-collected shore shell/pearl item is genre-consistent if a shallow-water pickup resource is wanted; the reference has no "chert nodule" resource (closest analogues: flint, pearls).

## Creatures (documented beach-zone spawn container)

- K-CZ-10 (observation, high): Beach container, weighted, group size 1–5: Dodo (dominant), Dilophosaur, Parasaur, Carbonemys, Lystrosaurus, Triceratops, Pteranodon, Compsognathus, Moschops, Pegomastax, Ichthyornis, Oviraptor, rare Brontosaurus, very rare ASA-exclusive Deinotherium.
- K-CZ-11 (observation, high): Adjacent inland: Phiomia, Raptor, Therizinosaur, Meganeura, Titanomyrma; river: rare Sarco, Spino, Baryonyx; water: Coelacanth, salmon, Trilobite, Megalodon, Manta, Cnidaria, Ichthyosaurus.
- K-CZ-12 (observation, high): Behavior classes: passive (Dodo, Carbonemys, Lystrosaurus), skittish/fleeing (Parasaur, Phiomia, Moschops, Pteranodon, Oviraptor), retaliating (Triceratops herd-assists, salmon), pack-aggressive (Compsognathus), minor aggressive (Dilophosaurus), thief-aggressive (Pegomastax, Ichthyornis), major aggressive (Raptor, Megalodon, river crocodilians).
- K-CZ-13 (observation, high / medium for per-zone band): ASA official wild levels are 1–150 in 5-step steps; spawn weighting skews low, so beach creatures typically appear around level 1–40.

## Early primitive items

- K-CZ-14 (observation, high): Tools: stone pick (level 1, thatch/flint/meat bias), stone hatchet (wood/stone/hide bias), torch; weapons: spear (throwable), wooden club (torpor), slingshot (torpor, stone ammo), bola (roots small/medium creatures about 30 s), bow plus stone arrows; armor: cloth 5-piece (fiber).
- K-CZ-15 (observation, high): Structures: thatch tier (foundation, wall, ceiling, doorframe + door; near-zero protection), wood tier (same shapes plus windowframe; roughly 10x durability), campfire, standing torch, hide sleeping bag (one-use respawn), simple bed, storage box, mortar and pestle (narcotics from narcoberries + spoiled meat), refining forge and smithy (metal tier, later).
- K-CZ-16 (observation, high): Consumables: berries, cooked meat from campfire (more food, small heal), narcotics. Waterskin covers water needs away from rivers.
- K-CZ-17 (observation, medium): Recipes unlock by spending scarce engram points on level-up with level gates and prerequisite chains; a slice can simplify to level-gated, always-available recipes (design decision space).
- K-CZ-18 (observation, high): Reference progression: pick, hatchet, spear, cloth set, campfire, thatch hut, mortar + narcotics, bola + slingshot, bow, first metal tools.

## First tames

- K-CZ-19 (observation, high): Knockout taming: apply torpor (club, slingshot, tranq arrows; bola first to stop flight), fill inventory with preferred food, keep unconscious with narcotics; effectiveness grants bonus levels. Passive taming: feed while conscious.
- K-CZ-20 (observation, high): Realistic first tames in the zone: Dodo (minutes; eggs, ambient), Phiomia (very quick; dung for fertilizer), Parasaur (first rideable pack mount, saddle around level 9–10), Triceratops (1–2 hours at mid level without kibble; berry gatherer and defensive mount), Dilophosaurus (meat-fed small guard), Lystrosaurus (passive; XP-rate aura), Carbonemys (early tank).
- K-CZ-21 (observation, high): Berry quantities for mid-level Parasaur tames run roughly 25–107 mejoberries at reference 1x rates; times are rate-dependent.

## First-hour loop

- K-CZ-22 (inference from documented guidance, high): Punch tree and pick up stones, craft pick then hatchet, fiber from bushes, spear and cloth set; hunt small fauna, campfire and cooked meat before dark; thatch hut near fresh water, sleeping bag, storage box; narcotics; bola + club/slingshot; first tame; wood tier upgrade, test river-rocks metal, progress inland.
- K-CZ-23 (design decision space): The loop spine to reproduce: gather, craft, shelter, cook, tame, expand.

## Slice recommendation (proposed ArkScale content)

- K-CZ-24 (design decision space): Five first species: ambient flightless bird (Dodo role), skittish crested herbivore (Parasaur role), three-horned grazer (Triceratops role), small crested carnivore (Dilophosaurus role), shore fish plus beached shellfish. Optional sixth: skittish dung herbivore (Phiomia role) if a fertilizer mechanic exists; otherwise defer.
- K-CZ-25 (design decision space): Item include-line: stone pick, stone hatchet, torch, spear, club, slingshot, bola, cloth set, thatch building set (foundation, wall, ceiling, doorframe, door), campfire, sleeping bag, storage box, wooden core set, bow + stone arrows, mortar and pestle + narcotics, waterskin, berries, raw/cooked meat. Defer: tranq arrows, hide armor, metal tier (forge, smithy), crop plots, kibble, rafts, thief/pack behaviors, XP-aura pet.
