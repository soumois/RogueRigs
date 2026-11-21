---
id: task-578-03-special-barrel-mesh-wire
description: "Bp: special barrel uses the new mesh with fuse shake, blink, explosion and beacon working"
parent: task-578-special-barrel-new-mesh
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T16:36:34Z
- waiting_for: none
- result: open

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
