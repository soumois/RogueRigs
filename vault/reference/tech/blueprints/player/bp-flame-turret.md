---
id: bp-flame-turret
description: "BP_FlameTurretLauncher and BP_FlameTurret: the owner Meshy flame turret body (fixed base, turning top), nozzle flame apex and flame look."
parent: blueprints-player-index
kind: doc
---
# BP_FlameTurretLauncher, BP_FlameTurret

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_FlameTurretLauncher, BP_FlameTurret (task-602-02, commit 0ad76c62; body swapped task-610-02, commit a4aa3fb1); meshes and material in /Game/RogueRigs/Art/FlameTurret ([[owner-meshy-meshes]]). Built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_flame_turret.py` after `import_flame_turret_mesh.py`.
- parent_class: ARRFlameTurretLauncher, ARRFlameTurret ([[sys-turret]]).
- purpose: looks of the [[flame-turret]]; placement, targeting, cone ticks and puff motion are C++.
- components: BP_FlameTurretLauncher none (never shown). BP_FlameTurret: FlameBaseMesh (SM_FlameTurretBase: legs and blue column, pivot on the yaw axis at the floor) under Root at the origin, never turns; FlameTopMesh (SM_FlameTurretTop: collar, body, orange tank, pipe, nozzle, pivot on the same axis at the junction) under HeadPivot at (0, 0, 28.79), so it turns in place on the column, yaw only; both scale 1 (74 cm tall, 92 cm long, nozzle along +X), mesh material M_FlameTurretBody (no override), NoCollision, no overlap events, no cast shadow. Inherited Muzzle under HeadPivot at the nozzle tip (44.79, 0.99, 50): the cone apex, its height the C++ `ShotHeight` 50. Inherited FlameLook (world-space puffs), HeadPivot (root origin) and BlobShadow unmoved. The task-602 grey cube and orange cylinder (FlameNozzleMesh) are gone; MI_GB_ArcTurretBody (shared with the arc turret) and MI_GB_FlameTurretNozzle are no longer used here and stay in place.
- exposed_defaults: BP_FlameTurretLauncher TurretClass = BP_FlameTurret_C (StatsRowName FlameTurret from C++). BP_FlameTurret FlameMaterial = M_FlamePuff ([[bp-flamethrower]]), given to FlameLook at BeginPlay.
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script (rerun twice). Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_FlameTurretLauncher in the BP_Miner catalogue and places BP_FlameTurret (base and top without collision, top under HeadPivot, base off it, flame material on the look); RogueRigs.Turret 12/12. -game frames (`Saved/Captures/FlameTurret610c`, `FlameTurret610`, task-610-03): Meshy body standing on its legs, top idle then turned to the locked robot while the legs keep their orientation, puffs from the nozzle mouth onto it, 4-damage numbers. Before: `Saved/Captures/task602-05-flameturret` (placeholder).

## Relations
- [[blueprints-player-index]] — parent index.
- [[sys-turret]] — the C++ flame turret classes.
- [[flame-turret]] — the weapon design.
- [[bp-arc-turret]] — the arc turret it mirrors.
- [[bp-flamethrower]] — owns M_FlamePuff.
- [[bp-miner]] — lists the launcher in its catalogue.
- [[owner-meshy-meshes]] — the kept mesh sources, scripts and Unreal assets.
