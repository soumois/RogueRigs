---
id: flame-turret
description: "Flame turret: a click weapon placing a turret that turns a flamethrower cone on the nearest robot; owner Meshy body; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Flame turret

Decided in [[task-602-flame-turret]] (owner 2026-11-26: defaults accepted, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut"); every value provisional, owner 2026-11-26.

- fire_mode: deployable click weapon ([[weapons-index]]): its mouse click places a turret on the aimed spot under the [[turret]] rules: charges, one recharge at a time, fixed lifetime, invincible, no collision, 100 uu spacing, stats copied at placement.
- targeting: locks the nearest robot within `Range` in line of sight, like the turret launcher turret, and keeps it while valid; its head turns toward it.
- projectile: none; it sprays the [[flamethrower]] cone at the locked robot, continuously while a robot is locked: each tick hits every robot inside the cone at once, with no rock block between.
- effect_on_hit: normal damage per tick, each hit rolls its own crit; no burn after leaving the cone.
- blocked_by_rock: yes.
- stats: `WeaponStats.csv` row `FlameTurret`: `Damage` (per tick per robot), `FireRate` (ticks per second), `CritChance`, `CritDamage`, `MagazineSize` (charges), `ReloadTime` (recharge per charge), `TurretLifetime`, `Range` (cone reach and lock range), `SpreadDeg` (cone half angle). Cone and tick values as the flamethrower row. In-game name `DisplayName` "Flame turret" (owner name "Tourelle lance-flammes").
- upgradable_stats: damage, fire rate, reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards, copied at placement); `Range` and `SpreadDeg` are not upgraded.
- vfx_sfx: the flamethrower placeholder flame puffs from the nozzle tip; body = the owner Meshy mesh below (task-602 grey box and orange cylinder replaced, task-610); sound open.
- icon: 2D HUD and card icon, [[placeholder-weapon-icons]].
- mesh_reference: the flame turret icon without its flame jet (tripod, body, white plates, rust, bolts and orange nozzle unchanged), its rounded fuel tank body recoloured from teal to the explosive barrel orange #FF6A00 (sRGB of the `Color` parameter of `MI_Barrel_body`, linear 1.0 / 0.1441 / 0.0, read from the Unreal material 2026-11-27; same as `M_Barrel_body` in `Tools/art/blender/barrel.py`, [[barrel-asset]]), white plates and rust kept; same view and style, magenta background plus a keyed transparent PNG, kept in `Art/Source/flame-turret-icon/mesh-reference/` with its prompt, for the owner image-to-mesh (Meshy): `20261127-170936-flame-turret-mesh-reference-1.png` (magenta), `20261127-170936-flame-turret-mesh-reference-1-keyed.png` (transparent), prompt `prompts/01-flame-turret-no-flame-orange-tank.txt`, run log and critic review next to them; the flame is a VFX, never in the mesh. The HUD icon `T_Icon_flame_turret` is not replaced. The orange tank is a deviation the owner chose from white + teal + rust for turrets (orange reads "explodes", fitting a fuel tank) (provisional, owner 2026-11-27, [[task-608-flame-turret-mesh-reference]]).
- mesh: the owner Meshy mesh (Meshy_AI_Rusty_Paint_Cannon_20261127, made from the mesh reference above) replaces the placeholder body, split in two: a fixed base (tripod) with its pivot at the floor centre, and a turning top (tank, pipe and nozzle, everything above the tripod) with its pivot on the vertical axis at the tripod/top junction, yaw only, turning toward the locked robot like the placeholder head; about the placeholder size, scaled so the nozzle tip sits at the placeholder nozzle height (74 cm tall, 92 cm long); body texture from the Meshy PNG, orange tank kept; the flame puffs start at the nozzle tip of the new mesh and follow the turn; gameplay unchanged (provisional, owner 2026-11-27, [[task-610-flame-turret-meshy-mesh]]).
- texts: card description "Places a turret that turns its flame on the nearest robot."; card lore line `wpn_flame_turret` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[turret]] — the placement, charge and lifetime rules it reuses.
- [[flamethrower]] — the cone and tick rule it reuses.
- [[sys-turret]] — the C++ classes.
- [[bp-flame-turret]] — the Blueprints.
- [[task-602-flame-turret]] — the task that decided it.
- [[owner-meshy-meshes]] — the kept files of its owner Meshy mesh.
