---
id: task-609-05-capture
description: "Agent-capture: one -game capture of the placed arc turret pulsing on robots in the standard level, with the before look"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: in-progress
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-capture

- goal: one -game capture of the placed arc turret pulsing on robots in the standard level, with the before look
- agent: agent-capture
- depends_on: task-609-04-turret-swap
- inputs: arc-turret (vault/reference/gdd/weapons/arc-turret.md), bp-arc-turret (vault/reference/tech/blueprints/player/bp-arc-turret.md)
- expected_output: see done_when
- done_when: frames from one -game run in the standard level, sent to the owner next to the before look (placeholder capture of task-597), show: C1 the turret with the Meshy body standing on the floor at about the placeholder size; C2 the orb glowing blue-white as a separate glow, the body around it not glowing; C3 the orb brighter on a pulse frame than between pulses; C4 blue-white arcs starting from the orb to robots; C5 the ring at the radius on a pulse.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:00:02Z
- waiting_for: none
- result: open

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
