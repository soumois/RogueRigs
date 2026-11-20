---
id: task-563-02-doc
description: "Doc: update the sys/bp nodes that state the elite health"
parent: task-563-elite-health-half
kind: task
status: in-progress
---
# Elites: health -50 %: doc

- goal: update the sys/bp nodes that state the elite health
- agent: doc
- depends_on: task-563-01-cpp-health
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: Every sys-* or bp-* node that states the elite health gives the new value; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T11:29:21Z
- waiting_for: none
- result: open

## Relations
- [[task-563-elite-health-half]] — parent global task.
