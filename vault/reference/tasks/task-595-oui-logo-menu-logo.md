---
id: task-595-oui-logo-menu-logo
description: "Global task: Réglage (no planner): Oui, logo au menu (le logo T_Meta_Logo remplace le titre texte ROGUE RIGS du menu principal, ..."
parent: tasks-done-index
kind: task
status: done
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
- next_step: none
- started: 2026-11-24T23:13:39Z
- waiting_for: none
- executor_tokens: input 58, cache write 66119, cache read 1349503, output 9984
- executor_usage: runs 1, turns 29, context start 17k peak 66k, resumes 0, 4 min, units 0.27 M, USD 0.80
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. WBP_MainMenu: TitleText removed, LogoImage (T_Meta_Logo at 640 x 181, left, bottom padding 40) first in MenuColumn (c2412e02); docs wbp-main-menu, main-menu, meta-progression-ui-assets updated. A1 seen -game slot 2 at 1920 x 1080, before/after sheet Saved/Captures/T595_Menu/before_after.png, nothing clipped; A2 no new asset or system, existing texture; A3 lint clean. Not captured: other resolutions (light level).

## Subtasks
1. task-595-01-oui-logo-menu-logo (vault/reference/tasks/task-595-oui-logo-menu-logo/task-595-01-oui-logo-menu-logo.md) — executor: Apply the setting change of the request and check it at light size.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-595-01-oui-logo-menu-logo]] — step 1, executor.
- [[request-families]] — the family path this task follows.
