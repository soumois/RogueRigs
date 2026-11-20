---
id: task-567-02-doc
description: "Doc: sys-upgrades values and weights"
parent: task-567-upgrade-values-nov20
kind: task
status: done
---
# Upgrades: targeted damage and reload, move speed, luck, yellow level-up chance: doc

- goal: sys-upgrades values and weights
- agent: doc
- depends_on: task-567-01-cpp-values
- inputs: sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: sys-upgrades states the new rows, the missing grey luck row and the level-up yellow weight; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-567
- usage: included in the executor run of task-567
- runs: 1
- milestone: M2
- started: 2026-11-20T14:36:23Z
- waiting_for: none
- result: Done in 7b7fb8b4: sys-upgrades states the task-567 rows (targeted Damage/ReloadSpeed purple and yellow, MoveSpeed, Luck), the missing Luck_Grey row (grey luck draw dropped and redrawn), the Yellow LevelUpWeight 0.66 with the measured 10 000-offer sample (2.42 % of offers with a yellow card, 0 grey luck) and refreshed tier shares; lint clean.

## Relations
- [[task-567-upgrade-values-nov20]] — parent global task.
