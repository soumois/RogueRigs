---
id: task-580-03-density-doc
description: "Doc: Update the spawner docs with the new values and the front detour filter rule."
parent: task-580-density-outside-hordes
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:02:15Z
- waiting_for: none
- result: open

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
