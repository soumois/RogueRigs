---
id: bp-player-shot-trail-material
description: "M_PlayerShotTrail, the additive green tapering trail behind rifle and turret bullets, and its TrailMesh plane; open for values or the spawn clip."
parent: blueprints-fx-index
kind: doc
---
# M_PlayerShotTrail and TrailMesh

- asset_path: /Game/RogueRigs/FX/M_PlayerShotTrail (material, task-562-01, commit dcd242f8); used by the `TrailMesh` component of [[bp-projectile]] (rifle) and BP_TurretBullet ([[bp-turret]], task-562-02, commit 022ff2f6)
- parent_class: UMaterial
- purpose: the short green trail of the player laser shots, so players notice the projectiles rather than the aim laser ([[color-code]] player laser row, owner 2026-11-18, provisional). Shotgun pellets have none ([[bp-shotgun]]).
- components: TrailMesh, a StaticMeshComponent under the root CollisionCapsule of each bullet Blueprint: engine `/Engine/BasicShapes/Plane` (100 x 100 uu, faces +Z), relative location (-80, 0, 0), scale (1.6, 0.15, 1), so the streak is 160 uu long and 15 uu wide, its head at the bullet centre and its body behind it (the actor faces its velocity); NoCollision, no overlap events, no cast shadow. It moves and is destroyed with the bullet, so nothing is left after an impact.
- exposed_defaults: Unlit, Additive, two sided. VectorParameter `Head` (0.75, 1, 0.7), `Body` (0.12, 1, 0.1), `Tail` (0, 0.18, 0.02); ScalarParameter `Glow` 4, `Falloff` 1, `SwapUV` 0, `FlipU` 0 (engine Plane: U runs along +X); VectorParameter `SpawnData` on custom primitive data 0..3, default (0, 0, 0, 0). Length, width and glow approved by the owner on the preview capture (2026-11-18, provisional).
- events: each bullet Blueprint's EventBeginPlay calls `SetCustomPrimitiveDataVector4(TrailMesh, 0, (actor location, 1))`: the spawn point. A rifle bullet spawns on the miner axis before its sweep to the Muzzle ([[sys-projectiles]]); a turret bullet at the turret Muzzle.
- logic_in_bp: one Custom node `ShotTrail` (float3, emissive): t = U (1 at the bullet, 0 at the tail); colour Tail to Body to Head along t; width tapers from full at the head to nothing at the tail (smoothstep edge); times pow(t, Falloff) x Glow. Pixels behind the spawn point (dot(world position - SpawnData.xyz, the mesh X axis in world) < 0) are cut when SpawnData.w = 1, so the first frames never draw the streak back through the miner or the turret.
- assets: engine Plane mesh. Builder: `Tools/unreal/shot_trail.py` (headless, editor closed; env `SHOTTRAIL_ARGS="bp=<path> length=160 width=15"`; idempotent, it probes the Plane UVs and adds or updates TrailMesh). The BeginPlay node is written through MCP, not by the script.
- verified: -game captures `Saved/Captures/task562-after3` (rifle) and `Saved/Captures/task562-final` (rifle, turrets, shotgun, Shooter), not committed: tapering green streaks on rifle and turret bullets, none on pellets, none left after impact, no streak behind the miner at spawn. Unverified: 60 fps, owner view of the turret trail.
- owner_agent: agent-bp

## Relations
- [[blueprints-fx-index]] — parent index.
- [[bp-projectile]] — the rifle bullet that carries it.
- [[bp-turret]] — BP_TurretBullet carries it.
- [[bp-player-laser-shot-material]] — the bullet's own green material.
- [[color-code]] — the colour row it implements.
- [[task-562-player-laser-shot-trail]] — the task that made it.
