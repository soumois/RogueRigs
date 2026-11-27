---
id: task-609-02-orb-material
description: "Agent-bp: emissive blue-white orb material with its halo, steady glow and a flash parameter for the pulse (Q3)"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: in-progress
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-bp

- goal: emissive blue-white orb material with its halo, steady glow and a flash parameter for the pulse (Q3)
- agent: agent-bp
- depends_on: task-609-01-import-mesh
- inputs: arc-turret (vault/reference/gdd/weapons/arc-turret.md), bp-arc-turret (vault/reference/tech/blueprints/player/bp-arc-turret.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: one orb material, separate from the body material, gives a blue-white self-lit glow with a soft halo, and exposes one parameter that raises its brightness for the pulse flash; applied to the orb slot or orb component from subtask 1 in a preview, the glow reads on the orb only, not on the body.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:51:12Z
- waiting_for: none
- result: open

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
