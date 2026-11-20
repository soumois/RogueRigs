---
id: task-575-regarde-nombre-monstre-aussi
description: "Global task: Réglage (no planner): Regarde le nombre de monstre aussi, tu peux comparer avec la vidéo de ma run de ..."
parent: tasks-done-index
kind: task
status: cancelled
---
# Réglage: Regarde le nombre de monstre aussi, tu peux comparer avec la vidéo de ma run de ...

- request: Owner 2026-11-20, verbatim: "Regarde le nombre de monstre aussi, tu peux comparer avec la vidéo de ma run de deeprock, j'avais l'impression que même en dehors de la vague, c'était compliqué pour moi d'aller sur la zone ( lors de ma deuxiéme vie ) — ok pour les trois". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-20, the request itself, réglage family)
- milestone: M2
- next_step: none
- started: 2026-11-20T19:31:07Z
- waiting_for: none
- result: wrong family: the request names no value to set. 'ok pour les trois' refers to three proposals that are not in the node, and the owner words ask for an analysis (robot count compared with the Deep Rock video, pressure outside hordes on the way to the zone). Picking new spawn band distances, sector weights, MaxAlive, pack timings or director phase values is a pacing design choice (sys-spawner-director: open to tune pacing; values owner 2026-10-06 provisional). Relaunch through the planner (comportement), or as a réglage that quotes the three changes with their values. Nothing edited.

## Subtasks
1. task-575-01-regarde-nombre-monstre-aussi (vault/reference/tasks/task-575-regarde-nombre-monstre-aussi/task-575-01-regarde-nombre-monstre-aussi.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-575-01-regarde-nombre-monstre-aussi]] — step 1, executor.
- [[request-families]] — the family path this task follows.
