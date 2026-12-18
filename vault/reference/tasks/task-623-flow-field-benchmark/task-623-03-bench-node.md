---
id: task-623-03-bench-node
description: "Doc: Perf node under perf-stress-grid-cells with conditions, medians, controls, drift verdict and verdict; 3-line owner summary."
parent: task-623-flow-field-benchmark
kind: task
status: in-progress
---
# Flow field benchmark: before slicing, sliced, worker thread: doc

- goal: Perf node under perf-stress-grid-cells with conditions, medians, controls, drift verdict and verdict; 3-line owner summary.
- agent: doc
- depends_on: task-623-02-bench-runs
- inputs: perf-stress-grid-cells (vault/reference/tech/performance/perf-stress-grid-cells.md), perf-stress-grid-perf-session (vault/reference/tech/performance/perf-stress-grid-cells/perf-stress-grid-perf-session.md)
- expected_output: see done_when
- done_when: A6 and A7 met: the new perf node and its link in `perf-stress-grid-cells` pass `lint.js` and stay uncommitted; the final report gives the 3-line French summary (peak game-thread flow-field cost A / B / C, maximum field age, noise stated plainly) and lists every uncommitted path, worktree and trace for the owner review.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-18T03:21:12Z
- waiting_for: none
- result: open

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
