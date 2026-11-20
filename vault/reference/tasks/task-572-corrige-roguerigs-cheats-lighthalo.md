---
id: task-572-corrige-roguerigs-cheats-lighthalo
description: "Global task: Réglage (no planner): Corrige RogueRigs.Cheats.LightHalo : le test doit compter seulement la lumière de halo ajoutée par le cheat, ..."
parent: tasks-done-index
kind: task
status: done
---
# Réglage: Corrige RogueRigs.Cheats.LightHalo : le test doit compter seulement la lumière de halo ajoutée par le cheat, ...

- request: Owner 2026-11-20, verbatim: "Corrige RogueRigs.Cheats.LightHalo : le test doit compter seulement la lumière de halo ajoutée par le cheat, pas toutes les lumières ponctuelles du mineur (le Blueprint du mineur a FloorWallLight depuis task-425). Ne change que le test.". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-20, the request itself, réglage family)
- milestone: M2
- next_step: none
- started: 2026-11-20T17:39:30Z
- waiting_for: none
- executor_tokens: input 14, cache write 39734, cache read 180636, output 2088
- executor_usage: runs 1, turns 7, context start 16k peak 40k, resumes 0, 2 min, units 0.08 M, USD 0.28
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Test only: RogueRigs.Cheats.LightHalo counts the miner point lights before the cheat (Blueprint FloorWallLight, task-425) and expects that count +1 while on and the same count after off. Build OK, RogueRigs.Cheats 3 passed 0 failed. No asset, no system, no gameplay code changed.

## Subtasks
1. task-572-01-corrige-roguerigs-cheats-lighthalo (vault/reference/tasks/task-572-corrige-roguerigs-cheats-lighthalo/task-572-01-corrige-roguerigs-cheats-lighthalo.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-572-01-corrige-roguerigs-cheats-lighthalo]] — step 1, executor.
- [[request-families]] — the family path this task follows.
