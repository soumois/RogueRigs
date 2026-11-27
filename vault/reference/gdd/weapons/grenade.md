---
id: grenade
description: "Grenade: a click weapon throwing a grenade on an arc to the aimed spot, exploding on every robot in its Radius; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Grenade

Decided in [[task-598-grenade]] (owner 2026-11-26: "Grenade", and "il faut rajouter la valeur \"Radius\" pour certaines armes ( pour les explosions grenade, lance grenade )"; defaults of Q1 and Q2 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."); every value provisional, owner 2026-11-26. Look and tumble: [[task-606-grenade-meshy-mesh]] (owner 2026-11-27: "Il faudra qu'elle rotate de maniére un peu chatotique lorsqu'elle est envoyée ( pas trop rapide non plus )", defaults "Tout par défaut"), provisional, owner 2026-11-27.

- fire_mode: click weapon ([[weapons-index]]): one press throws one grenade; never fires on its own.
- throw: aimed spot = the cursor point (gamepad: `Range` ahead along the aim), capped at `Range`; the first block on the line (rock, ore, barrel) stops it just in front, so no grenade passes over a rock block (Q2); an arc from the shown weapon's Muzzle, flight about 0.6 s at `Range` (`ProjectileSpeed`). The arc height reads only as travel from the top-down camera.
- explosion: on landing, `Damage` once on every robot within `Radius` (crit per robot), the same damage as a shot on barrels and black boxes; never the miner, no block broken, no camera shake ([[explosions]], task-596 Q7); the cartoon barrel explosion sized to `Radius`.
- charges: `MagazineSize` charges, recharged one at a time over `ReloadTime` each.
- stats: `WeaponStats.csv` row `Grenade`: `Damage`, `Radius`, `Range`, `MagazineSize` (charges), `ReloadTime` (Q1), `CritChance` and `CritDamage` as the burst rifle row, `ProjectileSpeed` from the Q1 flight time, `Pierce` 1 (unused), no aim assist. In-game name `DisplayName` "Grenade".
- upgradable_stats: damage, reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards); fire rate and piercing cards stay offered but have no effect (no card filter for this weapon); `Radius` is never upgraded.
- vfx_sfx: in flight the owner's Meshy grenade (rusty teal, longest side about 32 uu as the old sphere, task-606 Q1), tumbling a little chaotically: per throw a random axis and a random speed between 180 and 360 deg/s, the axis drifting smoothly, visual only (task-606 Q2); the barrel explosion look and sound; throw sound: open (no asset).
- look: not shown in the hand; 2D HUD and card icon supplied by the owner, [[placeholder-weapon-icons]].
- texts: card description "Throws a grenade that blasts every robot around where it lands."; card lore line `wpn_grenade` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[sys-weapons]] — the C++ classes `ARRGrenadeWeapon` and `ARRGrenadeShell`.
- [[bp-grenade]] — the Blueprints, the Meshy mesh and the tumble values.
- [[task-606-grenade-meshy-mesh]] — the task that gave it the owner mesh and the tumble.
- [[grenade-launcher]] — the auto weapon reusing its shell and explosion.
- [[explosions]] — radius and look rules of player explosions.
- [[task-598-grenade]] — the task that decided it.
