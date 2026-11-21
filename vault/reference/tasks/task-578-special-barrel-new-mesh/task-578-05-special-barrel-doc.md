---
id: task-578-05-special-barrel-doc
description: "Doc: bp and asset nodes of the special barrel updated"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
---
# Special barrel: new explosive object mesh, rules unchanged: doc

- goal: bp and asset nodes of the special barrel updated
- agent: doc
- depends_on: task-578-04-special-barrel-capture
- inputs: task-559-special-barrels (vault/reference/tasks/task-559-special-barrels.md), barrel-asset (vault/reference/tech/pipelines/barrel-asset.md)
- expected_output: see done_when
- done_when: The bp-* and asset nodes describing the special barrel state the new mesh as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 1
- milestone: M2
- started: 2026-11-21T16:42:19Z
- waiting_for: none
- result: c56dbdc3: bp-arena-grid (SpecialBarrelMesh default), sys-objectives-special-barrels (mesh swap, fuse data, orange lamp, FreeCells clearing), barrel-asset (marker replaced) and special-barrel-mesh (lamp x 4, in-game frames) state the build; lint clean. Not edited (gdd, not the executor's): objective-variants still says every secondary item carries the same blinking white beacon and does not cite the FreeCells space; the owner's orange lamp and the free space need that gdd update.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
