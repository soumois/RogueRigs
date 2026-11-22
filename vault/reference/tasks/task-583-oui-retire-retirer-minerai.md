---
id: task-583-oui-retire-retirer-minerai
description: "Global task: Réglage (no planner): Oui, retire-le — retirer le minerai rare (RareOre) du tirage des objectifs secondaires en attendant les ..."
parent: tasks-done-index
kind: task
status: done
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
- next_step: none
- started: 2026-11-22T03:36:35Z
- waiting_for: none
- executor_tokens: input 58, cache write 81646, cache read 1543603, output 13695
- executor_usage: runs 1, turns 29, context start 17k peak 82k, resumes 0, 6 min, units 0.32 M, USD 0.99
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. 0b739d9c: GetBuiltTypes back to ArmoredCrates, BlackBoxes, SpecialBarrels (RareOre out of the draw, owner 2026-11-22); rare ore code, CSV row, debug commands and forced type 4 (-RRSecondaryObjective=4 / rr.SecondaryObjective.Force 4, unchanged check Value <= RareOre) kept. Tests adjusted: ArmoredCrate 3 built types; RareOre not a built type, 0 draws over 64 level-seed pairs, and a new unforced-draw check of no rare vein on the 4 layouts; SecondaryObjective.Sample checks draws among the 3 drawn types and still samples rare ore forced. Build OK; tests RareOre 2/2, SecondaryObjective 1/1, ArmoredCrate 3/3, BlackBox 3/3. No game launch: no visible change beyond the per-level draw, which returns to the task-569 one (levels 1 and 3 black boxes, 2 special barrels, 4 armored crates). Docs: sys-objectives-secondary; task-579-04 done_when now restores the draw and its checks. For the planner: objective-variants 'Secondary objective' still lists rare ore veins in the draw.

## Subtasks
1. task-583-01-oui-retire-retirer-minerai (vault/reference/tasks/task-583-oui-retire-retirer-minerai/task-583-01-oui-retire-retirer-minerai.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-583-01-oui-retire-retirer-minerai]] — step 1, executor.
- [[request-families]] — the family path this task follows.
- [[task-579-rare-ore-dig-objective]] — its mesh wire subtask restores the draw.
- [[sys-objectives-secondary]] — the draw doc updated.
