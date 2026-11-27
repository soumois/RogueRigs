---
id: task-612-carabine-damage-45-portee
description: "Global task: Réglage (no planner): Carabine damage 45 et portée 2000"
parent: tasks-done-index
kind: task
status: done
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
- next_step: none
- started: 2026-11-27T17:39:19Z
- waiting_for: none
- executor_tokens: input 22, cache write 35435, cache read 382968, output 3154
- executor_usage: runs 1, turns 11, context start 17k peak 48k, resumes 0, 1 min, units 0.10 M, USD 0.32
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. WeaponStats.csv row Carbine: Damage 60 -> 45, Range 1200 -> 2000, other columns unchanged. No vault doc repeats these numbers (gdd carbine cites the row only, per _authoring), so no doc edit. Checks: RogueRigs.Weapons.Carbine 3 passed (Fire reads Damage and Range from the CSV into the weapon). No in-game launch: values not visible on screen.

## Subtasks
1. task-612-01-carabine-damage-45-portee (vault/reference/tasks/task-612-carabine-damage-45-portee/task-612-01-carabine-damage-45-portee.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-612-01-carabine-damage-45-portee]] — step 1, executor.
- [[request-families]] — the family path this task follows.
