---
id: bp-grenade
description: "BP_Grenade and BP_GrenadeShell with MI_GB_Grenade: the grenade click weapon and its teal placeholder sphere."
parent: blueprints-player-index
kind: doc
---
# BP_Grenade, BP_GrenadeShell

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_Grenade, BP_GrenadeShell; /Game/RogueRigs/Materials/GreyBox/MI_GB_Grenade (task-598-02, commit d8ed5d29; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_grenade.py`).
- parent_class: ARRGrenadeWeapon, ARRGrenadeShell ([[sys-weapons]]).
- purpose: the [[grenade]] in game; throw, flight, explosion and charges are C++.
- components: BP_Grenade none added. BP_GrenadeShell: GrenadeMesh (engine Sphere under Root, 32 uu, MI_GB_Grenade, NoCollision, no overlap events, no cast shadow).
- exposed_defaults: BP_Grenade GrenadeClass = BP_GrenadeShell_C (StatsRowName Grenade from C++). BP_GrenadeShell keeps the C++ ExplosionFXClass (BP_ExplosionFX_Barrel). MI_GB_Grenade: same parent as MI_GB_ArcTurretOrb, colour (0.03, 0.42, 0.40), player-side teal.
- events: none.
- logic_in_bp: none.
- owner_agent: agent-bp
- verified: compiled and saved; values read back by the script. Test RogueRigs.Integration.StartLoadoutRifleOnly lists BP_Grenade in the BP_Miner catalogue and checks its GrenadeClass is a Blueprint child of ARRGrenadeShell. -game frames (`Saved/Captures/Grenade02b`, `Saved/Captures/Grenade05`): teal grenade in flight toward the aimed spot, explosion at that spot, damage number 60 on the robot inside, grenade icon in its HUD slot.

## Relations
- [[blueprints-player-index]] — parent index.
- [[grenade]] — the weapon design.
- [[bp-miner]] — lists BP_Grenade in its catalogue.
- [[bp-grenade-launcher]] — the same placeholder sphere, tinted white.
