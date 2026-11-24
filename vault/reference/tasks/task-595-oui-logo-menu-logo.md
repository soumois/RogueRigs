---
id: task-595-oui-logo-menu-logo
description: "Global task: Réglage (no planner): Oui, logo au menu (le logo T_Meta_Logo remplace le titre texte ROGUE RIGS du menu principal, ..."
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Réglage: Oui, logo au menu (le logo T_Meta_Logo remplace le titre texte ROGUE RIGS du menu principal, ...

- request: Owner 2026-11-24, verbatim: "Oui, logo au menu (le logo T_Meta_Logo remplace le titre texte ROGUE RIGS du menu principal, question 3 / acceptance A2 de task-594)". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-24, the request itself, réglage family)
- milestone: M2
- next_step: task-595-01-oui-logo-menu-logo
- started: 2026-11-24T23:13:39Z
- waiting_for: none
- result: open

## Subtasks
1. task-595-01-oui-logo-menu-logo (vault/reference/tasks/task-595-oui-logo-menu-logo/task-595-01-oui-logo-menu-logo.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-595-01-oui-logo-menu-logo]] — step 1, executor.
- [[request-families]] — the family path this task follows.
