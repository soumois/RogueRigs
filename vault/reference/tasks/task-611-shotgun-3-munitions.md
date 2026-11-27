---
id: task-611-shotgun-3-munitions
description: "Global task: Réglage (no planner): Shotgun 3 munitions"
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Réglage: Shotgun 3 munitions

- request: Owner 2026-11-27, verbatim: "Shotgun 3 munitions". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-27, the request itself, réglage family)
- milestone: M2
- next_step: task-611-01-shotgun-3-munitions
- started: 2026-11-27T17:33:25Z
- waiting_for: none
- result: open

## Subtasks
1. task-611-01-shotgun-3-munitions (vault/reference/tasks/task-611-shotgun-3-munitions/task-611-01-shotgun-3-munitions.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-611-01-shotgun-3-munitions]] — step 1, executor.
- [[request-families]] — the family path this task follows.
