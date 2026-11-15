---
id: task-560-04-cpp-dedup-world-ui
description: "Cpp: replace duplicated C++ in grid, objectives, pickups, pools, spawner, UI and tools with shared code"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: replace duplicated C++ in grid, objectives, pickups, pools, spawner, UI and tools with shared code
- agent: cpp
- depends_on: task-560-03-cpp-dedup-gameplay
- inputs: code-review-m1-systems (vault/reference/tech/conventions/code-review-m1/code-review-m1-systems.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), systems-world-index (vault/reference/tech/systems/world/systems-world-index.md), systems-ui-index (vault/reference/tech/systems/ui/systems-ui-index.md), systems-tools-index (vault/reference/tech/systems/tools/systems-tools-index.md), ui-shared-pieces (vault/reference/tech/ui-shared-pieces.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md)
- expected_output: see done_when
- done_when: Same criteria as cpp-dedup-gameplay for these systems (lookups, cell searches, CSV loading, widgets helpers included); builds; all automation tests pass; the result lists each merge.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T06:08:42Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
