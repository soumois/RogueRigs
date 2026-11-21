---
id: task-577-01-black-box-shot-damage
description: "Cpp: black box has 150 health, takes shot and explosion damage, shows hit feedback, breaks apart at 0 and counts"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: cpp

- goal: black box has 150 health, takes shot and explosion damage, shows hit feedback, breaks apart at 0 and counts
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), damage-numbers (vault/reference/gdd/weapons/damage-numbers.md), enemy-death (vault/reference/gdd/enemies/enemy-death.md), explosions (vault/reference/gdd/terrain/explosions.md)
- expected_output: see done_when
- done_when: Tests or a game run show: rifle shots and explosions lower a black box's health from 150; each hit triggers the white flash, sparks and damage numbers; the health bar appears after the first hit; at 0 it breaks apart without explosion damage, BLACK BOXES rises by 1 and the magenta data chip drops; the drone no longer digs it. Existing tests broken by the rule change are updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:03:35Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
