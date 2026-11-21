---
id: task-577-07-black-box-doc
description: "Doc: sys and bp nodes of the black box updated"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: doc

- goal: sys and bp nodes of the black box updated
- agent: doc
- depends_on: task-577-06-black-box-capture
- inputs: task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: The sys-* and bp-* nodes describing the black box and its generator placement state the new rules, mesh and feedback as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T17:02:10Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
