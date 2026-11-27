---
id: task-613-02-capture
description: "Capture: One -game capture of the auto grenade and its HUD slot"
parent: task-613-grenade-auto-weapon
kind: task
status: in-progress
---
# Grenade becomes an auto weapon: 50 damage, 1 grenade, reload 2.5 s: capture

- goal: One -game capture of the auto grenade and its HUD slot
- agent: capture
- depends_on: task-613-01-auto-throw
- inputs: grenade (vault/reference/gdd/weapons/grenade.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the grenade is thrown with no click toward the aim and explodes on robots; C2 about 2.5 s between two throws (log or frames); C3 its HUD slot shows it as an auto weapon with no charge counter; C4 the left and right click slots do not show the grenade. Sheet compared with the look before and sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:45:28Z
- waiting_for: none
- result: open

## Relations
- [[task-613-grenade-auto-weapon]] — parent global task.
