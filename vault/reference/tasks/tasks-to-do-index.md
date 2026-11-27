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
- [[task-611-shotgun-3-munitions]] — Réglage (no planner): Shotgun 3 munitions. Status in-progress.
- [[task-612-carabine-damage-45-portee]] — Réglage (no planner): Carabine damage 45 et portée 2000. Status todo.
- [[task-613-grenade-auto-weapon]] — The grenade stops being a click weapon and throws on its own toward the aim like the grenade launcher, Damage 50, magazine 1, reload 2.5 s; the click-weapon set, card filter and HUD follow. Status wait-answers.
- [[task-614-lob-ground-aim-zone]] — New ground aim zone for the grenade and the grenade launcher: a teal strip on the floor along the aim line stopped like a throw, and a landing circle per weapon sized to its Radius at its real landing point. Status wait-answers.
- [[task-615-homing-smg-no-overkill]] — The homing SMG stops firing at a locked robot when its bullets already in flight will kill it, and gives the bullet to the next locked robot; the salvo ends early when every target is doomed. Status wait-answers.
