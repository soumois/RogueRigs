---
id: bp-arc-turret
description: "BP_ArcTurretLauncher and BP_ArcTurret with NS_ArcBolt, NS_ArcRing and M_ArcRing: the arc turret owner Meshy body, glowing orb flash and electric pulse look."
parent: blueprints-player-index
kind: doc
---
# BP_ArcTurretLauncher, BP_ArcTurret

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_ArcTurretLauncher, BP_ArcTurret; /Game/RogueRigs/FX/NS_ArcBolt, NS_ArcRing, M_ArcRing; /Game/RogueRigs/Art/ArcTurret/SM_ArcTurret, M_ArcTurretBody, M_ArcTurretOrb, T_ArcTurret_BaseColor (task-609, [[owner-meshy-meshes]]). The task-597 greybox MI_GB_ArcTurretBody and MI_GB_ArcTurretOrb are no longer used.
- parent_class: ARRArcTurretLauncher, ARRArcTurret ([[sys-turret]]).
- purpose: looks of the [[arc-turret]]; placement, pulses and damage are C++.
- components: BP_ArcTurretLauncher none (never shown). BP_ArcTurret (task-609-04): ArcBodyMesh = SM_ArcTurret (owner Meshy "Rustbolt Beacon", 90 uu tall, 93 x 83 uu, pivot on the orb axis at the base) under Root at (0, 0, 0), scale 1, no override materials: slot 0 M_ArcTurretBody (Meshy texture, its baked blue glow cleaned), slot 1 M_ArcTurretOrb (the orb, own material); NoCollision, no overlap events, no cast shadow. The placeholder ArcOrbMesh sphere is removed. Inherited Muzzle at z 78 (the arc origin, at the orb centre 77.8, Q4); HeadPivot and BlobShadow inherited, unmoved.
- exposed_defaults: BP_ArcTurretLauncher TurretClass = BP_ArcTurret_C. BP_ArcTurret ArcSystem = NS_ArcBolt, ArcEndParameter `User.BeamEnd`, RingSystem = NS_ArcRing, RingRadiusParameter `User.WaveRadius`, RingHeight 3 (C++ default); orb flash OrbMaterialSlot `M_ArcTurretOrb`, OrbFlashParameter `Flash`, OrbFlashPeak 1, OrbFlashDuration 0.15 s (set by the script, equal to the C++ defaults).
- events: none in the graph; C++ `SpawnPulseLook` spawns the systems and drives the orb flash ([[sys-turret]]); `OnArcPulse` is not implemented.
- logic_in_bp: none.
- setup: `Tools/unreal/import_arc_turret_mesh.py` (mesh, texture, both materials; `REBUILD_ORB` redoes the orb graph) then `Tools/unreal/setup_arc_turret.py` (the Blueprint), both headless with `ue.js py`, editor closed, rerunnable.
- assets:
  - M_ArcTurretOrb: unlit, emissive = lerp(OrbCore (0.12, 0.38, 1) at the centre, OrbColor (0.03, 0.14, 1) at the Fresnel rim, exponent 1.5) x Glow 1 x (1 + Flash x FlashBoost 3); light blue between pulses, whiter at the flash, halo from bloom. Glow 6, 2.5 and 1.2 read pure white in game (task-609-04).
  - M_ArcTurretBody: base colour = T_ArcTurret_BaseColor (parameter BaseColorTex), Roughness 0.7, Metallic 0.
  - NS_ArcBolt (from the DirectionalBurst system template, emitters replaced by the engine DynamicBeam emitter `Bolt`): Loop Once 0.26 s, burst of 14 beam points, life 0.25 s, Beam Start (0, 0, 0) relative to the system (the Muzzle), Beam End = `User.BeamEnd` absolute (Vector3f, set by C++ to the robot centre), width 10, colour (1.2, 2.6, 8) HDR blue-white, JitterPosition 8 uu each frame, ribbon tessellation off (jagged), no shadow, DefaultRibbonMaterial.
  - NS_ArcRing: copy of NS_LevelUpWave ([[bp-level-up-burst]]: ring growing to `2 x User.WaveRadius` in 0.45 s plus 24 shards) with both renderers on M_ArcRing, a copy of M_LevelUpWave whose Custom code colours are blue (0.2, 0.5, 1) and hot (0.7, 0.9, 1), x 1.6.
- owner_agent: agent-bp
- verified: compiled and saved; values read back. -game frames (task-609-05, `Saved/Captures/ArcTurret609d`, slomo 0.2): Meshy body on the floor, the orb glowing light blue on its own with the body around it unlit, whiter on pulse frames (subtle), jagged blue-white arcs from the orb to each robot in reach, blue-white ring at Radius each pulse. Before look: task-597 `Saved/Captures/ArcTurret05`. The rings of two pulses overlap (0.45 s ring, 0.5 s period).

## Relations
- [[blueprints-player-index]] — parent index.
- [[sys-turret]] — the C++ arc turret classes.
- [[arc-turret]] — the weapon design.
- [[bp-turret]] — the bullet turret it mirrors.
- [[bp-level-up-burst]] — the wave its ring was copied from.
- [[bp-miner]] — lists the launcher in its catalogue.
- [[owner-meshy-meshes]] — the kept source files of the turret mesh.
