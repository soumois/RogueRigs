---
id: task-597-05-capture
description: "Capture: -game capture of the arc turret in play."
parent: task-597-arc-turret
kind: task
status: in-progress
---
# Arc turret: placed turret dealing area damage, electric look: capture

- goal: -game capture of the arc turret in play.
- agent: capture
- depends_on: task-597-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a placed arc turret with its placeholder body; C2 arcs from the turret to robots in range during a pulse; C3 the ring at Radius; C4 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T08:24:22Z
- waiting_for: none
- result: open

## Relations
- [[task-597-arc-turret]] — parent global task.
