---
id: task-578-03-special-barrel-mesh-wire
description: "Bp: special barrel uses the new mesh with fuse shake, blink, explosion and beacon working"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
---
# Special barrel: new explosive object mesh, rules unchanged: bp

- goal: special barrel uses the new mesh with fuse shake, blink, explosion and beacon working
- agent: bp
- depends_on: task-578-02-special-barrel-mesh-import
- inputs: barrel (vault/reference/gdd/terrain/barrel.md), objective-variants (vault/reference/gdd/run/objective-variants.md), Art/Source/special-barrel/
- expected_output: see done_when
- done_when: In a game run the special barrel shows the owner's mesh; damage, the 1.5 s fuse with shake and orange-white blink, the danger circle, the explosion and the white beacon work as before; the normal barrel is unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 1
- milestone: M2
- started: 2026-11-21T16:36:34Z
- waiting_for: none
- result: C++ (c0286013): grid property SpecialBarrelMesh = SM_SpecialBarrel in BP_ArenaGrid; a special barrel's barrel instance is collapsed (scale 0.001, collision unchanged) and the grid component draws SM_SpecialBarrel fitted to one cell (about 67 x 64 x 87 uu), moved with the fuse shake, and the fuse progress is written to its custom primitive data 4 for the M_SpecialBarrel orange-white blink. Owner addition 2026-11-21 ('la lumière blanc doit être sur un materiel à part, on va la faire clignoter d'une couleur orange'): slot lamp = MI_SpecialBarrel_Lamp, beacon blink in orange (1, 0.4, 0.05) x 4 (x 12 read near white at the camera, one correction). Owner addition 2026-11-21 ('un peu d'espace autour des barils spéciaux', away, no number): SecondaryObjectives.csv SpecialBarrels FreeCells 1 (provisional): each wall special barrel gets 1 ring of plain layout rock carved to floor; rock-mass ones stay buried (a pocket would be sealed floor); the layout loader counts the carved cells as file rock. -game (t578_03b): object seen, danger circle, white blink, explosion, SPECIAL BARRELS 0/6 -> 1/6; normal barrel unchanged (t578_04scan s6). Fuse shake not visible on stills (same code path as before). Tests SpecialBarrel 2/2, LayoutLoader 3/3 pass.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
