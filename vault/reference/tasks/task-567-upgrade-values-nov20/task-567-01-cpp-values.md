---
id: task-567-01-cpp-values
description: "Cpp: new card values, no grey luck card, level-up yellow weight"
parent: task-567-upgrade-values-nov20
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-567
- usage: included in the executor run of task-567
- runs: 1
- milestone: M2
- started: 2026-11-20T14:34:14Z
- waiting_for: none
- result: Done in 71858338: UpgradeValues.csv targeted Damage/ReloadSpeed purple 0.4 yellow 0.6, MoveSpeed 0.03/0.05/0.08/0.12/0.16, Luck green 2 blue 5 purple 10 yellow 15 and Luck_Grey row removed (a grey draw on luck drops the choice, as Pierce); UpgradeRarities.csv Yellow LevelUpWeight 0.66. Build OK; RogueRigs.Upgrades 15/15 passed. Logged sample (RaritySources, seed 20261120): tier draws at luck 0 yellow 0.69 %; 10000 level-up offers of 3 cards: yellow in 2.42 % of offers (0.81 % per card), 989 luck cards, 0 grey luck. The 0.4 pt above 2.0 comes from the drop-and-redraw of Pierce (no row below blue) and Luck (no grey row): their surviving cards are biased up; weight left at the decided 0.66, reported to the owner. Tests changed: luck loop starts at green, Luck_Green replaces Luck_Grey, new offer sample check (1.5 to 2.6 %).

## Relations
- [[task-567-upgrade-values-nov20]] — parent global task.
