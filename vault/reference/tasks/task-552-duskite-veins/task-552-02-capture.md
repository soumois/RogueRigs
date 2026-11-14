---
id: task-552-02-capture
description: "Capture: Level 1 -game capture of the veins"
parent: task-552-duskite-veins
kind: task
status: done
---
# Duskite in long veins, richer far from the spawn: capture

- goal: Level 1 -game capture of the veins
- agent: capture
- depends_on: task-552-01-vein-placement
- inputs: ore-blocks (vault/reference/gdd/terrain/ore-blocks.md)
- expected_output: see done_when
- done_when: C1 a high or zoomed-out frame of level 1 shows several long violet strips on the wall tops, no scattered single deposits; C2 one frame shows a vein crossing a rock mass from a floor face; each point reported seen, not seen or ambiguous, with the before image arena_m1_fine_ore.png of the brief as comparison.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-552
- usage: included in the executor run of task-552
- runs: 1
- milestone: M2
- started: 2026-11-14T14:40:59Z
- waiting_for: none
- result: Done. 2 launches (capture.js, L_ArenaM1 -game, 1920x1080, rr.Stress.Peace 1). Log: 16 Duskite veins, 75 deposits of 2 x 2 (300 blocks) on arena_m1_fine. C1 seen: Saved/Captures/task552_veins/a_overview_00.png (camera -89, arm 15000) and b_mid_00.png (arm 7000) show about a dozen violet crystal strips on the wall tops, straight or L-shaped, and no scattered single deposits; at the full-map zoom the strips are thin dotted lines (one crystal formation per 2x2 deposit, look unchanged), clearer at arm 7000. Comparison with the before map: Saved/Captures/task552_veins/compare_before_after.png (before scatter map, after vein map Saved/Scratch/drgs-comparison/arena_m1_fine_veins.png from the same rule, after -game overview). C2 seen: Saved/Captures/task552_veins_c2/c2_vein1_00.png, vein of 4 deposits starting at the top floor face of a rock mass and running across it to the far side (one rock cell left before the bottom face); c2_vein4_00.png shows a 7-deposit strip inside a larger mass. Frames c_vein1/d_vein4 of the first launch are unusable (miner teleported onto the vein, drone digging).

## Relations
- [[task-552-duskite-veins]] — parent global task.
