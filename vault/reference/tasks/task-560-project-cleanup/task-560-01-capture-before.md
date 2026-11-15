---
id: task-560-01-capture-before
description: "Capture: reference -game capture of L_ArenaM1 before any change"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: capture

- goal: reference -game capture of L_ArenaM1 before any change
- agent: capture
- depends_on: none
- inputs: tool-capture (vault/reference/tech/pipelines/tool-capture.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: One -game run of L_ArenaM1 on the current master, captures saved with their paths in the subtask result: R1 miner with its weapons firing; R2 several robot types on screen; R3 terrain, rocks and barrels; R4 an objective item; R5 the full HUD.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T05:25:08Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
