---
id: bp-homing-smg
description: "BP_HomingSmg, BP_HomingSmgBullet and BP_LockMarker with MI_LockMarker: the homing SMG weapon, its small green bullet and the teal lock ring."
parent: blueprints-player-index
kind: doc
---
# BP_HomingSmg, BP_HomingSmgBullet, BP_LockMarker

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_HomingSmg, BP_HomingSmgBullet, BP_LockMarker; /Game/RogueRigs/FX/MI_LockMarker (task-600-02, commit 52a172ba; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_homing_smg.py`).
- parent_class: ARRHomingSmg, ARRHomingBullet, ARRLockMarker ([[sys-weapons]], [[sys-projectiles]]).
- purpose: the [[homing-smg]] in game; lock, salvo, homing and retarget are C++.
- components: BP_HomingSmg none (never shown). BP_HomingSmgBullet is a copy of [[bp-projectile]] reparented to ARRHomingBullet: ShotMesh (engine Sphere, scale 0.11 = 11 uu, M_PlayerLaserShot); TrailMesh (engine Plane at (-55, 0, 0), scale (1.1, 0.11, 1) = 110 x 11 uu, M_PlayerShotTrail); inherited CollisionCapsule and the homing ProjectileMovement. BP_LockMarker: Ring (engine Plane under Root, scale (1.5, 1.5, 1) = 150 uu, MI_LockMarker, no collision, no shadow).
- exposed_defaults: BP_HomingSmg ProjectileClass = BP_HomingSmgBullet_C, LockMarkerClass = BP_LockMarker_C (StatsRowName HomingSmg from C++). BP_LockMarker ReferenceRadius 50, FloorOffset 4 (C++ defaults): ARRHomingSmg scales it to the robot hit radius over 50.
- events: BP_HomingSmgBullet EventBeginPlay as BP_Projectile (trail spawn point); the others none.
- logic_in_bp: that one visual call only.
- assets: MI_LockMarker (parent M_GroundRing, the heal ring material; Color (0, 0.85, 0.75) teal, Opacity 0.9).
- owner_agent: agent-bp
- verified: compiled, saved, values read back by the script. -game frames (`Saved/Captures/task600-02-curve`, `task600-05-smg`): teal rings under the locked robots during the lock, then green bullets to five robots in different directions, 12 on each. Test RogueRigs.Integration.StartLoadoutRifleOnly checks BP_HomingSmg in the BP_Miner catalogue and its bullet class.

## Relations
- [[blueprints-player-index]] — parent index.
- [[homing-smg]] — the weapon design.
- [[bp-projectile]] — the rifle bullet it was copied from.
- [[bp-miner]] — lists BP_HomingSmg in its catalogue.
