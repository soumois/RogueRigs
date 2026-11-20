---
id: task-565-05-doc
description: "Doc: sys and bp nodes of the elite shell, arm and timing"
parent: task-565-elite-shooter-lob-shot
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle: doc

- goal: sys and bp nodes of the elite shell, arm and timing
- agent: doc
- depends_on: task-565-04-capture
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), sys-ground-telegraph (vault/reference/tech/systems/combat/sys-ground-telegraph.md)
- expected_output: see done_when
- done_when: sys-* and bp-* nodes describe the always-lob shot, fire timing, arm angle, size and trail; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-565
- usage: included in the executor run of task-565
- runs: 1
- milestone: M2
- started: 2026-11-20T12:21:50Z
- waiting_for: none
- result: Commit of sys-enemies-shooter-elite (rewritten: arc, timing, arm, data, tests), bp-shooter (arm_565 pivot), bp-elite-shell (scale 0.525, TrailFX, trail_565, OnLaunch), bp-robot-eye-material (arm_pitch_565 in MF_RobotAnimWPO), sys-ground-telegraph (elite shell user). Lint clean. Over the standard budget since subtask 02 (see 02/03 results).

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
