---
id: bp-carbine
description: "BP_Carbine and BP_CarbineBullet with MI_CarbineShot and MI_CarbineShotTrail: the carbine weapon and its longer, brighter green tracer."
parent: blueprints-player-index
kind: doc
---
# BP_Carbine, BP_CarbineBullet

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_Carbine, BP_CarbineBullet; /Game/RogueRigs/FX/MI_CarbineShot, MI_CarbineShotTrail (task-599-02, commit 02100769; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_carbine.py`).
- parent_class: ARRCarbine, ARRCarbineBullet ([[sys-weapons]], [[sys-projectiles]]).
- purpose: the [[carbine]] in game; firing, pierce and damage are C++.
- components: BP_Carbine none (never shown, no hand socket). BP_CarbineBullet is a copy of [[bp-projectile]] reparented to ARRCarbineBullet: ShotMesh (engine Sphere at (0, 0, 0), scale (0.48, 0.2, 0.2) = a 48 x 20 uu streak, MI_CarbineShot); TrailMesh (engine Plane at (-180, 0, 0), scale (3.6, 0.2, 1) = 360 x 20 uu, MI_CarbineShotTrail); inherited CollisionCapsule and ProjectileMovement.
- exposed_defaults: BP_Carbine ProjectileClass = BP_CarbineBullet_C (StatsRowName Carbine from C++). BP_CarbineBullet ImpactSparkSystem NS_ShotImpactBurstGreen (kept from BP_Projectile).
- events: BP_CarbineBullet EventBeginPlay as BP_Projectile (trail spawn point in custom primitive data); BP_Carbine none.
- logic_in_bp: that one visual call only.
- assets: MI_CarbineShot (parent M_PlayerLaserShot, Glow 6 = twice the parent default 3); MI_CarbineShotTrail (parent M_PlayerShotTrail, Glow 8 = twice the parent default 4); same green colours as the rifle bullet.
- owner_agent: agent-bp
- verified: compiled, saved, values read back by the script. -game frames (task-599-02 and 05, `Saved/Captures/task599-02-tracer`, `task599-05-line`): carbine bullets leave the rifle Muzzle (rr.Debug.ShotFirstFrame distance 0) every 1.25 s, wider and brighter than the rifle bullet; one bullet through four heavies in a line. Test RogueRigs.Integration.StartLoadoutRifleOnly checks BP_Carbine in the BP_Miner catalogue and its bullet class.

## Relations
- [[blueprints-player-index]] — parent index.
- [[carbine]] — the weapon design.
- [[bp-projectile]] — the rifle bullet it was copied from.
- [[bp-player-laser-shot-material]] — parent of MI_CarbineShot.
- [[bp-player-shot-trail-material]] — parent of MI_CarbineShotTrail.
- [[bp-miner]] — lists BP_Carbine in its catalogue.
