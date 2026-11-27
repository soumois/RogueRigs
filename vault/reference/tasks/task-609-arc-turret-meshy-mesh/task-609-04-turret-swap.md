---
id: task-609-04-turret-swap
description: "Agent-bp: BP_ArcTurret shows the new mesh with body and orb materials at the Q1 size, flash and orb origin wired, via the rerunnable setup."
parent: task-609-arc-turret-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-609
- usage: included in the executor run of task-609
- runs: 1
- milestone: M2
- started: 2026-11-27T16:54:31Z
- waiting_for: none
- result: BP_ArcTurret (commit f85394bd) through Tools/unreal/setup_arc_turret.py, headless and rerunnable: ArcBodyMesh = SM_ArcTurret at (0,0,0), scale 1 (Q1: 90 uu tall, 93 x 83 uu footprint against the 56 x 103 uu placeholder; orb centre 77.8), no override materials (slot 0 M_ArcTurretBody, slot 1 M_ArcTurretOrb), NoCollision, no overlap, no shadow; placeholder ArcOrbMesh removed (MI_GB_ArcTurretBody/Orb unused); orb flash defaults OrbMaterialSlot M_ArcTurretOrb, Flash, peak 1, 0.15 s; Muzzle (arc origin) left at z 78 = orb centre (Q4); T_Icon_arc_turret untouched. In-game check (Saved/Captures/ArcTurret609 to 609d): body on the floor, arcs from the orb; the first orb (Glow 6, then 2.5, then 1.2) read pure white, so the orb material was retuned to Glow 1, OrbCore (0.12,0.38,1), OrbColor (0.03,0.14,1): steady light blue, whiter on the pulse; the dark collar keeps the body around it unlit. This is also the task-609-02 glow-on-orb-only preview.

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
