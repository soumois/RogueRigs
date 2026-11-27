---
id: sys-aim-indicator
description: "Miner aim laser sight component: red glow and core planes, red end dot, stops on robots, rock, barrel body; tuning. Open to change it."
parent: systems-combat-index
kind: doc
---
# Aim indicator

- responsibility: draw the [[aim-indicator]]: a thin, static, fairly transparent red laser sight from the shown hand weapon Muzzle along the aim, horizontal at Muzzle height, no length cap, stopping at the first robot, rock or barrel, with a red dot where it touches (task-561, owner 2026-11-18, values provisional). Pure visual. No turret laser, no other reticle.
- main_classes: `Source/RogueRigs/AimIndicator/RRAimIndicatorComponent.h/.cpp`: `URRAimIndicatorComponent` (a `USceneComponent`, Config=Game; commits 54a329e3, d9602895 for task-561). Default subobject `AimIndicator` of `ARRMiner`. At `BeginPlay` it creates four transient engine Plane children (no collision, shadow, decals or tick, absolute transform): `AimLaserMesh` (red glow) and `AimLaserCoreMesh` (pale core), each with a dynamic instance of [[bp-aim-laser-material]]; `AimLaserDotHaloMesh` and `AimLaserDotMesh`, each with a dynamic instance of `M_BlobShadow` ([[bp-blob-shadow-material]]). Translucency sort priority 0 to 3 in that order.
- entry_points: `RefreshIndicator()`, `HideIndicator()` (all four planes), `GetLaserLength()`.
- placement: ticks at `TG_PostPhysics`. Origin = Muzzle of the shown hand weapon, fallback the first weapon's `GetShotOrigin()` ([[sys-weapons]]). Direction = `ARRMiner::GetAimDirection` flattened: the raw aim only (task-588, owner 2026-11-22), toward the floor point under the cursor or along the stick; neither the aim assist nor the robot under the cursor moves it, they turn only the bullets ([[sys-weapons]]). Before task-588 the robot under the cursor (task-576) set the aim to its centre, so the laser snapped to robots and followed them without input. Both line planes centred at Muzzle + aim x length / 2, local +X along the aim; the core plane 0.05 uu above the glow.
- length (task-468, rule kept): nearer of the first block and the first living robot hit by a capsule sweep of radius `RobotSweepRadius` 9.5 (shield chaser included), both searched over `TraceReach` 10000 uu, a bound past the screen edge. Blocks: `FindBlockDistance` uses `ARRArenaGrid::GetClearDistance` ([[sys-grid]]); a barrel cell stops the line on the drawn barrel body, a circle of `ARRArenaGrid::GetBarrelBodyRadius()` around the cell centre (owner 2026-11-18, "Corrige juste le baril"), and a line crossing a barrel cell without touching the body goes on. Pickups, turrets, drone, console and extractor never stop it.
- look (task-561, provisional): `Width` 9.5 uu glow plane, `Color` linear (1.0, 0.017, 0.0097) = sRGB about (255, 35, 25), CoreFrac pushed 0, `GlowOpacity` 0.15 peak on the axis falling as (1 - d)^2; `CoreWidth` 1.5 uu core plane, `CoreColor` linear (1.0, 0.305, 0.262) = sRGB about (255, 150, 140), `Opacity` 0.5, CoreFrac 1, no glow; `EmissiveGain` 1; `TipFadeFrac` 0 (sharp end, task-468). Static, no pulse. Was lime green, core 3 uu plus 8 uu glow ([[task-469-aim-laser-green]]).
- end_dot (task-561, provisional): shown only when the length is under `TraceReach` (a robot or block was hit). Placed at the line end, facing the camera (normal = minus the player camera view direction), pulled `DotLift` 12 uu toward the camera so a wall face or robot body does not cut it. Halo: `DotDiameter` 8 + 2 x `DotHaloWidth` 6 = 20 uu, Tint `Color` x `DotHaloGain` 1.5, EdgeStart 0, opacity `DotHaloOpacity` 0.8 (custom primitive data 0). Centre: 8 uu, Tint `DotColor` linear (1.0, 0.45, 0.40) x `DotGain` 2, EdgeStart 0.7, opacity 1. `DotMaterialPath` (Config) /Game/RogueRigs/FX/BlobShadow/M_BlobShadow; missing, only the dot is lost (one warning).
- hiding: when the owner is not a living miner, the Options aim toggle is off, a mesh or material is missing, there is no weapon, or the length is 0. `ARRMiner::HandleDeath` calls `HideIndicator()`. Mouse and stick alike.
- where to tune: the component properties above (header defaults; `BP_Miner` overrides none); pushed to the material instances at `BeginPlay`.
- debug: `rr.Debug.Aim <Yaw|off>` (task-423, in `Debug/RRVisualCheckCommands.cpp`) fixes the aim; `rr.Debug.AimAtBlock <barrel|rock> [Distance]` (task-561, `Debug/RRAimLaserDebugCommands.cpp`) moves the miner near the nearest barrel and aims at it, or aims at the nearest rock at least Distance away. `rr.Debug.AimCursor <fx> <fy> | off` (task-588, `Debug/RRDebugCursorAim.h/.cpp`): the mouse aim deprojects that viewport fraction instead of the real cursor, which never reaches a background `-game` window; `ARRMiner::UpdateMouseAim` reads it. All cheat-only, not in shipping ([[tool-capture]]).
- depends_on: [[sys-player]], [[sys-weapons]], [[sys-grid]].
- implements: [[aim-indicator]].
- gotchas:
  - Deriving the component from `UStaticMeshComponent` crashed `BP_Miner` load ("Serial size mismatch 54 vs 46"): hence a `USceneComponent` plus runtime child meshes.
  - The muzzle is higher than a barrel, so on a barrel the dot shows on the lid rim (accepted by the owner, 2026-11-18).
  - The 1.5 uu core is about 1.3 px at the game camera; the line is faint over the bright orange light pool around the miner (accepted by the owner).
- verified (task-561, owner validation 2026-11-18): -game captures `Saved/Captures/task561-after2`, `task561-barrel`, sheets in `Saved/Captures/task561-sheet/`: red thin line from the Muzzle, dot on a chaser, a wall and a barrel lid, no dot in open space, distinct from the cyan-green burst rifle shots and from the thicker Shooter targeting laser. Build only, no test covers the component.

## Relations
- [[systems-combat-index]] — parent index.
- [[aim-indicator]] — the GDD feature it implements.
- [[bp-aim-laser-material]] — the line material and its parameters.
- [[bp-blob-shadow-material]] — the disc material reused for the end dot.
- [[sys-player]] — the miner that owns the component and hides it at death.
- [[sys-weapons]] — the Muzzle the laser starts at.
- [[sys-grid]] — block query and barrel body radius that stop the laser.
- [[tool-capture]] — captures of the laser use `rr.Debug.Aim` and `rr.Debug.AimAtBlock`.
- [[task-423-miner-aim-laser-range-fade]] — task that set `rr.Debug.Aim`.
- [[task-468-aim-laser-unlimited-length]] — task that removed the range cap and the tip fade.
- [[task-469-aim-laser-green]] — former lime green colour.
- [[task-561-aim-laser-red-sight]] — red laser sight, end dot and barrel body stop.
- [[sys-ground-aim-zone]] — the separate weapon-specific layer (task-614, reworked by task-616): one small teal ring at the cursor distance for lobbed weapons, since the laser gives the direction only; the laser is unchanged by it.
- [[task-588-aim-laser-raw-aim]] — laser on the raw aim only; captures `Saved/Captures/task588-laser2`, `task588-bend2`.
