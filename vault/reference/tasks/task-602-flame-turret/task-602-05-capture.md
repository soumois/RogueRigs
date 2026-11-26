---
id: task-602-05-capture
description: "Capture: -game capture of the flame turret in play."
parent: task-602-flame-turret
kind: task
status: in-progress
---
# Flame turret: placed turret with a flamethrower: capture

- goal: -game capture of the flame turret in play.
- agent: capture
- depends_on: task-602-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a placed flame turret with its placeholder body; C2 its flame cone on a robot; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:26:21Z
- waiting_for: none
- result: open

## Relations
- [[task-602-flame-turret]] — parent global task.
