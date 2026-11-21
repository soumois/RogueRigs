---
id: task-578-06-special-barrel-scale-up
description: "Cpp: special barrel crate twice as big in game, collision and free space with it, rules unchanged; recapture and docs"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
---
# Special barrel: new explosive object mesh, rules unchanged: cpp follow-up

- request: Owner words 2026-11-21 after the task-578-04 captures, verbatim: "Tu peux le faire 2 fois plus gros, il faut qu'il ressorte". Defaults relayed by the main session while he is away (provisional, owner 2026-11-21): the crate x2 in every dimension; its collision and footprint grow with it; the free space (FreeCells) applies around the bigger footprint; rules unchanged (health 20, fuse 1.5 s, explosion radius, danger circle, 16 per level, 6 to destroy, counter).
- goal: special barrel crate twice as big in game so it stands out, collision and free space with it, rules unchanged
- agent: cpp
- depends_on: task-578-05-special-barrel-doc
- inputs: sys-objectives-special-barrels (vault/reference/tech/systems/world/sys-objectives/sys-objectives-special-barrels.md), special-barrel-mesh (vault/reference/tech/pipelines/special-barrel-mesh.md)
- expected_output: see done_when
- done_when: In a -game frame at the game camera the crate is drawn twice its task-578-04 size next to a normal barrel; its collision is scaled with it; wall special barrels keep free floor around the bigger footprint; fuse, blink, explosion and counter unchanged; verify_scope build + RogueRigs.SpecialBarrel and RogueRigs.LayoutLoader; the sys and asset nodes state the scale.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 1
- milestone: M2
- started: 2026-11-21T17:04:43Z
- waiting_for: none
- result: 4e72d010. Owner 2026-11-21 'Tu peux le faire 2 fois plus gros, il faut qu'il ressorte'; defaults relayed while he is away, provisional: grid SpecialBarrelScale 2 (crate about 134 x 128 x 174 uu, centred on its one grid cell, overhanging half a cell into each neighbour), collision instance and blob shadow scaled with it, FreeCells 2 for wall barrels (one free ring beyond the overhang). The logical grid cell stays one barrel cell (a real 2 x 2 footprint would split health, fuse and explosion over 4 barrel cells). Buried rock-mass barrels: the crate top rises just above the rim of their rock pit; a height cap was tried and reverted (it shrank them back below x2). Seen: x1 against x2 next to a normal barrel Saved/Captures/t578_06scan/c1_compare.png; fuse, danger circle, white blink, explosion Saved/Captures/t578_06/zoom.png; counter 0/6 -> 1/6 Saved/Captures/t578_06/c3_counter.png; pit Saved/Captures/t578_06b/pit.png. Build OK; SpecialBarrel 2/2, LayoutLoader 3/3. 4 launches: one froze on the game pause menu (window focus) and was rerun; Windows kept the old lowercase name cr_00.png, copied in by hand. Risk not checked: robots path through the overhang cells (grid floor) and may push against the larger collision.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
