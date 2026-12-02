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
- [[task-619-orbit-drone-mesh-reference]] — one escort drone alone, without the ring, from the orbit drones icon, as the image the owner turns into a Meshy mesh; the HUD icon is unchanged. Status wait-answers.
- [[task-620-rare-ore-vein-faces-tips]] — Visual retouch of the rare ore vein mesh: crystals rooted in the rock on all four faces instead of floating, crystal tips far less bright; gameplay unchanged. Status wait-answers.
- [[task-621-orbit-drone-meshy-mesh]] — The three escort drones show the owner Meshy robot with its texture instead of the flat white discs, facing along the orbit; gameplay unchanged; closes task-619. Status wait-answers.
