---
id: upgrades
description: "Level-up upgrade pool: targeted and global stat upgrades, player stats, weapon effect pools, fixed values, stacking arithmetic, milestone split."
parent: weapons-index
kind: spec
status: approved
---
# Upgrades

- Offered on each level-up and by every bonus chest: 3 cards, pick 1 ([[xp-level-up]], [[objective-bonus-chest]]).
- Upgrades are never removed during a run.

## Targets
- **Targeted:** one weapon. **Global:** all weapons, turret launcher included. At equal rarity, a targeted upgrade is stronger than a global one.
- **Player stats:** max health, move speed, pickup radius, XP gain, mining speed, luck ([[player-stats]]).

## Weapon stats
Damage, fire rate, reload speed, crit chance, crit damage, magazine size.

## Effects (always yellow rarity)
- Each effect belongs to specific weapons' pools: 4-direction fire (burst rifle). Piercing is no longer an effect but a weapon stat upgrade: blue, purple and yellow only (`UpgradeValues.csv` rows `Pierce_Blue`, `Pierce_Purple`, `Pierce_Yellow`, columns `GlobalValue` and `TargetedValue`, 0 = no card; owner 2026-10-05); never grey or green; global piercing cards purple +1 and yellow +2 only, targeted piercing cards blue +1, purple +2, yellow +3 (owner 2026-11-20, provisional; until then targeted and global gave the same whole number, confirmed by the owner after handover-2026-10-06).
- Draw weights (owner 2026-10-06 third test, provisional): draw weights per upgrade in `UpgradeValues.csv`, column `DrawWeight`, before rarity.
- New-weapon cards (owner 2026-10-06 third test, replaces the 30 % per slot rule below): only on levels 5, 10, 15…, which offer 1 weapon card, or 2 when at least 2 weapons remain to acquire; other levels offer none. Earlier rule (owner 2026-10-05): the miner starts with the burst rifle only; while fewer than 4 weapons are owned (3 exist in the prototype), each offer slot has a 30 % chance to be a "Nouvelle arme" card, at most one per offer (provisional). Taking few weapons lets the player focus upgrades. Click weapons (provisional, owner 2026-11-26, [[task-596-click-weapons-groundwork]]): no card of a click weapon is offered while the miner owns two click weapons; at most 4 weapons owned (unchanged). Upgrades beside a weapon card (owner 2026-11-21, provisional): in any offer that holds at least one new-weapon card, rerolls included, every upgrade card is blue or higher and its rarity is drawn with the miner's luck +7, so a new weapon competes with a good upgrade ([[rarities]]).
- 4-direction fire: the main shot stays on the aim; the 3 extra shots are weaker, to protect pillar P2. Milestone M2, like piercing.
- EMP, stuns machines: provisional, M3 if time allows.
- Ice, burn, other elements: deferred ([[wishlist]]).

## Values
- Fixed: an upgrade of a given stat, target and rarity always gives the same value in every run ([[rarities]]).
- Values per tier grey / green / blue / purple / yellow (owner 2026-11-14, provisional, [[task-553-card-values-drgs]], based on DRGS at luck 0; replace the 2026-10-05 values below): damage, fire rate, reload speed global 3 / 5 / 8 / 12 / 17 %, targeted 10 / 15 / 25 / 35 / 50 %, except targeted damage and targeted reload speed 10 / 15 / 25 / 40 / 60 % (owner 2026-11-20, provisional; purple was 35, yellow 50); crit chance global 3 / 6 / 9 / 12 / 15 points, targeted 5 / 9 / 14 / 18 / 23; crit damage global 5 / 10 / 15 / 20 / 30 %, targeted 8 / 15 / 23 / 30 / 45 %; move speed 3 / 5 / 8 / 12 / 16 % (owner 2026-11-20, provisional; was 2 / 4 / 6 / 9 / 12); max health +12 / +25 / +35 / +50 / +65 (base 100); pickup radius 15 / 25 / 35 / 45 / 60 %; XP gain 4 / 7 / 10 / 14 / 20 %; mining speed 5 / 8 / 11 / 15 / 20 %; luck none / 2 / 5 / 10 / 15, no grey luck card (owner 2026-11-20, provisional; was 1 / 2 / 3 / 4 / 5; LuckFactor 0.1 kept); piercing, a fixed whole number per tier, never a scaling formula (owner 2026-11-20: a fixed value scales less): global none / none / none / +1 / +2, targeted none / none / +1 / +2 / +3 (owner 2026-11-20, provisional; was 1 / 2 / 3 from blue for both). Mastery upgrades: later (owner 2026-11-20). The targeted value is no longer global × 1.5 on every row: each row gives the targeted value of this list.
- DRGS piercing (note 2026-11-20, source https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades): written as percentages, common / uncommon / rare / epic / legendary: one-weapon "Add Punch" (projectile weapons) - / - / 25 % / 50 % / -; tag mastery "High Caliber Rounds" (all [SPRAY] weapons, needs two of them) - / - / - / 50 % / 100 %, "Increases the amount of enemies your projectiles can pierce". The page gives no base and no formula (fraction, chance, rounding). Ours: whole robots added to the weapon `Pierce`, never a percentage.
- Global values per tier grey / green / blue / purple / yellow (provisional, owner 2026-10-05), about twice the previous ones, close to DRGS: one row per stat and tier in `UpgradeValues.csv` (`<Stat>_<Tier>`, column `GlobalValue`, with `Operation`: percentage stats, max health, crit chance, crit damage and luck). A targeted upgrade gives the global value times `TargetedMultiplier` of the same row.
- Only weapons the miner owns can be targeted.
- M1 scope (owner 2026-10-03): player stats and weapon stats damage, fire rate, reload speed, crit chance, crit damage; no magazine size and no effects.
- Stacking: percentage bonuses (`Operation` `MultiplyAdditive`) add together rather than multiply. Point bonuses (`Operation` `AddBase`) add to the base (crit damage base + bonus).
- Per-weapon-type upgrades: deferred ([[wishlist]]).

## Relations
- [[weapons-index]] — parent index.
- [[sys-upgrades]] — the value table and draw as built.
