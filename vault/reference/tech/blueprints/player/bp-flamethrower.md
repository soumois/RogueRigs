---
id: bp-flamethrower
description: "BP_Flamethrower and M_FlamePuff: the flamethrower weapon and the material of its placeholder flame puffs."
parent: blueprints-player-index
kind: doc
---
# BP_Flamethrower, M_FlamePuff

- asset_path: /Game/RogueRigs/Blueprints/Weapons/BP_Flamethrower; /Game/RogueRigs/FX/M_FlamePuff (task-601-02, commit 69928f6b; built and rerunnable headless with `node Tools/unreal/ue.js py Tools/unreal/setup_flamethrower.py`).
- parent_class: ARRFlamethrower ([[sys-weapons]]).
- purpose: the [[flamethrower]] in game; cone, ticks, magazine and the puff motion are C++.
- components: none added; inherited FlameLook (URRFlameLookComponent, engine Sphere, world-space instances).
- exposed_defaults: FlameMaterial = M_FlamePuff (StatsRowName Flamethrower from C++); given to FlameLook at BeginPlay.
- events: none.
- logic_in_bp: none.
- assets: M_FlamePuff: unlit, translucent, used with instanced static meshes; PerInstanceCustomData 0 = puff age share t; emissive = lerp yellow (1, 0.7, 0.1) to orange (1, 0.3, 0.02) over t 0 to 0.5, then to red (0.75, 0.06, 0.01) over 0.5 to 1, times 1.2; opacity 0.9 x (1 - 0.55 t^2). A first pass at emissive 2.5 read too pale and was corrected in task-601-02.
- owner_agent: agent-bp
- verified: compiled, saved, values read back by the script. -game frames (`Saved/Captures/task601-02-flame2`, `task601-05-flame`): orange-yellow puffs fill the cone from the rifle Muzzle along the aim, 4-damage numbers on the robot inside. Test RogueRigs.Integration.StartLoadoutRifleOnly checks BP_Flamethrower in the BP_Miner catalogue and its FlameMaterial.

## Relations
- [[blueprints-player-index]] — parent index.
- [[flamethrower]] — the weapon design.
- [[bp-miner]] — lists BP_Flamethrower in its catalogue.
