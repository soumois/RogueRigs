---
id: task-603-05-capture
description: "Capture: -game capture of the grenade launcher in play."
parent: task-603-grenade-launcher
kind: task
status: in-progress
---
# Grenade launcher: automatic, a bit weaker than the grenade: capture

- goal: -game capture of the grenade launcher in play.
- agent: capture
- depends_on: task-603-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a launched grenade in flight; C2 its explosion, smaller than the grenade one; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:47:24Z
- waiting_for: none
- result: open

## Relations
- [[task-603-grenade-launcher]] — parent global task.
