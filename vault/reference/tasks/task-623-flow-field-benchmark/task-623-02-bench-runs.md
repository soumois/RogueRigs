---
id: task-623-02-bench-runs
description: "Cpp: Full interleaved campaign: five configurations, all scenarios, 3 runs each, plus the Dig 400 Insights traces."
parent: task-623-flow-field-benchmark
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-623
- usage: included in the executor run of task-623
- runs: 1
- milestone: M2
- started: 2026-12-18T01:42:55Z
- waiting_for: none
- result: 87 interleaved runs (3 rounds, each a seeded shuffle of A-E x S0 100+400, Chain100, Dig100, Dig400 and C-E x Game 150/250/400 seeds 1-3; order in C:/Workspace/RogueRigs-bench/results/plan.json), all ok first time, no rerun; 1 h 34 min of runs, 01:43-03:17 UTC 2026-12-18. Same launcher args (1920x1080 -game, t.MaxFPS 0, r.VSync 0, settle 5 / measure 20; game settle 30 / measure 60); frames not paced (3100-4500 per 20 s). Owner's profile, nothing closed (Steam, Battle.net, uTorrent, Discord, Epic, WhatsApp, Parsec, ChatGPT, NVIDIA overlay...); idle CPU before rounds 1/2/3: 4.2 / 9.8 / 16.3 %, results/env-*.txt. Raw per run in <worktree>/Saved/Bench623/<id>/ (Stress CSV, Bench CSV, game log, launcher output), index results/index.csv, medians results/summary.csv. Insights Dig 400 traces: A/Saved/Traces/task623_A_Dig400.utrace, B/.../task623_B_Dig400.utrace, HEAD/.../task623_C_Dig400.utrace, game-thread timer exports results/traces/timers_*.csv. Nothing committed.

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
