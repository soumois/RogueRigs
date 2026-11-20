---
id: task-569-01-cpp-check-fix
description: "Cpp: measure secondary items per level, fix what is missing or out of reach, double the counts"
parent: task-569-secondary-objectives-more-items
kind: task
status: in-progress
---
# Secondary objectives: fix missing items and double their count: cpp

- goal: measure secondary items per level, fix what is missing or out of reach, double the counts
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-557-armored-crates (vault/reference/tasks/task-557-armored-crates.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), task-559-special-barrels (vault/reference/tasks/task-559-special-barrels.md)
- expected_output: see done_when
- done_when: A logged sample of generated levels shows, per level, the drawn objective, the item count and their distance to the floor paths, before and after; A1 to A4 met; build green; tests updated only where they check the old counts.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T14:43:11Z
- waiting_for: none
- result: open

## Relations
- [[task-569-secondary-objectives-more-items]] — parent global task.
