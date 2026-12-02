---
id: bp-orbit-drones
description: "BP_OrbitDrones: the escort drones weapon, its owner Meshy robot drone mesh SM_OrbitDrone and material M_OrbitDrone, setup script."
parent: blueprints-player-index
kind: doc
---
# BP_OrbitDrones

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_OrbitDrones (task-604-02; look task-621-02); built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_orbit_drones.py`, after `Tools/unreal/import_orbit_drone_mesh.py` ([[owner-meshy-meshes]]).
- parent_class: ARROrbitDrones ([[sys-weapons]]).
- purpose: the [[orbit-drones]] in game; orbit, touch damage and drone count are C++.
- components: none added; the C++ creates one StaticMeshComponent per drone at run time (absolute transform, yaw = orbit angle + 90 so the mesh +X points along the counter-clockwise travel, NoCollision, no shadow).
- exposed_defaults: DroneMesh = /Game/RogueRigs/Art/OrbitDrone/SM_OrbitDrone (owner Meshy robot, 37.2 x 60 x 24.1 uu, front on +X, pivot at its centre, 2939 triangles), DroneMaterial = M_OrbitDrone (Meshy texture as delivered, Roughness 0.7, Metallic 0), DroneScale (1, 1, 1). OrbitPeriod 2, TouchRadius 30, DroneHeight 170 kept from C++ (StatsRowName OrbitDrones). The task-604 white disc (engine Sphere at (0.6, 0.6, 0.24), MI_GB_OrbitDrone) is no longer used; the MI asset stays unused.
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script. Tests RogueRigs.Weapons.OrbitDrones (3) and RogueRigs.Integration.StartLoadoutRifleOnly (lists BP_OrbitDrones in the BP_Miner catalogue, checks a mesh and material and one collision-free drone mesh per drone) pass. -game frames task-621-03 (`Saved/Captures/task621-03-od`, `task621-03-od-hits`, sheets `task621-03-compare`): 3 robots evenly spaced around the miner, visor toward travel, no ring, damage numbers on touched robots; owner go 2026-12-02. Before look: `task604-05-od` (white discs).

## Relations
- [[blueprints-player-index]] — parent index.
- [[orbit-drones]] — the weapon design.
- [[bp-miner]] — lists BP_OrbitDrones in its catalogue.
- [[owner-meshy-meshes]] — source, scripts and assets of the drone mesh.
