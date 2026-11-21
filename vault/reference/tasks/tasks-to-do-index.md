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
- [[task-578-special-barrel-new-mesh]] — Special barrels secondary objective keeps its rules but gets a new silhouette that does not read as the normal barrel: proposals, owner Meshy mesh, integration. Status in-progress.
- [[task-579-rare-ore-dig-objective]] — Fourth secondary objective, something dug and picked up: rare ore veins the drone digs, shards the miner picks up, counted on the HUD; proposals and owner Meshy meshes. Status wait-answers.
