---
id: task-599-05-capture
description: "Capture: -game capture of the carbine in play."
parent: task-599-carbine
kind: task
status: in-progress
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: capture

- goal: -game capture of the carbine in play.
- agent: capture
- depends_on: task-599-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a carbine bullet leaving the Muzzle with its tracer; C2 several robots in a line hit by one bullet; C3 the icon and its 5-round block row in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T09:09:41Z
- waiting_for: none
- result: open

## Relations
- [[task-599-carbine]] — parent global task.
