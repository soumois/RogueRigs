---
id: task-580-03-density-doc
description: "Doc: Update the spawner docs with the new values and the front detour filter rule."
parent: task-580-density-outside-hordes
kind: task
status: done
---
# Moins de robots collés au mineur entre les hordes: doc

- goal: Update the spawner docs with the new values and the front detour filter rule.
- agent: doc
- depends_on: task-580-02-density-capture
- inputs: sys-spawner (vault/reference/tech/systems/enemies/sys-spawner.md), sys-spawner-director (vault/reference/tech/systems/enemies/sys-spawner-director.md), sys-spawner-director-defaults (vault/reference/tech/systems/enemies/sys-spawner-director/sys-spawner-director-defaults.md), bp-enemy-spawner (vault/reference/tech/blueprints/world/bp-enemy-spawner.md)
- expected_output: see done_when
- done_when: The spawner, director defaults and (if its values changed) placed spawner docs state the new band, split, front filter and level 1 intervals with the date, lint clean, committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-580
- usage: included in the executor run of task-580
- runs: 1
- milestone: M2
- started: 2026-11-21T02:02:15Z
- waiting_for: none
- result: Commit 0cbd3073: sys-spawner (band 400-900 uu, split 45 / 40 / 15, detour ratio in every sector, rr.Spawner.LogBand, rr.Pacing.NearRadius and the 9.08 -> 6.17 measure), sys-spawner-cells-heading (front detour exemption removed 2026-11-20, new measured split), sys-spawner-director-defaults (Flow 10 -> 7.5 s, no lone robot after the first pack, values apply on every level, MakeLastLevel frozen). bp-enemy-spawner unchanged: no Blueprint or map value changed. Lint clean. Executor run over the light budget (see 01, 02).

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
