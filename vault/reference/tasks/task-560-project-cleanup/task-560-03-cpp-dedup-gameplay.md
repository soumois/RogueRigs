---
id: task-560-03-cpp-dedup-gameplay
description: "Cpp: replace duplicated C++ in player, weapons, projectiles, combat and enemies with shared code"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: replace duplicated C++ in player, weapons, projectiles, combat and enemies with shared code
- agent: cpp
- depends_on: task-560-02-cpp-dead-code
- inputs: code-review-m1-gameplay (vault/reference/tech/conventions/code-review-m1/code-review-m1-gameplay.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), systems-core-index (vault/reference/tech/systems/core/systems-core-index.md), systems-combat-index (vault/reference/tech/systems/combat/systems-combat-index.md), systems-enemies-index (vault/reference/tech/systems/enemies/systems-enemies-index.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md)
- expected_output: see done_when
- done_when: No logic block is repeated in two or more classes of these systems where a shared helper, component or base class can hold it; behaviour unchanged (same numbers, same tests); Blueprint-overridden property names kept or redirected; builds; all automation tests pass; the result lists each merge (before places, shared code).
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T05:59:45Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
