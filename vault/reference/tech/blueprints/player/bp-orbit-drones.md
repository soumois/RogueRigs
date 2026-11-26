---
id: bp-orbit-drones
description: "BP_OrbitDrones with MI_GB_OrbitDrone: the escort drones weapon and its white placeholder drone discs."
parent: blueprints-player-index
kind: doc
---
# BP_OrbitDrones

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_OrbitDrones; /Game/RogueRigs/Materials/GreyBox/MI_GB_OrbitDrone (task-604-02, commit 8eec30fc; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_orbit_drones.py`).
- parent_class: ARROrbitDrones ([[sys-weapons]]).
- purpose: the [[orbit-drones]] in game; orbit, touch damage and drone count are C++.
- components: none added; the C++ creates one StaticMeshComponent per drone at run time (absolute transform, NoCollision, no shadow).
- exposed_defaults: DroneMesh = /Engine/BasicShapes/Sphere, DroneScale (0.6, 0.6, 0.24) = a 60 x 60 x 24 uu disc (twice the touch radius), DroneMaterial = MI_GB_OrbitDrone (same parent as MI_GB_ArcTurretOrb, Color (0.80, 0.80, 0.76), player-side white). OrbitPeriod 2, TouchRadius 30, DroneHeight 170 kept from C++ (StatsRowName OrbitDrones).
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script. Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_OrbitDrones in the BP_Miner catalogue, checks its mesh and material and one collision-free drone mesh per drone. -game frames (`Saved/Captures/task604-02-od`, `task604-05-od`): 3 white discs evenly spaced around the miner, turning, 15 damage numbers on robots they touch.

## Relations
- [[blueprints-player-index]] — parent index.
- [[orbit-drones]] — the weapon design.
- [[bp-miner]] — lists BP_OrbitDrones in its catalogue.
