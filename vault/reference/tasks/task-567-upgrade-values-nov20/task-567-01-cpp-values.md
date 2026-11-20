---
id: task-567-01-cpp-values
description: "Cpp: new card values, no grey luck card, level-up yellow weight"
parent: task-567-upgrade-values-nov20
kind: task
status: in-progress
---
# Upgrades: targeted damage and reload, move speed, luck, yellow level-up chance: cpp

- goal: new card values, no grey luck card, level-up yellow weight
- agent: cpp
- depends_on: none
- inputs: upgrades (vault/reference/gdd/weapons/upgrades.md), rarities (vault/reference/gdd/weapons/rarities.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: Cards give the A1 to A3 values; no grey luck card in a logged draw sample; level-up yellow weight 0.66 and a logged sample of level-up offers at luck 0 holds a yellow card about 2 % of the time; tests updated only where they check old values; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T14:34:14Z
- waiting_for: none
- result: open

## Relations
- [[task-567-upgrade-values-nov20]] — parent global task.
