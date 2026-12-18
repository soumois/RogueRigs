---
id: task-623-03-bench-node
description: "Doc: Perf node under perf-stress-grid-cells with conditions, medians, controls, drift verdict and verdict; 3-line owner summary."
parent: task-623-flow-field-benchmark
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-623
- usage: included in the executor run of task-623
- runs: 1
- milestone: M2
- started: 2026-12-18T03:21:12Z
- waiting_for: none
- result: Perf node perf-flow-field-benchmark written (vault/reference/tech/performance/perf-stress-grid-cells/perf-flow-field-benchmark.md) with its link in perf-stress-grid-cells Relations; lint clean; both left UNCOMMITTED for the owner review (Q9), _paths.md entry too. Drift flagged (HEAD draw +1.1 ms, D vs B game thread +0.33 ms in S0 100 and Dig 100). Verdict: A to B flow peak 2.7 to 0.31 ms per frame; B/D to C game-thread averages in noise, gains in real-game flow peak (0.06 vs 0.37-0.61 ms) and goal lag (2 vs 9-14 frames). ALERT: executor run over the standard budget (1.66 M units at subtask 2): a three-worktree campaign of 87 runs, a measurement probe written for three code states and trace analysis.

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
