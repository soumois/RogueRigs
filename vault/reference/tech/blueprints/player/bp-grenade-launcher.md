---
id: bp-grenade-launcher
description: "BP_GrenadeLauncher and BP_GrenadeLauncherShell with MI_GB_GrenadeLauncherShell: the grenade launcher weapon and its white placeholder grenade."
parent: blueprints-player-index
kind: doc
---
# BP_GrenadeLauncher, BP_GrenadeLauncherShell

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_GrenadeLauncher, BP_GrenadeLauncherShell; /Game/RogueRigs/Materials/GreyBox/MI_GB_GrenadeLauncherShell (task-603-02, commit 9f7a9600; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_grenade_launcher.py`).
- parent_class: ARRGrenadeLauncher, ARRGrenadeShell ([[sys-weapons]]).
- purpose: the [[grenade-launcher]] in game; throw, flight, explosion, magazine and reload are C++.
- components: BP_GrenadeLauncher none added. BP_GrenadeLauncherShell: GrenadeMesh (engine Sphere under Root, 32 uu, MI_GB_GrenadeLauncherShell, NoCollision, no overlap events, no cast shadow), the placeholder sphere of the task-598 grenade shell; kept when the grenade got the owner Meshy mesh (task-606 Q3), and it does not tumble (`bTumble` stays false from C++).
- exposed_defaults: BP_GrenadeLauncher GrenadeClass = BP_GrenadeLauncherShell_C (StatsRowName GrenadeLauncher from C++). MI_GB_GrenadeLauncherShell: same parent as MI_GB_ArcTurretOrb, Color (0.80, 0.80, 0.76), player-side white; rust (0.30, 0.07, 0.02) was tried first and read poorly on the red floor (task-603-02 capture).
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script. Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_GrenadeLauncher in the BP_Miner catalogue and checks its GrenadeClass is a Blueprint child of ARRGrenadeShell. -game frames (`Saved/Captures/task603-05-gl3`, `task603-05-gl2`): white grenade in flight along the aim, explosion smaller than the grenade's at the same spot.

## Relations
- [[blueprints-player-index]] — parent index.
- [[grenade-launcher]] — the weapon design.
- [[bp-miner]] — lists BP_GrenadeLauncher in its catalogue.
