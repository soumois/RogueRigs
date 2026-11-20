---
id: task-566-04-doc
description: "Doc: sys/bp nodes and ground-telegraph use"
parent: task-566-elite-shooter-lob-aim
kind: task
status: done
---
# Elite shooter: dotted arc aim toward the circle centre: doc

- goal: sys/bp nodes and ground-telegraph use
- agent: doc
- depends_on: task-566-03-capture
- inputs: ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: ground-telegraph lists the elite aim use; sys-* and bp-* nodes updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-566
- usage: included in the executor run of task-566
- runs: 1
- milestone: M2
- started: 2026-11-20T14:32:34Z
- waiting_for: none
- result: Commit 41609bbe. Updated sys-enemies-shooter-elite (aim line, Elite Shell|Aim data, EliteAimArc test, commits), bp-elite-shell (AimArc component, aim_566: Sphere + MI_GB_Laser, M_GreyBox ISM flag, script), sys-ground-telegraph (elite user: arc shown with the zone), ground-telegraph gdd Uses (elite shooter zone with its dotted aim arc) and Relations, bp-shooter elite_556_02 marked superseded (1.5 scale and muzzle constant -> 1.75 of elite_564_02). Lint clean.

## Relations
- [[task-566-elite-shooter-lob-aim]] — parent global task.
