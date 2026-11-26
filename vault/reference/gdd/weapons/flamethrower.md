---
id: flamethrower
description: "Flamethrower: an auto weapon spraying a short flame cone toward the aim that damages every robot inside per tick, no burn; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Flamethrower

Decided in [[task-601-flamethrower]] (owner 2026-11-26: "Lance flamme" in the weapon list; defaults Q1 and Q2 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."); every value provisional, owner 2026-11-26.

- fire_mode: auto, sprays toward the aim; not a click weapon ([[weapons-index]]).
- cone (Q1): apex at the shown weapon's Muzzle (shot origin of [[burst-rifle]]), axis along the aim (no spread, no aim assist), reach `Range`, half opening `SpreadDeg`; a robot whose body touches the cone is inside; a robot behind a rock block is not hit (no shot over rock).
- tick: each auto-fire shot is one tick at `FireRate` ticks per second; every robot inside takes `Damage` once, crit rolled per robot per tick; no pierce limit; no projectile.
- magazine: one round per tick, `MagazineSize` ticks (owner default 40 = 5 s), then a reload of `ReloadTime`; no flame during the reload.
- no_burn: damage stops as soon as a robot leaves the cone (burn deferred, task-596 Q8).
- stats: `WeaponStats.csv` row `Flamethrower`: `Damage` per tick, `FireRate`, `BurstCount` 1, `MagazineSize`, `ReloadTime`, `Range`, `SpreadDeg` (the cone half angle), `CritChance` and `CritDamage` as the burst rifle row, `Pierce` 1 (unused), `ProjectileSpeed` 0 (unused), no aim assist, `Radius` 0. In-game name `DisplayName` "Flamethrower" (owner name "Lance-flammes").
- upgradable_stats: damage, fire rate (ticks per second), reload speed, crit chance, crit damage, magazine size (targeted and all-weapons cards); piercing has no effect.
- vfx_sfx (Q2): placeholder orange-yellow cartoon flame puffs filling the cone, yellow at the nozzle to orange to red at the end, to refine later; no muzzle flash; shot sound: open (no flame sound exists yet, the weapon is silent).
- look: not shown in the hand; 2D HUD and card icon, [[placeholder-weapon-icons]].
- texts: card description "Sprays a short cone of flame that scorches every robot in front of you."; card lore line `wpn_flamethrower` ([[text-content-events]]).
- reuse: the cone rule and the puff look are shared with the flame turret (task-602), [[sys-weapons]].
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[burst-rifle]] — the shot origin rules it reuses.
- [[sys-weapons]] — the C++ classes `ARRFlamethrower`, `RRFlameCone`, `URRFlameLookComponent`.
- [[bp-flamethrower]] — the Blueprint and the puff material.
- [[task-601-flamethrower]] — the task that decided it.
