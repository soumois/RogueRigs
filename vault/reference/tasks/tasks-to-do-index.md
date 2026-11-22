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
- [[task-584-fresh-executor-after-owner-wait]] — after an owner wait, a new executor resumes the same global from the vault when the task is complex or its context heavy. Status wait-answers.
- [[task-585-split-visual-from-behaviour]] — a request mixing a look to find with new or changed behaviour is planned as two globals, visuel and comportement. Status wait-answers.
- [[task-586-image-sheets-by-path]] — images travel as clickable file paths; the relay shows them, style-guide reads them, the executor no longer reads them only to hand over. Status wait-answers.
