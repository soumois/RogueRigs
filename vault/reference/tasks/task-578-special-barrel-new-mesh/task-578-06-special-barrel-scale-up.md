---
id: task-578-06-special-barrel-scale-up
description: "Cpp: special barrel crate twice as big in game, collision and free space with it, rules unchanged; recapture and docs"
parent: task-578-special-barrel-new-mesh
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T17:04:43Z
- waiting_for: none
- result: open

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
