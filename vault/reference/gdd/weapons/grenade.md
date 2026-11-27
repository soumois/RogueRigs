---
id: grenade
description: "Grenade: an auto weapon throwing one grenade on an arc toward the aimed spot every 2.5 s, exploding on every robot in its Radius; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Grenade

Decided in [[task-598-grenade]] (owner 2026-11-26: "Grenade", and "il faut rajouter la valeur \"Radius\" pour certaines armes ( pour les explosions grenade, lance grenade )"; defaults of Q1 and Q2 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."); every value provisional, owner 2026-11-26. Look and tumble: [[task-606-grenade-meshy-mesh]] (owner 2026-11-27: "Il faudra qu'elle rotate de maniére un peu chatotique lorsqu'elle est envoyée ( pas trop rapide non plus )", defaults "Tout par défaut"), provisional, owner 2026-11-27. Auto fire and new values: [[task-613-grenade-auto-weapon]] (owner 2026-11-27: "Grenade, fait la passer à 50, qu'à 1 munition, recharge 2.5 sec. Cela se lance automatiquement comme le lance grenade."), provisional, owner 2026-11-27.

- fire_mode: auto, thrown on its own toward the aim like the [[grenade-launcher]]; no longer a click weapon (was one from task-598 to task-613) ([[weapons-index]]).
- throw: aimed spot = the cursor point (gamepad: `Range` ahead along the aim), capped at `Range`; the first block on the line (rock, ore, barrel) stops it just in front, so no grenade passes over a rock block (Q2); an arc from the shown weapon's Muzzle, flight about 0.6 s at `Range` (`ProjectileSpeed`). The arc height reads only as travel from the top-down camera.
- explosion: on landing, `Damage` once on every robot within `Radius` (crit per robot), the same damage as a shot on barrels and black boxes; never the miner, no block broken, no camera shake ([[explosions]], task-596 Q7); the cartoon barrel explosion sized to `Radius`.
- magazine: `MagazineSize` grenades (owner value 1) thrown at `FireRate`, then a reload of `ReloadTime` (owner value 2.5 s), as the grenade launcher; no charges.
- aim_zone: shows the ground aim zone of lobbed weapons ([[aim-indicator]]).
- stats: `WeaponStats.csv` row `Grenade`: `Damage` (owner value 50, was 60), `Radius` 200, `Range` 900, `FireRate` 1, `MagazineSize` (owner value 1, was 3 charges), `ReloadTime` (owner value 2.5, was 4) (owner 2026-11-27; the others from task-598 Q1), `CritChance` and `CritDamage` as the burst rifle row, `ProjectileSpeed` from the Q1 flight time, `Pierce` 1 (unused), no aim assist. In-game name `DisplayName` "Grenade".
- upgradable_stats: damage, fire rate, reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards), as the grenade launcher; piercing has no effect; `Radius` is never upgraded (task-613 Q3).
- vfx_sfx: in flight the owner's Meshy grenade (rusty teal, longest side about 32 uu as the old sphere, task-606 Q1), tumbling a little chaotically: per throw a random axis and a random speed between 180 and 360 deg/s, the axis drifting smoothly, visual only (task-606 Q2); the barrel explosion look and sound; throw sound: open (no asset).
- look: not shown in the hand; 2D HUD and card icon supplied by the owner, [[placeholder-weapon-icons]].
- texts: card description "Throws a grenade on its own toward your aim; it blasts every robot around where it lands." (task-613 Q4; was "Throws a grenade that blasts every robot around where it lands."); card lore line `wpn_grenade` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[sys-weapons]] — the C++ classes `ARRGrenadeWeapon` and `ARRGrenadeShell`.
- [[bp-grenade]] — the Blueprints, the Meshy mesh and the tumble values.
- [[task-606-grenade-meshy-mesh]] — the task that gave it the owner mesh and the tumble.
- [[grenade-launcher]] — the auto weapon reusing its shell and explosion.
- [[explosions]] — radius and look rules of player explosions.
- [[task-598-grenade]] — the task that decided it.
