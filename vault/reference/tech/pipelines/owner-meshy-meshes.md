---
id: owner-meshy-meshes
description: "Owner Meshy meshes from task-606 on (grenade, arc and flame turrets, escort drone): zip contents, scripts, outputs, Unreal assets. Append only."
parent: pipelines-index
kind: doc
---
# Owner Meshy meshes: kept files

The owner makes these meshes himself with Meshy AI and hands over the zip (one FBX, one base colour PNG). The zip is untrusted: extracted into a new empty directory, nothing run from it. Every file below is "keep". Each task appends its own section and never rewrites another one. Earlier owner meshes have their own node ([[black-box-mesh]], [[special-barrel-mesh]]).

## Grenade (task-606, owner 2026-11-27)
- Source (keep): `Art/Source/grenade-meshy/Meshy_AI_Rusty_Teal_Grenade_20261127_texture.fbx` (3096 triangles, 0.894 x 0.622 x 0.953 m as delivered) and `Meshy_AI_Rusty_Teal_Grenade_20261127_texture.png` (2048 x 2048 base colour), from `Meshy_AI_Rusty_Teal_Grenade_20261127_texture_fbx.zip`.
- Script: `Tools/art/blender/grenade_meshy.py` (headless Blender, command in its header): uniform scale so the longest side is 32 cm (task-606 Q1, the old sphere), pivot at the bounding-box centre (the shell spins about it), no rotation, decimation only over `--max-tris` 4000 (none: no grenade budget in [[asset-pipeline]], kept as delivered). It exports with the scene unit scale at 0.01: with the factory metre scene, `FBX_SCALE_UNITS` gave a 3200 uu mesh.
- Output: `Art/Meshes/grenade/SM_Grenade.fbx` (3096 triangles, 30.0 x 20.9 x 32.0 cm, one slot, UV0), `T_Grenade_BaseColor.png` (the Meshy texture unchanged), `SM_Grenade.report.json`.
- Unreal: `Tools/unreal/import_grenade_mesh.py` (headless, `ue.js py`, rerunnable): `/Game/RogueRigs/Art/Grenade/SM_Grenade` (no collision built), `T_Grenade_BaseColor`, `M_Grenade` (texture parameter `BaseColorTex`, `Roughness` 0.7, `Metallic` 0). Used by BP_GrenadeShell ([[bp-grenade]]).

## Arc turret (task-609, owner 2026-11-27)
- Source (keep): `Art/Source/arc-turret-meshy/Meshy_AI_Rustbolt_Beacon_20261127_texture.fbx` (9960 triangles, 0.957 x 0.851 x 0.923 m as delivered, one object, one slot) and `Meshy_AI_Rustbolt_Beacon_20261127_texture.png` (2048 x 2048 base colour, blue glow baked around the orb), from `Meshy_AI_Rustbolt_Beacon_20261127_texture_fbx.zip`; critic reviews next to them.
- Script: `Tools/art/blender/arc_turret_meshy.py` (headless Blender, command in its header): the orb is the loose part holding the top vertex and gets its own slot; uniform scale to 90 cm tall (orb centre at 77.8, the old Muzzle); pivot on the orb axis at the lowest vertex; no rotation; no decimation (turret budget of [[asset-pipeline]]); same 0.01 scene unit scale as the grenade. Texture cleaning: orb azure dimmed, pale blue haze neutralised, a hard-edged dark gunmetal collar within 2 orb radii of the orb centre.
- Output: `Art/Meshes/arc-turret/SM_ArcTurret.fbx` (9960 triangles, 93.3 x 83.0 x 90 cm, slots M_ArcTurretBody and M_ArcTurretOrb (288 triangles), UV0), `T_ArcTurret_BaseColor.png` (cleaned), `SM_ArcTurret.report.json`.
- Unreal: `Tools/unreal/import_arc_turret_mesh.py` (headless, rerunnable): `/Game/RogueRigs/Art/ArcTurret/SM_ArcTurret` (no collision built), `T_ArcTurret_BaseColor`, `M_ArcTurretBody`, `M_ArcTurretOrb`. Used by BP_ArcTurret ([[bp-arc-turret]]).

## Flame turret (task-610, owner 2026-11-27)
- Source (keep): `Art/Source/flame-turret-meshy/Meshy_AI_Rusty_Paint_Cannon_20261127_texture.fbx` (10341 triangles, 0.955 x 0.645 x 0.764 m as delivered, one object, 69 loose parts, one slot, UV0, nozzle on -X) and `Meshy_AI_Rusty_Paint_Cannon_20261127_texture.png` (2048 x 2048 base colour), from `Meshy_AI_Rusty_Paint_Cannon_20261127_texture_fbx.zip`; made from the [[flame-turret]] mesh reference.
- Script: `Tools/art/blender/flame_turret_meshy.py` (headless Blender, command in its header): turned 180 degrees so the nozzle is +X; split by loose part at the column/collar junction into a base (legs, column) and a top (collar, body, tank, pipe, nozzle); yaw axis = centre of the column top; uniform scale so the nozzle tip centre is 50 cm high (`--nozzle-z 50`, 74.1 cm tall); base pivot on the axis at the floor, top pivot on the axis at the junction (28.79 cm); no decimation (turret budget of [[asset-pipeline]]); same 0.01 scene unit scale as the grenade; texture unchanged.
- Output: `Art/Meshes/flame-turret/SM_FlameTurretBase.fbx` (6812 triangles), `SM_FlameTurretTop.fbx` (3529 triangles, nozzle tip (44.79, 0.99, 21.21) cm from its pivot in Unreal axes), one slot each, UV0; `T_FlameTurret_BaseColor.png` (the Meshy texture), `SM_FlameTurret.report.json`.
- Unreal: `Tools/unreal/import_flame_turret_mesh.py` (headless, rerunnable): `/Game/RogueRigs/Art/FlameTurret/SM_FlameTurretBase`, `SM_FlameTurretTop` (no collision built), `T_FlameTurret_BaseColor`, `M_FlameTurretBody` (`BaseColorTex`, `Roughness` 0.7, `Metallic` 0). Used by BP_FlameTurret ([[bp-flame-turret]]).

## Escort drone (task-621, owner 2026-12-02)
- Source (keep): `Art/Source/orbit-drone-meshy/Meshy_AI_Rusty_Space_Hopper_20261202_texture.fbx` (6113 triangles, 0.949 x 0.589 x 0.382 m as delivered, one object, 27 loose parts, one slot, UV0, front (teal visor band with vents) on -Y) and `Meshy_AI_Rusty_Space_Hopper_20261202_texture.png` (2048 x 2048 base colour), from `Meshy_AI_Rusty_Space_Hopper_20261202_texture.zip`; made from the [[orbit-drones]] mesh reference.
- Script: `Tools/art/blender/orbit_drone_meshy.py` (headless Blender, command in its header): turned 90 degrees so the front is +X; uniform scale so the largest width seen from above is 60 cm (`--width`, twice the touch radius); pivot at the bounding-box centre; decimated to 2939 triangles (`--max-tris` 3000, the chaser, shooter and kamikaze budget of [[asset-pipeline]]); same 0.01 scene unit scale as the grenade; texture unchanged.
- Output: `Art/Meshes/orbit-drone/SM_OrbitDrone.fbx` (2939 triangles, 37.2 x 60.0 x 24.1 cm, one slot, UV0), `T_OrbitDrone_BaseColor.png` (the Meshy texture), `SM_OrbitDrone.report.json`.
- Unreal: `Tools/unreal/import_orbit_drone_mesh.py` (headless, rerunnable): `/Game/RogueRigs/Art/OrbitDrone/SM_OrbitDrone` (no collision built), `T_OrbitDrone_BaseColor`, `M_OrbitDrone` (`BaseColorTex`, `Roughness` 0.7, `Metallic` 0). Used by BP_OrbitDrones ([[bp-orbit-drones]]).

## Relations
- [[pipelines-index]] — parent index.
- [[asset-pipeline]] — budgets, pivot and texture rules these meshes follow.
- [[bp-grenade]] — the Blueprint that shows the grenade mesh.
- [[bp-arc-turret]] — the Blueprint that shows the arc turret mesh.
- [[bp-flame-turret]] — the Blueprint that shows the flame turret meshes.
- [[flame-turret]] — the flame turret spec and its mesh reference.
- [[bp-orbit-drones]] — the Blueprint that shows the escort drone mesh.
- [[orbit-drones]] — the escort drones spec and its mesh reference.
- [[black-box-mesh]] — an earlier owner Meshy mesh with its own node.
- [[special-barrel-mesh]] — an earlier owner Meshy mesh with its own node.
