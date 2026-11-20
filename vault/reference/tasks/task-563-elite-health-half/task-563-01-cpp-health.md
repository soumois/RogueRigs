---
id: task-563-01-cpp-health
description: "Cpp: halve the health of both elites"
parent: task-563-elite-health-half
kind: task
status: in-progress
---
# Elites: health -50 %: cpp

- goal: halve the health of both elites
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-555-elite-heavy (vault/reference/tasks/task-555-elite-heavy.md), task-556-elite-shooter (vault/reference/tasks/task-556-elite-shooter.md)
- expected_output: see done_when
- done_when: Both elites spawn with half their previous health (value shown in the change summary, before and after); build green; existing elite tests updated only if they check the old value.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T11:26:21Z
- waiting_for: none
- result: open

## Relations
- [[task-563-elite-health-half]] — parent global task.
