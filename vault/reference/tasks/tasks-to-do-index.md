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
- [[task-579-rare-ore-dig-objective]] — Fourth secondary objective, something dug and picked up: rare ore veins the drone digs, shards the miner picks up, counted on the HUD; proposals and owner Meshy meshes. Status wait-answers.
- [[task-606-grenade-meshy-mesh]] — The owner Meshy grenade mesh replaces the teal sphere on the thrown grenade, which tumbles chaotically in flight; hit and explosion unchanged. Status todo.
- [[task-609-arc-turret-meshy-mesh]] — The owner Meshy arc turret mesh replaces the grey cylinder and sphere of the placed arc turret; the glowing blue orb gets its own emissive material that flashes on each pulse; gameplay unchanged. Status todo.
- [[task-610-flame-turret-meshy-mesh]] — The owner Meshy flame turret mesh replaces the grey cube and orange nozzle; split into a fixed tripod base and a top that turns toward the target, flame from the nozzle tip; gameplay unchanged. Status wait-answers.
