---
id: task-578-04-special-barrel-capture
description: "Capture: game captures of the new explosive object beside a normal barrel and during its fuse"
parent: task-578-special-barrel-new-mesh
kind: task
status: in-progress
---
# Special barrel: new explosive object mesh, rules unchanged: capture

- goal: game captures of the new explosive object beside a normal barrel and during its fuse
- agent: capture
- depends_on: task-578-03-special-barrel-mesh-wire
- inputs: barrel (vault/reference/gdd/terrain/barrel.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 the new object with its white beacon and a normal barrel are both visible and look different; C2 a frame during the fuse shows the danger circle and the blink on the new mesh; C3 after the explosion SPECIAL BARRELS is one higher. Frames sent to the owner with the before look.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T16:41:15Z
- waiting_for: none
- result: open

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
