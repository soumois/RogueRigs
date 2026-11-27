---
id: task-612-carabine-damage-45-portee
description: "Global task: Réglage (no planner): Carabine damage 45 et portée 2000"
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Réglage: Carabine damage 45 et portée 2000

- request: Owner 2026-11-27, verbatim: "Carabine damage 45 et portée 2000". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-27, the request itself, réglage family)
- milestone: M2
- next_step: task-612-01-carabine-damage-45-portee
- started: 2026-11-27T17:39:19Z
- waiting_for: none
- result: open

## Subtasks
1. task-612-01-carabine-damage-45-portee (vault/reference/tasks/task-612-carabine-damage-45-portee/task-612-01-carabine-damage-45-portee.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-612-01-carabine-damage-45-portee]] — step 1, executor.
- [[request-families]] — the family path this task follows.
