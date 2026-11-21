---
id: task-580-01-spawn-density-values
description: "Cpp: baseline measure, then the decided spawn band, heading split, front detour filter and level 1 pauses in effect; last-level profile frozen."
parent: task-580-density-outside-hordes
kind: task
status: done
---
# Moins de robots collés au mineur entre les hordes: cpp

- goal: Measure the baseline, then set the decided spawn band, heading split, front detour filter and level 1 pauses where L_ArenaM1 takes them, last-level profile frozen.
- agent: cpp
- depends_on: none
- inputs: enemies-current-values (vault/reference/gdd/enemies/enemies-current-values.md), enemies-spawn-rules (vault/reference/gdd/enemies/enemies-spawn-rules.md), enemies-tuning-history (vault/reference/gdd/enemies/enemies-tuning-history.md), sys-spawner (vault/reference/tech/systems/enemies/sys-spawner.md), sys-spawner-director (vault/reference/tech/systems/enemies/sys-spawner-director.md), sys-spawner-director-defaults (vault/reference/tech/systems/enemies/sys-spawner-director/sys-spawner-director-defaults.md), bp-enemy-spawner (vault/reference/tech/blueprints/world/bp-enemy-spawner.md)
- expected_output: see done_when
- done_when: Before any edit, one -game run of L_ArenaM1 gives the baseline: average robots within about 1500 uu of the miner between the first pack and the first horde lull, recorded in result. Then the values of the global acceptance A1 are in effect at run time (read back), every non-horde spawn and relocation in an after run is logged inside the new band, the same average is measured again, existing spawner and director tests whose expectations broke are updated and RogueRigs.Spawner* pass, committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-580
- usage: included in the executor run of task-580
- runs: 1
- milestone: M2
- started: 2026-11-21T01:45:24Z
- waiting_for: none
- result: Commit 9876d75b. Baseline (before any value edit, -game L_ArenaM1, pacing bot seed 1 profile 3, Saved/Captures/Task580Before): first pack 15 s to horde 0 lull 100.9 s, 86 one-second samples, average 9.08 robots within 1500 uu of the miner (13.69 alive). After (Saved/Captures/Task580After, same commands): 15 s to lull 110.1 s, 95 samples, average 6.17 within 1500 uu (13.32 alive), -32 %. Read back at run time from the placed spawner (rr.Spawner.LogBand 1 settings line): band 400-900 uu, split 45 / 40 / 15, detour ratio 1.5 in every sector (front exemption removed), MaxAlive 80, Flow waves 10 -> 7.5 s over 210 s, hordes 34-51 unchanged; MakeLastLevel untouched. All 307 non-horde spawns (410-900 uu) and 144 relocations (403-896 uu) inside 400-900. No per-level director override exists and the placed spawner has none, so every level of the run (1 to 4, including level 2 of the owner video) takes these values. Lone robots after the first pack: none existed before (only the Isolated phase 1-15 s spawns lone chasers every 2.35 s, unchanged), so 'at most one every 4 s' holds with none; nothing added. Added rr.Spawner.LogBand (cvar) and the 'N within R uu' count on the pacing status line (rr.Pacing.NearRadius 1500). Tests: RRSpawnerTests and RRSpawnerDirectorTests expectations moved to the new band, split, first contact (now 6.25 s, bound 8 s) and wave gaps; RogueRigs.Spawner 23/23 pass.

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
