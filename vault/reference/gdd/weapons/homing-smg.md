---
id: homing-smg
description: "Homing SMG: an auto weapon that locks the 5 nearest robots for 3 s, then empties 15 homing rounds in one staggered salvo; values provisional."
parent: weapons-index
kind: spec
status: provisional
---
# Homing SMG

Decided in [[task-600-homing-smg]] (owner 2026-11-26: "Mitrailette auto guidée ( 15 balles, cible les 5 cibles les plus proches et vide son chargeur en un seul coup ( il faut 3 secondes pour ajuster les cibles et elles se font en décalage, si elle meurt une autre cible et prise, si l'ordre change ( un robot qui devient plus près, on ne change pas la visée ))", defaults Q1 and Q2 accepted: "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut"); every value provisional, owner 2026-11-26.

- fire_mode: auto, ignores the aim; not a click weapon ([[weapons-index]]).
- cycle (Q1): the lock is the reload (`ReloadTime`, so reload-speed upgrades shorten it); the weapon starts with a lock; after the salvo the next lock starts.
- lock: up to 5 nearest living robots within `Range` of the miner with no rock block between; frozen at the lock end (a robot coming closer later does not change it). With no robot in range the lock starts over: no salvo.
- salvo: the whole magazine (owner value 15), one bullet every 1 / `FireRate` s (Q2: 0.06 s, about 0.9 s), shared round-robin over the locked robots (3 each with 5), each bullet homing on its robot and stopped by rock.
- retarget: when a locked robot dies, its remaining bullets go to the nearest robot not locked, else the nearest living robot.
- no_overkill (provisional, owner 2026-11-27, [[task-615-homing-smg-no-overkill]], "Homing SMG ne doit pas tirer sur un robot si on sait qu'un autre verrouillage va tuer le robot ( pas d'overkill )."): before each bullet, a robot is doomed when the damage already committed to it (its SMG bullets in flight, at the bullet's non-crit damage with upgrades) reaches its remaining health (shield included); a doomed robot gets no bullet: the bullet goes to the next locked robot in the round-robin that is not doomed; when every target is doomed, the salvo ends early (the remaining bullets are not fired; the next lock starts as after a full salvo). A bullet lost on rock or at the end of its lifetime frees its commitment. Only the SMG's own bullets count, not other weapons. Retarget on death still applies to robots killed by other sources, with the same doomed check (Q1).
- stats: `WeaponStats.csv` row `HomingSmg`: `Damage` per bullet, `FireRate`, `BurstCount` 1, `MagazineSize` (owner value 15), `ReloadTime` (owner value 3, the lock), `Range`, `ProjectileSpeed`, `Pierce`, `CritChance` and `CritDamage` as the burst rifle row, no aim assist. In-game name `DisplayName` "Homing SMG" (owner name "Mitraillette auto-guidée").
- not_in_csv: 5 locked robots (`ARRHomingSmg` `MaxLockTargets`); homing turn 540 deg/s (`URRHomingMovementComponent` `TurnRateDeg`, executor default for "homing strong enough to hit a walking robot"); bullet lifetime 1.5 x `Range` / `ProjectileSpeed`.
- upgradable_stats: damage, fire rate (stagger), reload speed (lock time), crit chance, crit damage, magazine size, piercing (targeted and all-weapons cards).
- vfx_sfx: small player-green bullets ([[color-code]]) with a short trail; a teal ring under each locked robot (player-side colour); shot sound and muzzle flash as the other miner weapons.
- look: not shown in the hand; 2D HUD and card icon, [[placeholder-weapon-icons]].
- texts: card description "Locks onto the five nearest robots, then empties its magazine in one homing salvo."; card lore line `wpn_homing_smg` ([[text-content-events]]).
- milestone: M2

## Relations
- [[weapons-index]] — parent index.
- [[burst-rifle]] — the shot origin rules it reuses.
- [[sys-weapons]] — the C++ class `ARRHomingSmg`.
- [[bp-homing-smg]] — the Blueprints, bullet and lock marker look.
- [[task-600-homing-smg]] — the task that decided it.
