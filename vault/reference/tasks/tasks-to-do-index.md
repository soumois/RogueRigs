---
id: tasks-to-do-index
description: "Open global tasks (in progress, wait-answers, todo, review, blocked), one line each with status. Read on every Orchestrator start."
parent: tasks-index
kind: note
---
# Tasks to do

A global task moves to [[tasks-done-index]] when it is done or cancelled (`vault/scripts/task-status.js` does it). A global waiting for the owner stays here as `Status wait-answers.`; its node's `waiting_for` says what it waits for.

## Relations
- [[tasks-index]] — parent index.
- [[task-561-aim-laser-red-sight]] — Aim laser recoloured red, thinner, fairly transparent, static, with a bright red dot where it touches, so it no longer reads as the green player shots. Status wait-answers.
- [[task-562-player-laser-shot-trail]] — Burst rifle and turret laser bullets leave a short green tapering trail so the projectiles are noticed; shotgun pellets unchanged. Status wait-answers.
