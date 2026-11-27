---
id: task-615-02-capture
description: "Capture: One -game run checking the salvo spreads without overkill"
parent: task-615-homing-smg-no-overkill
kind: task
status: in-progress
---
# Homing SMG: no overkill, no bullet on a robot its bullets already kill: capture

- goal: One -game run checking the salvo spreads without overkill
- agent: capture
- depends_on: task-615-01-no-overkill
- inputs: homing-smg (vault/reference/gdd/weapons/homing-smg.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 on a salvo against weak robots, no bullet leaves for a robot already doomed (log of bullet targets with committed damage and health); C2 a salvo ends early when every target is doomed; C3 the lock rings and homing look unchanged on a frame. Result sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T18:04:56Z
- waiting_for: none
- result: open

## Relations
- [[task-615-homing-smg-no-overkill]] — parent global task.
