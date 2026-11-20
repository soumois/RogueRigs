---
id: task-568-02-doc
description: "Doc: sys-upgrades piercing rows and the DRGS explanation"
parent: task-568-piercing-values
kind: task
status: done
---
# Piercing: fixed values global -/-/-/+1/+2, targeted -/-/+1/+2/+3: doc

- goal: sys-upgrades piercing rows and the DRGS explanation
- agent: doc
- depends_on: task-568-01-cpp-values
- inputs: upgrades (vault/reference/gdd/weapons/upgrades.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades
- expected_output: see done_when
- done_when: sys-upgrades states the new piercing rows; upgrades holds a dated note on how DRGS computes piercing, with the source; the French explanation is in the Executor report; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-568
- usage: included in the executor run of task-568
- runs: 1
- milestone: M2
- started: 2026-11-20T14:41:43Z
- waiting_for: none
- result: 4be16222: sys-upgrades states Pierce rows global 0/1/2, targeted 1/2/3, GetUpgradeValue false on 0, measured sample; upgrades holds the dated DRGS piercing note with the wiki source (Add Punch rare 25 % / epic 50 %, High Caliber Rounds epic 50 % / legendary 100 %; the page gives no formula). Lint clean. French explanation in the Executor report.

## Relations
- [[task-568-piercing-values]] — parent global task.
