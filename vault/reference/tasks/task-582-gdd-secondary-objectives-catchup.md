---
id: task-582-gdd-secondary-objectives-catchup
description: "Global task: GDD update only: objective-variants and color-code brought in line with the built black box and special barrel rules and looks, rare ore colour."
parent: tasks-done-index
kind: task
status: done
---
# GDD catch-up: secondary objectives as built (black box, special barrel, rare ore look)

- request: Owner words 2026-11-21, verbatim, answering the relay's "Je lance le planner pour mettre le GDD à jour ?": "Oui, lance-le". Relay brief: the executors of task-577-black-box-shootable and task-578-special-barrel-new-mesh (both done) could not edit gdd nodes, so the GDD lags behind owner decisions already built and confirmed: black box on open floor reachable from the spawn, FreeCells 3 (owner "au moins 2 dalles de vide"), 12+ cells from spawn, 150 health, hit feedback, breaks apart, magenta chip, Meshy pod SM_BlackBoxPod 2 x 2, lamp lens and cap blink white, data slots blink magenta; special barrel Meshy explosive cargo crate (cell pack), orange, drawn x2 (SpecialBarrelScale 2, one barrel cell, half-cell overhang), lamp on its own material blinking orange (owner: "la lumière blanc doit être sur un materiel à part, on va la faire clignoter d'une couleur orange"), placement on open floor reachable from spawn, FreeCells 2, 12 cells from spawn, none in walls or rock masses (owner: "Il y a encore, des cas ou c'est dans le mur"), replacing the task-559 rule; rules health 20, fuse 1.5 s, 16 per level, 6 to destroy, HUD SPECIAL BARRELS unchanged; rare ore emerald already in color-code. Scope: gdd nodes only, no captures, no code, no tests. Owner answer 2026-11-21 (relayed by the main session, verbatim), to "Je lance la vérification du GDD (task-582) ?": "Oui, lance-la" = the plan confirmed.
- goal: The GDD describes the black box and special barrel objectives as built and confirmed by the owner, and the rare ore look as picked.
- acceptance: A1 objective-variants no longer says every secondary objective item carries the same white beacon: white on armored crates, black boxes and rare ore, orange on the special barrel; A2 the black box line states open floor reachable from the spawn, 12+ cells away, free cells all around from SecondaryObjectives.csv FreeCells, and the owner's Meshy pod with white lamp and magenta data slots; A3 the special barrel line states open-floor placement replacing walls and rock masses, the cell pack crate in orange drawn x2 on one barrel cell, the orange lamp on its own material, rules unchanged; A4 the rare ore look and the special ore variant are no longer marked open; A5 color-code lists the special barrel crate as orange and the beacon lamp colours; A6 lint clean, committed.
- gdd_check: Read objective-variants, color-code, barrel, level-flow, readability-rules, art-prompts (header and relations), and tasks 577, 578, 579 (named by the request). Stale: objective-variants (same white beacon, special barrel in walls and rock masses, black box free space and look, rare ore look and special ore open) and color-code (no row for the special barrel crate or the beacon lamps); edits applied by the planner 2026-11-21 (owner "Oui, lance-le"), the subtask only checks them against the build. Not stale: level-flow (one secondary objective per level), barrel (normal barrel only), readability-rules (orange means explodes already covers the crate and its lamp; rule node, not edited), art-prompts (already lists the black box, special barrel and rare ore chains). Conflict check: the owner asked at least 2 free cells around the black box, task-577 built 3, which satisfies it; recorded as provisional, no question. Values held in SecondaryObjectives.csv are cited by name, not copied (_authoring). Rare ore rules stay with task-579 (wait-answers on his Meshy files); only its look line and the special ore variant are updated here. No code read.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-21, "Oui, lance-la")
- milestone: M2
- next_step: none
- started: 2026-11-21T17:41:03Z
- waiting_for: none
- executor_tokens: input 28, cache write 59123, cache read 554832, output 4589
- executor_usage: runs 1, turns 14, context start 16k peak 59k, resumes 0, 1 min, units 0.15 M, USD 0.50
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Checked against code (RRArenaGridBlackBoxes.cpp, RRArenaGridSpecialBarrels.cpp, RRArenaGrid.h), SecondaryObjectives.csv, bp-black-box, special-barrel-mesh, art-prompts-black-box/special-barrel. Match: FreeCells column exists (BlackBoxes 3, SpecialBarrels 2); one barrel cell, crate x2 centred so half-cell overhang; special barrel lamp MI_SpecialBarrel_Lamp blinks orange on its own slot; black box lamp lens and cap MI_ObjectiveBeacon white, data slots MI_BlackBoxPod_Chip magenta; proposals A (pod) and C (cell pack); rules 150 health, 16/6, 8/3; color-code rows consistent. Mismatches for the planner (gdd not edited): M1 SpecialBarrelScale is not a SecondaryObjectives.csv value but a grid property of ARRArenaGrid / BP_ArenaGrid (default 2); M2 spawn distance: build excludes Chebyshev <= 12 (BlackBoxSpawnClearCells, SpecialBarrelSpawnClearCells, grid properties), so the nearest is 13 cells, gdd says at least 12; M3 'reachable from the spawn': build places walkable spots first and falls back to sealed pockets when too few; M4 black box white lamp and magenta slots are recorded in bp-black-box as main-session defaults while the owner was away, gdd attributes them to the owner 2026-11-21. Relations: sys-objectives-black-boxes and sys-objectives-special-barrels already link objective-variants, no edit needed.

## Subtasks
1. task-582-01-gdd-catchup-check (vault/reference/tasks/task-582-gdd-secondary-objectives-catchup/task-582-01-gdd-catchup-check.md) — doc: the updated gdd lines checked against what is built; sys and bp nodes of the black box and special barrel link objective-variants

## Relations
- [[tasks-done-index]] — parent index.
- [[task-582-01-gdd-catchup-check]] — step 1, doc.
