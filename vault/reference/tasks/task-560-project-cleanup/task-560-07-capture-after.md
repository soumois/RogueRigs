---
id: task-560-07-capture-after
description: "Capture: after -game capture of L_ArenaM1 compared with capture-before on one sheet"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: capture

- goal: after -game capture of L_ArenaM1 compared with capture-before on one sheet
- agent: capture
- depends_on: task-560-06-resources-cleanup
- inputs: tool-capture (vault/reference/tech/pipelines/tool-capture.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: One sheet before/after; each point seen as unchanged: C1 miner and weapons firing; C2 robot types and their materials; C3 terrain, rocks and barrels; C4 objective item; C5 HUD; C6 no missing-texture or default-material look anywhere. Any difference is reported and fixed or explained.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T06:38:02Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
