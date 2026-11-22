---
id: task-589-02-aim-assist-objects-doc
description: "Doc: Weapon system doc lists the aim assist targets"
parent: task-589-aim-assist-objects
kind: task
status: in-progress
---
# Aim assist also targets barrels, special barrels and black boxes: doc

- goal: Weapon system doc lists the aim assist targets
- agent: doc
- depends_on: task-589-01-aim-assist-objects-targets
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: sys-weapons lists the targets and the tie rule; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T05:12:30Z
- waiting_for: none
- result: open

## Relations
- [[task-589-aim-assist-objects]] — parent global task.
