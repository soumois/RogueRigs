---
id: task-614-03-capture
description: "Capture: One -game capture of the ground aim zone"
parent: task-614-lob-ground-aim-zone
kind: task
status: in-progress
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: capture

- goal: One -game capture of the ground aim zone
- agent: capture
- depends_on: task-614-02-zone-look
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the strip on the floor along the aim; C2 the dimmer part beyond range; C3 a circle of each size with both weapons owned; C4 the strip stopped at a wall, not over it; C5 a grenade landing inside its circle; C6 the red laser unchanged. Sheet sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:58:03Z
- waiting_for: none
- result: open

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
