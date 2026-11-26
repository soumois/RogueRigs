---
id: bp-arc-turret
description: "BP_ArcTurretLauncher and BP_ArcTurret with NS_ArcBolt, NS_ArcRing and M_ArcRing: the arc turret placeholder body and electric pulse look."
parent: blueprints-player-index
kind: doc
---
# BP_ArcTurretLauncher, BP_ArcTurret

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_ArcTurretLauncher, BP_ArcTurret; /Game/RogueRigs/FX/NS_ArcBolt, NS_ArcRing, M_ArcRing; /Game/RogueRigs/Materials/GreyBox/MI_GB_ArcTurretBody, MI_GB_ArcTurretOrb (task-597-02, commit cb124d7c).
- parent_class: ARRArcTurretLauncher, ARRArcTurret ([[sys-turret]]).
- purpose: looks of the [[arc-turret]]; placement, pulses and damage are C++.
- components: BP_ArcTurretLauncher none (never shown). BP_ArcTurret: ArcBodyMesh (engine Cylinder, under Root, z 35, scale (0.56, 0.56, 0.7) = 56 x 70 uu, MI_GB_ArcTurretBody grey (0.35, 0.36, 0.38)); ArcOrbMesh (engine Sphere, under Root, z 78, scale 0.5 = 50 uu, MI_GB_ArcTurretOrb blue (0.12, 0.42, 1)); both NoCollision, no overlap events, no cast shadow. Inherited Muzzle at z 78 (the arc origin, orb centre); HeadPivot and BlobShadow inherited, unmoved.
- exposed_defaults: BP_ArcTurretLauncher TurretClass = BP_ArcTurret_C. BP_ArcTurret ArcSystem = NS_ArcBolt, ArcEndParameter `User.BeamEnd`, RingSystem = NS_ArcRing, RingRadiusParameter `User.WaveRadius`, RingHeight 3 (C++ default).
- events: none in the graph; C++ `SpawnPulseLook` spawns the systems; `OnArcPulse` is not implemented.
- logic_in_bp: none.
- assets:
  - NS_ArcBolt (from the DirectionalBurst system template, emitters replaced by the engine DynamicBeam emitter `Bolt`): Loop Once 0.26 s, burst of 14 beam points, life 0.25 s, Beam Start (0, 0, 0) relative to the system (the Muzzle), Beam End = `User.BeamEnd` absolute (Vector3f, set by C++ to the robot centre), width 10, colour (1.2, 2.6, 8) HDR blue-white, JitterPosition 8 uu each frame, ribbon tessellation off (jagged), no shadow, DefaultRibbonMaterial.
  - NS_ArcRing: copy of NS_LevelUpWave ([[bp-level-up-burst]]: ring growing to `2 x User.WaveRadius` in 0.45 s plus 24 shards) with both renderers on M_ArcRing, a copy of M_LevelUpWave whose Custom code colours are blue (0.2, 0.5, 1) and hot (0.7, 0.9, 1), x 1.6.
- owner_agent: agent-bp
- verified: compiled and saved; values read back. -game frames (task-597-02 and 05, `Saved/Captures/ArcTurret05`): grey body and blue orb, jagged blue-white arcs from the orb to each robot in reach, blue-white ring at Radius each pulse; Niagara dump: beam from the Muzzle to the robot. The rings of two pulses overlap (0.45 s ring, 0.5 s period).

## Relations
- [[blueprints-player-index]] — parent index.
- [[sys-turret]] — the C++ arc turret classes.
- [[arc-turret]] — the weapon design.
- [[bp-turret]] — the bullet turret it mirrors.
- [[bp-level-up-burst]] — the wave its ring was copied from.
- [[bp-miner]] — lists the launcher in its catalogue.
