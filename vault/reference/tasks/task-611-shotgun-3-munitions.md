---
id: task-611-shotgun-3-munitions
description: "Global task: Réglage (no planner): Shotgun 3 munitions"
parent: tasks-done-index
kind: task
status: done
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
- next_step: none
- started: 2026-11-27T17:33:25Z
- waiting_for: none
- executor_tokens: input 60, cache write 67358, cache read 1453729, output 6604
- executor_usage: runs 1, turns 28, context start 17k peak 67k, resumes 0, 5 min, units 0.26 M, USD 0.76
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. WeaponStats.csv row Shotgun MagazineSize 2 -> 3 (commit 477d9281), sys-weapons data line updated. Checks: RogueRigs.Shotgun 7/7 and RogueRigs.Weapons.ClickWeapons 5/5 pass with the existing build (MagazineSize = CSV 3, reload after 3 shots); one -game launch with the shotgun added shows it in slot 2 firing (HUD ammo is a bar, count not readable on the frame): Saved/Captures/task611-shotgun-mag/task611_00.png. No new asset or system, no C++ change.

## Subtasks
1. task-611-01-shotgun-3-munitions (vault/reference/tasks/task-611-shotgun-3-munitions/task-611-01-shotgun-3-munitions.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-611-01-shotgun-3-munitions]] — step 1, executor.
- [[request-families]] — the family path this task follows.
