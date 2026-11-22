---
id: task-588-03-aim-laser-raw-aim-doc
description: "Doc: Aim indicator and weapon docs state that the laser shows the raw aim only"
parent: task-588-aim-laser-raw-aim
kind: task
status: in-progress
---
# Aim laser never moved by the aim assist; only the bullets turn: doc

- goal: Aim indicator and weapon docs state that the laser shows the raw aim only
- agent: doc
- depends_on: task-588-02-aim-laser-raw-aim-capture
- inputs: sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: sys-aim-indicator and sys-weapons updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T04:54:43Z
- waiting_for: none
- result: open

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
