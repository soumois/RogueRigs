---
id: task-623-01-bench-setup
description: "Cpp: Three worktrees built, stress tooling and measurement aligned in every state, FlowField tests run on each."
parent: task-623-flow-field-benchmark
kind: task
status: in-progress
---
# Flow field benchmark: before slicing, sliced, worker thread: cpp

- goal: Three worktrees built, stress tooling and measurement aligned in every state, FlowField tests run on each.
- agent: cpp
- depends_on: none
- inputs: sys-stress (vault/reference/tech/systems/tools/sys-stress.md), sys-stress-run-modes (vault/reference/tech/systems/tools/sys-stress/sys-stress-run-modes.md), sys-flow-field (vault/reference/tech/systems/world/sys-flow-field.md), sys-flow-field-updates (vault/reference/tech/systems/world/sys-flow-field/sys-flow-field-updates.md), sys-automation-tests (vault/reference/tech/systems/tools/sys-automation-tests.md), build-toolchain (vault/reference/tech/pipelines/build-toolchain.md), perf-stress-test-m1 (vault/reference/tech/performance/perf-stress-test-m1.md)
- expected_output: see done_when
- done_when: Worktrees A (827fc8e08), B (e0f9d26df) and HEAD (5664cc6b8) exist at the Q8 place and build RogueRigsEditor Development; the main working copy is unchanged; every backport or measurement addition is stress or measurement tooling only, identical where it applies, and listed with its source commit; one short run per configuration A to E proves every A4 metric is written to the results or marked not measured with its reason; `RogueRigs.FlowField.*` pass or fail per test recorded for A, B and HEAD. Nothing committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-18T01:24:55Z
- waiting_for: none
- result: open

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
