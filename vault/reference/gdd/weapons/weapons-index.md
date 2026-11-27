---
id: weapons-index
description: "Weapons (rifle, shotgun, turrets, carbine, homing SMG, flamethrower, grenade, grenade launcher, orbit drones), upgrades, rarities, damage numbers. Open for combat tuning or weapon implementation."
parent: gdd-index
kind: note
---
# Weapons and upgrades

All weapons fire automatically toward the aim, except click weapons (provisional, owner 2026-11-26, [[task-596-click-weapons-groundwork]]): a click weapon is used by a mouse click; the miner owns at most two, the first acquired on the left click, the second on the right click. Click weapons: turret launcher, arc turret, flame turret (the grenade became an auto weapon, provisional, owner 2026-11-27, [[task-613-grenade-auto-weapon]]). Weapon data has a `Radius` column (uu, area of effect, not upgradable). No shot passes over a rock block. Only the player's first weapon (the burst rifle; the demo always starts with it) is shown in the hand; the shots of every other player weapon leave from its Muzzle (owner 2026-10-31, task-412: "on affiche que la première arme du joueur, les autres armes partent de ce muzzle").

## Children
- [[burst-rifle]] — default weapon, fires projectile bursts.
- [[shotgun]] — instant conical wave with knockback.
- [[turret]] — the turret launcher and the turrets it places.
- [[arc-turret]] — click weapon placing a turret that pulses damage on every robot in its radius.
- [[grenade]] — auto weapon throwing a grenade on an arc toward the aim, exploding on every robot in its radius.
- [[carbine]] — auto weapon, slow heavy single bullets piercing a line of robots.
- [[homing-smg]] — auto weapon, locks the 5 nearest robots, then a staggered homing salvo.
- [[flamethrower]] — auto weapon, short flame cone toward the aim, damage ticks on every robot inside.
- [[flame-turret]] — click weapon placing a turret that turns the flamethrower cone on the nearest robot.
- [[grenade-launcher]] — auto weapon lobbing the grenade toward the aim, weaker than the grenade.
- [[orbit-drones]] — passive weapon, 3 escort drones circling the miner and damaging the robots they touch.
- [[upgrades]] — the level-up pool: targeted and global upgrades, effects, stacking.
- [[rarities]] — 5 tiers, fixed values, luck, UI-only colors.
- [[damage-numbers]] — floating hit numbers.

## Relations
- [[gdd-index]] — parent index.
