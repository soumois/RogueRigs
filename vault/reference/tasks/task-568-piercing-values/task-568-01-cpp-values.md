---
id: task-568-01-cpp-values
description: "Cpp: new piercing values per target and tier"
parent: task-568-piercing-values
kind: task
status: done
---
# Piercing: fixed values global -/-/-/+1/+2, targeted -/-/+1/+2/+3: cpp

- goal: new piercing values per target and tier
- agent: cpp
- depends_on: none
- inputs: upgrades (vault/reference/gdd/weapons/upgrades.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: Piercing cards give A1 and A2 values; a logged draw sample shows no blue global piercing card; tests updated only where they check old values; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-568
- usage: included in the executor run of task-568
- runs: 1
- milestone: M2
- started: 2026-11-20T14:37:25Z
- waiting_for: none
- result: b93f66f1: UpgradeValues.csv Pierce rows global 0/1/2 (blue/purple/yellow), targeted 1/2/3; GetUpgradeValue returns false on a 0 value (no card of that target at that tier). Build green; RogueRigs.Weapons.PierceUpgrade 1/1 (400 offers: 15 piercing cards, all weapons G/g/B/P/Y 0/0/0/3/0, one weapon 0/0/5/6/1; no blue all-weapons card), RogueRigs.Upgrades 15/15, RogueRigs.Text.UpgradeCardFlavor 1/1 (helper now picks each stat's lowest tier with a card; it also failed on the grey luck row removed by task-567).

## Relations
- [[task-568-piercing-values]] — parent global task.
