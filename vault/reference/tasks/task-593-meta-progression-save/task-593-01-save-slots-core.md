---
id: task-593-01-save-slots-core
description: "Cpp: Save system: 3 slots per Windows user with create, load, delete, the slot data and the save moments of ore-economy Meta-progression."
parent: task-593-meta-progression-save
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T15:15:49Z
- waiting_for: none
- result: URRSaveSubsystem (Source/RogueRigs/Save, commit 7b1de4bb): 3 slots as Slot<N>.sav under %LOCALAPPDATA%/RogueRigs/SaveSlots (per Windows user, outside the repo; -RRSaveDir override, -RRSaveSlot=N autoload), create/load/delete/list with card texts (dd-mm-yyyy HH:MM:SS, h:mm, runs), writes at creation, New Run/Retry (runs +1), run end once per run (run-lost screen, run-won screen, pause Exit), quit; rr.Save.List/Create/Load/Delete/Write. Build OK; RogueRigs.Save 1/1, RunFlow 5/5, Integration ConsoleExtractionWin, ShuttleTimeoutLoss, DeathRunLostScreen pass.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
