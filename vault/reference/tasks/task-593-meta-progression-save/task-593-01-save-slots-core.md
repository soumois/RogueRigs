---
id: task-593-01-save-slots-core
description: "Cpp: Save system: 3 slots per Windows user with create, load, delete, the slot data and the save moments of ore-economy Meta-progression."
parent: task-593-meta-progression-save
kind: task
status: in-progress
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: cpp

- goal: Save system: 3 slots per Windows user with create, load, delete, the slot data and the save moments of ore-economy Meta-progression.
- agent: cpp
- depends_on: none
- inputs: ore-economy (vault/reference/gdd/run/ore-economy.md), main-menu (vault/reference/gdd/run/main-menu.md), options-screen (vault/reference/gdd/run/options-screen.md)
- expected_output: see done_when
- done_when: Slots can be created, loaded, deleted and listed (empty or with Last Save, Play Time, Runs Started); data survives a relaunch, per Windows user, outside the repository; runs started, play time and last save update at the moments listed in ore-economy; build passes and the existing tests still pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-24T15:15:49Z
- waiting_for: none
- result: open

## Relations
- [[task-593-meta-progression-save]] — parent global task.
