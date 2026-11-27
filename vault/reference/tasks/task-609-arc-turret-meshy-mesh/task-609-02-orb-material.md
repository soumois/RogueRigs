---
id: task-609-02-orb-material
description: "Agent-bp: emissive blue-white orb material with its halo, steady glow and a flash parameter for the pulse (Q3)"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-609
- usage: included in the executor run of task-609
- runs: 1
- milestone: M2
- started: 2026-11-27T16:51:12Z
- waiting_for: none
- result: M_ArcTurretOrb (commit in task-609-02) created by Tools/unreal/import_arc_turret_mesh.py (headless, rerunnable, REBUILD_ORB to redo its graph): unlit, emissive = lerp(OrbCore (0.75,0.9,1) at the centre, OrbColor (0.15,0.45,1) at the rim by Fresnel exp 1.5) x Glow 6 x (1 + Flash x FlashBoost 3); Flash 0 between pulses is the one flash parameter (C++ drives it, task-609-03); the soft halo comes from bloom on the HDR emissive. Separate from M_ArcTurretBody, set on the SM_ArcTurret orb slot only (slot 1). The glow-on-orb-only preview is judged in the game frames of task-609-04/05 (no editor viewport capture).

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
