---
id: task-570-02-capture
description: "Capture: check the veins in game"
parent: task-570-duskite-vein-chaotic-shape
kind: task
status: done
---
# Duskite veins: chaotic grouping, not a straight line: capture

- goal: check the veins in game
- agent: capture
- depends_on: task-570-01-cpp-shape
- inputs: ore-blocks (vault/reference/gdd/terrain/ore-blocks.md)
- expected_output: see done_when
- done_when: C1 a vein on screen forms an irregular clump, not a line; C2 a second vein has another shape; C3 crystals still show on wall tops.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-570
- usage: included in the executor run of task-570
- runs: 1
- milestone: M2
- started: 2026-11-20T15:11:02Z
- waiting_for: none
- result: 1 launch (capture.js, L_ArenaM1 -game 1920x1080, rr.Stress.Peace 1, camera -89 at arm 15000 and 7000); log: 14 Duskite veins, 77 deposits (308 blocks) on arena_m1_fine seed 1. C1 seen: Saved/Captures/task570_veins/crop_vein_a-veinA.png, a vein of 7 crystal formations in an irregular clump (rows of 1, 2, 2, 1, 1 shifted), no line. C2 seen: Saved/Captures/task570_veins/crop_vein_b-veinB.png, right: 4 formations in a compact square-ish packet; left: 4 formations in a jagged column with a side-by-side pair (spans 2 in both axes, the least clumped seen). C3 seen: crystals stand on the violet wall tops in every frame (b_mid_00.png, a_overview_00.png). Before/after: Saved/Captures/task570_veins/before_after.png (task-552 strips vs clumps). Unverified: levels 2 to 4 not captured (test figures only).

## Relations
- [[task-570-duskite-vein-chaotic-shape]] — parent global task.
