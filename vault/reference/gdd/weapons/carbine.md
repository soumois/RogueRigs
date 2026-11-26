---
id: carbine
description: "Carbine: an auto weapon firing slow, heavy single bullets toward the aim, 5-round magazine, each bullet piercing 10 robots; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Carbine

Decided in [[task-599-carbine]] (owner 2026-11-26: "Carabine (lent/5 balles, beaucoup de dégat, 10 de perforation)", defaults accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut"); every value provisional, owner 2026-11-26.

- fire_mode: auto toward the aim, one bullet per shot at a slow rate; not a click weapon ([[weapons-index]]).
- projectile: one bullet per shot, no spread, leaving the shown burst rifle Muzzle like every other miner weapon ([[burst-rifle]] shot origin rules); each bullet pierces up to `Pierce` robots (owner value 10) and stops on the first rock block.
- effect_on_hit: high damage per bullet; each robot hit rolls its own crit.
- blocked_by_rock: yes
- stats: `WeaponStats.csv` row `Carbine`: `Damage`, `FireRate` (shots per second), `BurstCount` 1, `MagazineSize` (owner value 5), `ReloadTime`, `Range`, `ProjectileSpeed`, `SpreadDeg`, `CritChance`, `CritDamage`, `Pierce` (owner value 10), aim assist columns as the burst rifle row. In-game name `DisplayName` "Carbine" (owner name "Carabine").
- upgradable_stats: damage, fire rate, reload speed, crit chance, crit damage, magazine size, piercing (targeted and all-weapons cards, as the burst rifle).
- vfx_sfx: the player laser green ([[color-code]]) in a longer, wider, brighter tracer than the burst rifle bullet; green impact burst; shot sound and muzzle flash as the other miner weapons (sound row `Shot.Carbine` open).
- look: not shown in the hand (only the burst rifle is); 2D HUD and card icon, [[placeholder-weapon-icons]].
- texts: card description "Slow heavy rounds that punch through a whole line of robots."; card lore line `wpn_carbine` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[burst-rifle]] — the shot origin and pierce rules it reuses.
- [[sys-weapons]] — the C++ class `ARRCarbine`.
- [[bp-carbine]] — the Blueprints and tracer look.
- [[task-599-carbine]] — the task that decided it.
