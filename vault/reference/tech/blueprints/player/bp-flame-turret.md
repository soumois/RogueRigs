---
id: bp-flame-turret
description: "BP_FlameTurretLauncher and BP_FlameTurret with MI_GB_FlameTurretNozzle: the flame turret placeholder body and flame look."
parent: blueprints-player-index
kind: doc
---
# BP_FlameTurretLauncher, BP_FlameTurret

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_FlameTurretLauncher, BP_FlameTurret; /Game/RogueRigs/Materials/GreyBox/MI_GB_FlameTurretNozzle (task-602-02, commit 0ad76c62; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_flame_turret.py`).
- parent_class: ARRFlameTurretLauncher, ARRFlameTurret ([[sys-turret]]).
- purpose: looks of the [[flame-turret]]; placement, targeting, cone ticks and puff motion are C++.
- components: BP_FlameTurretLauncher none (never shown). BP_FlameTurret: FlameBaseMesh (engine Cube, under Root, z 22, scale (0.56, 0.56, 0.44) = 56 x 56 x 44 uu, MI_GB_ArcTurretBody grey, shared with the arc turret); FlameNozzleMesh (engine Cylinder, under HeadPivot so it turns, pitch -90 along +X, centre (26, 0, 50), scale (0.18, 0.18, 0.52) = 18 x 52 uu, MI_GB_FlameTurretNozzle orange (1, 0.32, 0.03)); both NoCollision, no overlap events, no cast shadow. Inherited Muzzle at the nozzle tip (52, 0, 50): the cone apex. Inherited FlameLook (world-space puffs), HeadPivot and BlobShadow unmoved.
- exposed_defaults: BP_FlameTurretLauncher TurretClass = BP_FlameTurret_C (StatsRowName FlameTurret from C++). BP_FlameTurret FlameMaterial = M_FlamePuff ([[bp-flamethrower]]), given to FlameLook at BeginPlay.
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script. Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_FlameTurretLauncher in the BP_Miner catalogue and places BP_FlameTurret (base and nozzle without collision, nozzle under HeadPivot, flame material on the look). -game frames (`Saved/Captures/task602-02-flameturret`, `task602-05-flameturret`): grey cube with the orange nozzle turned to the robot, yellow-orange puffs from the nozzle onto it, 4-damage numbers.

## Relations
- [[blueprints-player-index]] — parent index.
- [[sys-turret]] — the C++ flame turret classes.
- [[flame-turret]] — the weapon design.
- [[bp-arc-turret]] — the arc turret it mirrors.
- [[bp-flamethrower]] — owns M_FlamePuff.
- [[bp-miner]] — lists the launcher in its catalogue.
