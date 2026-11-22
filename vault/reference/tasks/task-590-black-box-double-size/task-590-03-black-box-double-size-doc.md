---
id: task-590-03-black-box-double-size-doc
description: "Doc: Black box and arena grid docs state the new size"
parent: task-590-black-box-double-size
kind: task
status: done
---
# Black box twice as big: doc

- goal: Black box and arena grid docs state the new size
- agent: doc
- depends_on: task-590-02-black-box-double-size-capture
- inputs: bp-black-box (vault/reference/tech/blueprints/world/bp-black-box.md), bp-arena-grid (vault/reference/tech/blueprints/world/bp-arena-grid.md)
- expected_output: see done_when
- done_when: bp-black-box and bp-arena-grid updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-590
- usage: included in the executor run of task-590
- runs: 1
- milestone: M2
- started: 2026-11-22T05:22:32Z
- waiting_for: none
- result: Commit 309f1deb: bp-black-box (BodyScale 2, HealthBarHeight 175, task-590 capture) and bp-arena-grid (BlackBoxCells 4, BlackBoxHeight 180, BlackBoxDamageNumberHeight 200) updated; lint clean. Budget ALERT (light, 40 turns / 0.6 M) at subtask 02: the Weapons AimAssistObjects test spot finder had to learn the bigger square, and rr.BlackBox.Goto needed the new face offset for the capture. Not updated (not in inputs): sys-objectives-black-boxes and sys-weapons-aim-assist may still say 2 x 2.

## Relations
- [[task-590-black-box-double-size]] — parent global task.
