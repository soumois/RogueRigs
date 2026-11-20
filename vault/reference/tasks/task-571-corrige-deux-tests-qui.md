---
id: task-571-corrige-deux-tests-qui
description: "Global task: Réglage (no planner): Corrige les deux tests qui échouent : RogueRigs.RunFlow.EliteShooterKind (attend l'échelle 1,5, elle vaut 1,75 depuis task-564) ..."
parent: tasks-done-index
kind: task
status: done
---
# Réglage: Corrige les deux tests qui échouent : RogueRigs.RunFlow.EliteShooterKind (attend l'échelle 1,5, elle vaut 1,75 depuis task-564) ...

- request: Owner 2026-11-20, verbatim: "Corrige les deux tests qui échouent : RogueRigs.RunFlow.EliteShooterKind (attend l'échelle 1,5, elle vaut 1,75 depuis task-564) et RogueRigs.Cheats.LightHalo (vérifier d'abord s'il échoue avant nos changements du 2026-11-20 ; ne corriger que ce qui vient de nos changements, sinon le signaler).". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-20, the request itself, réglage family)
- milestone: M2
- next_step: none
- started: 2026-11-20T16:22:10Z
- waiting_for: none
- executor_tokens: input 28, cache write 56386, cache read 555422, output 4370
- executor_usage: runs 1, turns 14, context start 16k peak 56k, resumes 0, 2 min, units 0.15 M, USD 0.48
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. RogueRigs.RunFlow.EliteShooterKind now expects visual scale 1.75 (task-564 value in RRRunFlowSubsystem), build OK, test 1/1 pass. RogueRigs.Cheats.LightHalo still fails (2 point lights on the miner, expected 1; 1 left after off, expected 0): the extra light is BP_Miner FloorWallLight (task-425, 2026-11-04), no 2026-11-20 commit touched BP_Miner, the cheat code or its test, so it predates our changes and is reported to the owner, not fixed. Lint clean via task-next.

## Subtasks
1. task-571-01-corrige-deux-tests-qui (vault/reference/tasks/task-571-corrige-deux-tests-qui/task-571-01-corrige-deux-tests-qui.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-571-01-corrige-deux-tests-qui]] — step 1, executor.
- [[request-families]] — the family path this task follows.
