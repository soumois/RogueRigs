---
id: task-623-02-bench-runs
description: "Cpp: Full interleaved campaign: five configurations, all scenarios, 3 runs each, plus the Dig 400 Insights traces."
parent: task-623-flow-field-benchmark
kind: task
status: in-progress
---
# Flow field benchmark: before slicing, sliced, worker thread: cpp

- goal: Full interleaved campaign: five configurations, all scenarios, 3 runs each, plus the Dig 400 Insights traces.
- agent: cpp
- depends_on: task-623-01-bench-setup
- inputs: perf-stress-test-m1 (vault/reference/tech/performance/perf-stress-test-m1.md), perf-stress-grid-fine-grid (vault/reference/tech/performance/perf-stress-grid-cells/perf-stress-grid-fine-grid.md), perf-stress-grid-perf-session (vault/reference/tech/performance/perf-stress-grid-cells/perf-stress-grid-perf-session.md), perf-trace-m1 (vault/reference/tech/performance/perf-trace-m1.md), sys-stress (vault/reference/tech/systems/tools/sys-stress.md)
- expected_output: see done_when
- done_when: Every run of A3 done (configurations A to E, S0 100 and 400, Chain 30 at 100, Dig at 100 and 400, Real game per Q3), 3 runs each in a recorded interleaved order, with the processes and idle CPU noted before each series and identical launch arguments; per-run raw results (CSV and logs) kept in the worktrees and indexed; one Dig 400 Insights trace for A, B and C. A failed or aborted run is rerun and both are noted. Nothing committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-18T01:42:55Z
- waiting_for: none
- result: open

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
