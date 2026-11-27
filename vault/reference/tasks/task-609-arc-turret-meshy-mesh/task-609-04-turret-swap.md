---
id: task-609-04-turret-swap
description: "Agent-bp: BP_ArcTurret shows the new mesh with body and orb materials at the Q1 size, flash and orb origin wired, via the rerunnable setup."
parent: task-609-arc-turret-meshy-mesh
kind: task
status: in-progress
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-bp

- goal: BP_ArcTurret shows the new mesh with body and orb materials at the Q1 size, flash and orb origin wired, through the rerunnable arc turret setup
- agent: agent-bp
- depends_on: task-609-03-pulse-flash-cpp
- inputs: bp-arc-turret (vault/reference/tech/blueprints/player/bp-arc-turret.md), arc-turret (vault/reference/gdd/weapons/arc-turret.md), turret (vault/reference/gdd/weapons/turret.md)
- expected_output: see done_when
- done_when: BP_ArcTurret shows the Meshy mesh at about the placeholder visual size, base on the floor, no collision as before, body material and separate orb material; the flash parameter and the arc origin at the orb centre are set; the change is made by the existing arc turret setup script (or its equivalent) rerun headless; the HUD icon T_Icon_arc_turret is untouched.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:54:31Z
- waiting_for: none
- result: open

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
