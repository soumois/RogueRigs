---
id: task-553-02-doc
description: "Doc: Update the upgrade system doc if it quotes values or the targeted rule"
parent: task-553-card-values-drgs
kind: task
status: done
---
# Upgrade card values based on DRGS at luck 0: doc

- goal: Update the upgrade system doc if it quotes values or the targeted rule
- agent: doc
- depends_on: task-553-01-values
- inputs: sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: sys-upgrades matches the table as built (per-row targeted values); lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-553
- usage: included in the executor run of task-553
- runs: 1
- milestone: M2
- started: 2026-11-14T14:51:27Z
- waiting_for: none
- result: sys-upgrades data line: TargetedValue per row replaces TargetedMultiplier 1.5, values cited from UpgradeValues.csv only (no copied numbers), GetUpgradeValue rule, pierce TargetedValue = GlobalValue; Relations note ValueLookup checks targeted > global. Lint clean. Commit ca0ca9c7.

## Relations
- [[task-553-card-values-drgs]] — parent global task.
