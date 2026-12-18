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
- [[task-623-flow-field-benchmark]] — Reproducible same-conditions benchmark of the flow field at 827fc8e08 (A), e0f9d26df (B) and HEAD Async 1 (C), with HEAD Async 0 and no-budget controls; uncommitted perf node. Status wait-answers.
