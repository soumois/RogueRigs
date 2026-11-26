---
id: task-601-05-capture
description: "Capture: -game capture of the flamethrower in play."
parent: task-601-flamethrower
kind: task
status: in-progress
---
# Flamethrower: short continuous cone toward the aim: capture

- goal: -game capture of the flamethrower in play.
- agent: capture
- depends_on: task-601-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the flame cone from the Muzzle toward the aim; C2 robots inside hit (damage numbers); C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:07:18Z
- waiting_for: none
- result: open

## Relations
- [[task-601-flamethrower]] — parent global task.
