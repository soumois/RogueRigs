---
id: task-587-02-aim-assist-distance-doc
description: "Doc: Weapon system doc states the distance angle of the aim assist"
parent: task-587-aim-assist-distance
kind: task
status: done
---
# Aim assist angle grows a little with distance: doc

- goal: Weapon system doc states the distance angle of the aim assist
- agent: doc
- depends_on: task-587-01-aim-assist-distance-curve
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: sys-weapons describes the distance curve and where its values live; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-587
- usage: included in the executor run of task-587
- runs: 1
- milestone: M2
- started: 2026-11-22T04:36:26Z
- waiting_for: none
- result: Done (c56f8099). sys-weapons-aim-assist: FAssistAngle, distance angle rule (near angle up to AimAssistNearDistance, linear to AimAssistFarDeg at Range, same angle for cone and turn), CSV columns, entry points, both tests; sys-weapons data and hub lines name the three columns. Lint clean (node still over 400 words, as before).

## Relations
- [[task-587-aim-assist-distance]] — parent global task.
