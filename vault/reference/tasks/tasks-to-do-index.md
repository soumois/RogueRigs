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
- [[task-587-aim-assist-distance]] — burst rifle aim assist helps a little more far than near: angle set by target distance instead of a flat 8 degrees. Status wait-answers.
- [[task-588-aim-laser-raw-aim]] — the aim laser follows the cursor or stick only; aim assist and robot-under-cursor targeting change the bullet angle, never the laser. Status wait-answers.
- [[task-589-aim-assist-objects]] — barrels and the shootable secondary objectives join the aim assist candidates, same angles, no priority. Status wait-answers.
- [[task-590-black-box-double-size]] — black box secondary objective shown and colliding at twice its size, placement reserving the larger footprint. Status wait-answers.
- [[task-591-miner-stuck-backing-dig]] — a miner walking backward into rock while aiming away gets the drone to dig it and is never stuck. Status wait-answers.
- [[task-592-art-no-self-review]] — the executor no longer self-reviews generated art against the A rules; style-guide is the only style judge; own game captures still read for functional checks. Status wait-answers.
