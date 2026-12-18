---
id: task-623-01-bench-setup
description: "Cpp: Three worktrees built, stress tooling and measurement aligned in every state, FlowField tests run on each."
parent: task-623-flow-field-benchmark
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-623
- usage: included in the executor run of task-623
- runs: 1
- milestone: M2
- started: 2026-12-18T01:24:55Z
- waiting_for: none
- result: Worktrees C:/Workspace/RogueRigs-bench/A (827fc8e08), B (e0f9d26df), HEAD (5664cc6b8), detached, built RogueRigsEditor Development UE 5.8 (ue.js build OK x3); main copy not built or run. Measurement/tooling additions, all uncommitted: new Debug/RRBenchProbe.h/.cpp (identical in A, B, HEAD; reads the flow field from outside through a derived access struct at OnWorldTickStart: GT flow work per frame, rebuild ms, HEAD worker ms per pass, cell-opening field age, goal lag) + Debug/RRBenchProbeConfig.h (only per-state line, RR_BENCH_FLOW_STATE 1/2/3); 5 hook lines in each Debug/RRStressSubsystem.cpp (include, HandleCellDestroyed, measure begin, FinishStep, WriteResults -> Bench_<time>.csv); A and B get HEAD's Scripts/Run-StressTest.ps1 (only the task-402 MSYS map fix differs) and Tools/unreal/ue.js (5664cc6b8) to build and test; no flow-field code touched. A runs 67 uu as rr.Stress.Subdivide 3 of the 200 uu arena_m1 (A has no 67 uu map; B and HEAD load arena_m1_fine). Driver C:/Workspace/RogueRigs-bench/bench.js. Smoke Dig 100 (settle 3, measure 6) ok for A..E and Game 150 for C, D: every A4 metric written (A rebuild 1.47 ms avg / 2.54 max; field age 1-2 frames; C worker pass avg 0.010 ms). RogueRigs.FlowField.*: A 6/6, B 9/9, HEAD 9/9 pass (BudgetAt67uu goal age max B 7 frames, HEAD worker 1 frame; full rebuild 1.25-1.27 ms). Nothing committed.

## Relations
- [[task-623-flow-field-benchmark]] — parent global task.
