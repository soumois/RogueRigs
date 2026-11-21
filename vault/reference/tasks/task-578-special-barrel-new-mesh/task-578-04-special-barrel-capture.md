---
id: task-578-04-special-barrel-capture
description: "Capture: game captures of the new explosive object beside a normal barrel and during its fuse"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 4
- milestone: M2
- started: 2026-11-21T16:41:15Z
- waiting_for: none
- result: C1 seen: Saved/Captures/t578_04scan/c1_crop-s6.png, the new crate with its lamp and a normal barrel in one frame at the game camera, clearly different (square crate against tall cylinder). C2 seen: Saved/Captures/t578_04/zoom-fuse1.png and zoom-fuse3.png, danger circle and white blink on the new mesh; lamp lit orange at rest (zoom-rest1.png, dim in zoom-rest2.png). C3 seen: Saved/Captures/t578_04/c3_counter.png, SPECIAL BARRELS 0/6 -> 1/6. The wall barrel stands in its carved 1-ring notch (FreeCells 1). Before/after sheet: Saved/Captures/t578_04/before_after.png. 4 launches (t578_03, t578_03b, t578_04scan, t578_04). Unverified: the fuse shake (stills only); the explosion chained into the nearby normal barrel, as barrel rules want.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
