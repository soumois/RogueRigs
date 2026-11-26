---
id: task-604-05-capture
description: "Capture: -game capture of the orbit drones in play."
parent: task-604-orbit-drones
kind: task
status: in-progress
---
# Orbit drones: 3 drones circling the miner and damaging robots: capture

- goal: -game capture of the orbit drones in play.
- agent: capture
- depends_on: task-604-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 3 drones evenly spaced around the miner; C2 a robot hit by a drone (damage number); C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T14:11:17Z
- waiting_for: none
- result: open

## Relations
- [[task-604-orbit-drones]] — parent global task.
