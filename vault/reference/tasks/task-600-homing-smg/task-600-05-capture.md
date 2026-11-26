---
id: task-600-05-capture
description: "Capture: -game capture of the homing SMG in play."
parent: task-600-homing-smg
kind: task
status: in-progress
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: capture

- goal: -game capture of the homing SMG in play.
- agent: capture
- depends_on: task-600-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 lock markers on up to 5 robots during the lock; C2 the staggered salvo with bullets curving to their targets; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T12:42:52Z
- waiting_for: none
- result: open

## Relations
- [[task-600-homing-smg]] — parent global task.
