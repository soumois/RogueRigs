---
id: bp-grenade
description: "BP_Grenade and BP_GrenadeShell: the grenade auto weapon and its thrown shell, the owner Meshy grenade mesh tumbling in flight."
parent: blueprints-player-index
kind: doc
---
# BP_Grenade, BP_GrenadeShell

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_Grenade, BP_GrenadeShell (task-598-02, commit d8ed5d29; mesh and tumble task-606-03, commit 5afd3f41; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_grenade.py`, after `Tools/unreal/import_grenade_mesh.py`). Mesh assets: [[owner-meshy-meshes]].
- parent_class: ARRGrenadeWeapon (an auto weapon on ARRWeapon since task-613, was a click weapon), ARRGrenadeShell ([[sys-weapons]]).
- purpose: the [[grenade]] in game; auto throw, magazine and reload, flight, tumble and explosion are C++.
- components: BP_Grenade none added. BP_GrenadeShell: GrenadeMesh (SM_Grenade under Root, scale 1: 30.0 x 20.9 x 32.0 uu, pivot at its centre, material M_Grenade, NoCollision, no overlap events, no cast shadow).
- exposed_defaults: BP_Grenade GrenadeClass = BP_GrenadeShell_C (StatsRowName Grenade from C++). BP_GrenadeShell: `bTumble` true, `TumbleSpeedMin` 180, `TumbleSpeedMax` 360 deg/s (task-606 Q2, provisional owner 2026-11-27), `TumbleAxisDrift` 90 deg/s (executor default, not in Q2); keeps the C++ ExplosionFXClass (BP_ExplosionFX_Barrel). The task-598 teal sphere material `/Game/RogueRigs/Materials/GreyBox/MI_GB_Grenade` is no longer used (asset left in place).
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script on two runs. Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_Grenade in the BP_Miner catalogue and checks its GrenadeClass is a Blueprint child of ARRGrenadeShell; RogueRigs.Weapons.Grenade.Tumble covers the C++ tumble. -game frames (task-606-04): `Saved/Captures/Grenade606slow` (slomo 0.15; `zoom.png` before sphere vs new mesh, `flight-a.png`, `flight-b.png`: cream and teal grenade turning frame to frame, two throws differ) and `Saved/Captures/Grenade606` (real time: explosion at the aimed spot, damage number on the robot inside). Before look: `Saved/Captures/Grenade05`. Task-613: native parent became an auto weapon; BP_Grenade recompiled up to date headless with no change (values unchanged); -game frames `Saved/Captures/Grenade613` (thrown with no click every 2.5 s, HUD slot with one reload bar, `hud_compare.png` against Grenade606slow).

## Relations
- [[blueprints-player-index]] — parent index.
- [[grenade]] — the weapon design.
- [[bp-miner]] — lists BP_Grenade in its catalogue.
- [[bp-grenade-launcher]] — keeps the old placeholder sphere, tinted white, without tumble.
- [[owner-meshy-meshes]] — source files, script and Unreal assets of SM_Grenade.
