---
id: task-553-02-doc
description: "Doc: Update the upgrade system doc if it quotes values or the targeted rule"
parent: task-553-card-values-drgs
kind: task
status: todo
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-553-card-values-drgs]] — parent global task.
