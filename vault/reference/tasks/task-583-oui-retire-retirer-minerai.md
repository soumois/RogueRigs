---
id: task-583-oui-retire-retirer-minerai
description: "Global task: Réglage (no planner): Oui, retire-le — retirer le minerai rare (RareOre) du tirage des objectifs secondaires en attendant les ..."
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Réglage: Oui, retire-le — retirer le minerai rare (RareOre) du tirage des objectifs secondaires en attendant les ...

- request: Owner 2026-11-22, verbatim: "Oui, retire-le — retirer le minerai rare (RareOre) du tirage des objectifs secondaires en attendant les meshes Meshy du filon et de l'éclat (task-579 en attente) ; garder le code, le remettre dans le tirage quand les meshes seront intégrés". Family réglage, picked or forced at the entry; node written by task-reglage.js before the executor run, no planner.
- goal: The setting the owner names is changed on the existing system, nothing else.
- acceptance: A1 the change named in the request is in place, checked at light size (verification-levels); A2 no new asset, no new system, no gdd value decided by the executor; A3 lint clean, committed.
- gdd_check: Not done: réglage family, no planner (request-families). The executor stops before editing on a new asset or system, an open value or a design question, and reports for a relaunch through the planner (agent-executor wrong_family).
- verification_level: light
- family: reglage
- confirmed_by_owner: yes (2026-11-22, the request itself, réglage family)
- milestone: M2
- next_step: task-583-01-oui-retire-retirer-minerai
- started: 2026-11-22T03:36:35Z
- waiting_for: none
- result: open

## Subtasks
1. task-583-01-oui-retire-retirer-minerai (vault/reference/tasks/task-583-oui-retire-retirer-minerai/task-583-01-oui-retire-retirer-minerai.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-583-01-oui-retire-retirer-minerai]] — step 1, executor.
- [[request-families]] — the family path this task follows.
- [[task-579-rare-ore-dig-objective]] — its mesh wire subtask restores the draw.
- [[sys-objectives-secondary]] — the draw doc updated.
