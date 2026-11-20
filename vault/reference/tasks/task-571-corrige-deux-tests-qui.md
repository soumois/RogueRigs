---
id: task-571-corrige-deux-tests-qui
description: "Global task: Réglage (no planner): Corrige les deux tests qui échouent : RogueRigs.RunFlow.EliteShooterKind (attend l'échelle 1,5, elle vaut 1,75 depuis task-564) ..."
parent: tasks-to-do-index
kind: task
status: in-progress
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
- next_step: task-571-01-corrige-deux-tests-qui
- started: 2026-11-20T16:22:10Z
- waiting_for: none
- result: open

## Subtasks
1. task-571-01-corrige-deux-tests-qui (vault/reference/tasks/task-571-corrige-deux-tests-qui/task-571-01-corrige-deux-tests-qui.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-571-01-corrige-deux-tests-qui]] — step 1, executor.
- [[request-families]] — the family path this task follows.
