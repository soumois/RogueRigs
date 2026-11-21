---
id: task-578-07-special-barrel-open-floor
description: "Cpp: special barrels on walkable open floor with free space around the x2 crate, none inside or overlapping a wall; checks and captures"
parent: task-578-special-barrel-new-mesh
kind: task
status: in-progress
---
# Special barrel: new explosive object mesh, rules unchanged: cpp follow-up

- request: Owner words 2026-11-21 after playing, verbatim: "Il y a encore, des cas ou c'est dans le mur" (screenshot Saved/Scratch/special-barrel/owner/7-barrel-in-wall.webp: a crate half inside a dug square in a wall, another in a rock pit). Relayed target, defaults while he is away (provisional): no special barrel inside or overlapping a wall; every one reachable on floor with free space around its x2 crate, FreeCells counted from the crate's visual extent.
- goal: special barrels on walkable open floor, free space around the x2 crate, none inside or overlapping rock
- agent: cpp
- depends_on: task-578-06-special-barrel-scale-up
- inputs: sys-objectives-special-barrels (vault/reference/tech/systems/world/sys-objectives/sys-objectives-special-barrels.md), special-barrel-mesh (vault/reference/tech/pipelines/special-barrel-mesh.md)
- expected_output: see done_when
- done_when: Every special barrel stands on walkable floor with plain floor under its x2 crate overhang and FreeCells rings beyond it, on the 4 fixed layouts and on the generated-level sample (count of barrels touching rock = 0, asserted in tests); rules unchanged; verify_scope build + RogueRigs.SpecialBarrel, RogueRigs.SecondaryObjective.Sample, RogueRigs.LayoutLoader; -game captures of a few for the owner; sys node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T17:13:47Z
- waiting_for: none
- result: open

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
