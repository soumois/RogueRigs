---
id: task-597-02-placeholder-blueprint
description: "Bp: Weapon and turret Blueprints with the simple-shape placeholder body and the electric pulse look."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: bp

- goal: Weapon and turret Blueprints with the simple-shape placeholder body and the electric pulse look.
- agent: bp
- depends_on: task-597-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE a placed arc turret shows its placeholder body and the arcs and ring on each pulse.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-597
- usage: included in the executor run of task-597
- runs: 1
- milestone: M2
- started: 2026-11-26T08:01:40Z
- waiting_for: none
- result: cb124d7c: BP_ArcTurret (ARRArcTurret; ArcBodyMesh engine Cylinder 56x70 uu MI_GB_ArcTurretBody grey, ArcOrbMesh engine Sphere 50 uu at z 78 MI_GB_ArcTurretOrb blue, NoCollision, no shadow; Muzzle z 78; ArcSystem NS_ArcBolt, RingSystem NS_ArcRing), BP_ArcTurretLauncher (TurretClass BP_ArcTurret_C), BP_Miner WeaponCatalogue + BP_ArcTurretLauncher. NS_ArcBolt: DynamicBeam emitter, 14 points, jitter 8, width 10, blue-white, 0.25 s, end = User.BeamEnd. NS_ArcRing/M_ArcRing: copy of the level-up wave recoloured blue-white, User.WaveRadius = Radius. C++ spawns them per pulse (SpawnPulseLook). Compiled and saved; -game frames Saved/Captures/ArcTurret02c: body, orb, ring and arcs to two robots seen, 8 damage per robot per pulse, robots killed. Integration 35/35, Turret 9/9, WeaponCards 5/5.

## Relations
- [[task-597-arc-turret]] — parent global task.
