---
id: task-578-07-special-barrel-open-floor
description: "Cpp: special barrels on walkable open floor with free space around the x2 crate, none inside or overlapping a wall; checks and captures"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 1
- milestone: M2
- started: 2026-11-21T17:13:47Z
- waiting_for: none
- result: 5a1a3768. Owner 2026-11-21 after playing: 'Il y a encore, des cas ou c'est dans le mur'. Fix (defaults while he is away, provisional): special barrels now stand on walkable open floor like the black boxes of task-577-02: every cell the x2 crate overhangs (1 ring) plus FreeCells 2 rings beyond its visual extent is plain floor, not within 12 cells of the spawn (extractor); no rock carving, no buried barrel (BurialDepth 0, unused). Checked: 16 of 16 placed on the 4 fixed layouts (free rings 2 to 5) and on the 24 generated levels of RogueRigs.SecondaryObjective.Sample, 0 touching rock, asserted in both tests; SpecialBarrel 2/2 (rules: shot health 20, fuse, explosion, counter), LayoutLoader 3/3, Sample 1/1. -game: six barrels on open floor, Saved/Captures/t578_07scan/contact_sheet.png. Changes the owner rule of task-559 (half in walls, half in rock): the gdd objective-variants still says walls and rock masses, to the planner.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
