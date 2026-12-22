---
id: perf-flow-field-benchmark
description: "Same-session flow field benchmark (task-623, 2026-12-18): full BFS (A), time-sliced (B), worker thread (C) and HEAD controls; medians, drift, verdict."
parent: perf-stress-grid-cells
kind: doc
---
# Flow field benchmark: full BFS, time-sliced, worker thread (task-623, 2026-12-18)

## Conditions
- Worktrees `C:\Workspace\RogueRigs-bench\` A `827fc8e08`, B `e0f9d26df`, HEAD `5664cc6b8`, RogueRigsEditor Development, UE 5.8. C = HEAD `rr.FlowField.Async 1`, D = Async 0, E = Async 0 + `BudgetMs 0`.
- Added (measurement only, uncommitted): `Debug/RRBenchProbe.h/.cpp` (same in A, B, HEAD; one config line differs) and 5 hook lines in `RRStressSubsystem.cpp`; HEAD's `Run-StressTest.ps1` and `Tools/unreal/ue.js` copied to A and B. No flow-field code touched.
- A has no 67 uu map: `rr.Stress.Subdivide 3` of `arena_m1`; B and HEAD load `arena_m1_fine`.
- [[sys-stress]] launcher, editor `-game` 1920 × 1080, not paced (3100–4500 frames per 20 s). Settle 5 s, measure 20 s; game mode settle 30 s, measure 60 s.
- 87 runs, 3 rounds, seeded shuffle order. Owner's apps open; idle CPU 4 / 10 / 16 % before rounds 1 / 2 / 3. Raw data: `results/` of the bench folder.
- Probe: once per frame, before robots move. Flow = game-thread flow ms of frames with work. Age = frames from a cell's destruction to the first frame whose field holds it.

## Medians of 3 runs (spread), ms
| Run | A | B | C | D | E |
|---|---|---|---|---|---|
| S0 400 game avg | 4.95 (0.03) | 4.56 (0.03) | 4.60 (0.06) | 4.55 (0.04) | 4.58 (0.01) |
| Dig 100 game avg | 4.01 (0.06) | 3.07 (0.01) | 3.39 (0.02) | 3.38 (0.02) | 3.39 (0.03) |
| Dig 400 frame avg / p99 | 5.57 / 7.99 | 5.11 / 6.62 | 6.33 / 7.85 | 6.37 / 7.96 | 6.35 / 7.82 |
| Dig 400 game avg (spread) / p99 / max | 5.57 (0.14) / 8.10 / 9.77 | 4.68 (0.02) / 6.52 / 8.31 | 4.63 (0.04) / 6.34 / 8.52 | 4.65 (0.05) / 6.33 / 9.50 | 4.63 (0.02) / 6.13 / 9.17 |
| Dig 400 flow frames, avg / max | 1439, 1.47 / 2.69 | 1425, 0.007 / 0.30 | 2842, 0.027 / 0.20 | 1425, 0.006 / 0.30 | 1425, 0.006 / 0.30 |
| Chain 100 flow max (blocks) | 2.48 (1838) | 0.18 (1713) | 0.08 (4920) | 0.27 (4920) | 0.27 (4920) |
| Dig field age max, frames | 1 | 1 | 2 | 1 | 1 |
| Game 400 game avg / p99 | n/a | n/a | 9.80 / 16.74 | 10.95 / 16.54 | 10.11 / 16.71 |
| Game flow max, 150 / 400 | n/a | n/a | 0.06 / 0.06 | 0.46 / 0.37 | 1.76 / 2.30 |
| Game goal lag max, frames | n/a | n/a | 2 | 9–14 | 0 |

- A full rebuild: 1.46–1.57 ms avg, max 3.03 ms. C worker: dig pass 0.006 ms avg, max 0.56 ms; goal rebuild 1.19–1.23 ms avg, max 2.58 ms.
- Chain age (A/B 490–500, HEAD 126–136 frames) counts cells reached only after a later blast; not field staleness.
- Real game not run on A and B: game mode came with task-067 (Q3).
- `RogueRigs.FlowField.*`: A 6/6, B 9/9, HEAD 9/9 pass. `BudgetAt67uu`: full rebuild 1.25–1.27 ms; goal age max B 7 frames, HEAD worker 1.
- Traces (Dig 400, game thread per frame): A 4.9 ms, CharacterMovement 1.43; the BFS has no scope and adds about 0.6 ms of `UWorld_Tick` exclusive time (1.09 vs 0.49 in B). B 3.9 ms, CharacterMovement 1.02; flow slices not visible. C 3.9 ms, of which 1.70 ms `GameThreadWaitForTask` (draw bound) and robot movement 0.38 ms; the worker job has no scope, so it does not show.

## Verdict
- Drift: HEAD runs 1.1–1.2 ms slower per frame (draw thread 5.6 vs 4.4 ms). D vs B game thread: S0 100 +0.33 and Dig 100 +0.32 ms, beyond the spreads, so drift. S0 400 and Dig 400 are level. HEAD chain breaks 4920 blocks against 1713: not comparable.
- A → B: flow peak 2.7 → 0.31 ms per frame; Dig 400 game avg −0.88 ms, beyond the spreads. A to B code drift explains about 0.4 ms (S0 400 already −0.39).
- B/D → C: game-thread averages within noise in Dig, S0 and Game 250 and 400. Game 150: C −0.27 ms, at the edge of the spreads. Gains beyond the spreads: flow peak in real game 0.06 ms against 0.37–0.61 (D) and 1.8–2.4 (E), and goal lag 2 frames against 9–14 (D). Cost: cell age 2 frames instead of 1.

## Relations
- [[perf-stress-grid-cells]] — parent hub: cell size results and later sections.
- [[perf-stress-grid-perf-session]] — the earlier Async 1 / 0 comparison this replaces with same-session runs.
- [[perf-stress-grid-fine-grid]] — task-029-02 numbers of states A and B.
- [[sys-flow-field]] — the three update paths measured.
- [[sys-stress]] — launcher and modes used.
- [[task-623-flow-field-benchmark]] — the task that produced this benchmark.
