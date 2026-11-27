---
id: task-598-05-capture
description: "Capture: -game capture of the grenade in play."
parent: task-598-grenade
kind: task
status: in-progress
---
# Grenade: click-thrown grenade exploding in a radius: capture

- goal: -game capture of the grenade in play.
- agent: capture
- depends_on: task-598-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a grenade in flight on its arc; C2 the explosion at the aimed spot sized to Radius; C3 robots inside hit (damage numbers), blocks intact; C4 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T13:58:55Z
- waiting_for: none
- result: open

## Relations
- [[task-598-grenade]] — parent global task.
