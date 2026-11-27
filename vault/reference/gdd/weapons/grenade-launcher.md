---
id: grenade-launcher
description: "Grenade launcher: an auto weapon lobbing the grenade toward the aimed spot every 2 s, smaller damage and radius than the grenade; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Grenade launcher

Decided in [[task-603-grenade-launcher]] (owner 2026-11-26: "Lance grenade ( un peu moins puissant que la grenade, mais se tire auto )"; defaults of Q1 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."); every value provisional, owner 2026-11-26.

- fire_mode: auto, fires on its own; not a click weapon ([[weapons-index]]).
- throw: each auto-fire shot lobs one grenade with the throw rules of the grenade ([[task-598-grenade]]): aimed spot = the cursor point (gamepad: `Range` ahead along the aim), capped at `Range`; the first block on the line stops it just in front (no shot over rock); an arc from the shown weapon's Muzzle at `ProjectileSpeed`.
- explosion: on landing, `Damage` once on every robot within `Radius` (crit per robot), the same damage as a shot on barrels and black boxes; never the miner, no block broken; the grenade's cartoon explosion sized to `Radius`.
- aim_zone: shows the ground aim zone of lobbed weapons ([[aim-indicator]], [[task-614-lob-ground-aim-zone]]); its values are unchanged by task-613 (Q5).
- magazine: one grenade per round, `MagazineSize` grenades at `FireRate`, then a reload of `ReloadTime`.
- stats: `WeaponStats.csv` row `GrenadeLauncher`: `Damage`, `Radius`, `Range`, `FireRate`, `MagazineSize`, `ReloadTime` (Q1; damage and radius below the grenade row `Grenade`), `CritChance` and `CritDamage` as the burst rifle row, `ProjectileSpeed` as the grenade (not in Q1, provisional), `Pierce` 1 (unused), no aim assist. In-game name `DisplayName` "Grenade launcher" (owner name "Lance-grenades").
- upgradable_stats: damage, fire rate, reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards); piercing has no effect; `Radius` is never upgraded.
- vfx_sfx: placeholder: the old grenade sphere tinted player-side white, without tumble; it did not take the grenade's Meshy mesh (task-606 Q3, provisional, owner 2026-11-27); no muzzle flash; shot sound: open (no asset).
- look: not shown in the hand; 2D HUD and card icon, [[placeholder-weapon-icons]].
- texts: card description "Lobs grenades on its own toward your aim; each one blasts the robots where it lands."; card lore line `wpn_grenade_launcher` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[task-598-grenade]] — the grenade whose shell and explosion it reuses.
- [[sys-weapons]] — the C++ class `ARRGrenadeLauncher` and the shared throw `RRGrenadeThrow`.
- [[bp-grenade-launcher]] — the Blueprints and the tinted placeholder.
- [[task-603-grenade-launcher]] — the task that decided it.
