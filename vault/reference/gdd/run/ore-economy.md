---
id: ore-economy
description: "Ore rules: carried ore secured only by extraction, lost on a missed shuttle, kept across levels, reset at run end, meta-progression deferred."
parent: run-index
kind: spec
status: approved
---
# Ore economy

- Ore drops from ore blocks, whatever destroyed them ([[ore-blocks]]), and from bonus chests ([[objective-bonus-chest]]). Ore pickups use the `PickupRadius` stat. Each ore chunk is worth `ChunkValue` of `OreTypes.csv` row `Duskite` (owner 2026-10-10, provisional).
- Ore carried during a level is secured only by a successful extraction. Missing the shuttle loses what the miner carries. This gives the risk window its stake.
- Ore lasts one run (owner 2026-10-28, provisional, [[task-340-ore-run-carry]]): secured ore is never reset between levels, so it can be saved across levels for a big purchase; all ore is reset to 0 when the run ends (lost, won, restart, New Run). The in-level HUD counter shows the run total (carried + secured). Every ore number on screen is the ore the player holds (owner 2026-10-30, [[task-391-final-screens-count-level-ore]]): HUD carried + secured, stats screen total, shop balance and run-won line the secured balance, purchases and rerolls subtracted; no screen shows ore collected since the run start.
- Two shops (owner 2026-10-17): the [[run-shop]] between levels spends collected ore on run-only purchases and its reroll; the level-up reroll is also paid in ore (owner 2026-10-26, [[xp-level-up]]); the meta shop gives upgrades for every run: the main menu Upgrades screen, paid in Aurelite (owner 2026-11-24, provisional, Meta-progression below; was deferred, currency open).
- Ore lost when a run fails: all of it, as at any run end (owner 2026-10-28, provisional; was open).
- Special ore is an objective resource, not currency ([[objective-variants]]).

## Meta-progression (owner 2026-11-24, provisional, [[task-593-meta-progression-save]])
- Aurelite (golden; called Riftstone, sapphire, until 2026-12-23, owner), on screen everywhere: a second ore, kept between runs in the save slot, spent only on the main menu Upgrades screen. It drops from its own 2 x 2 deposits in the rock, mined like Duskite, own `OreTypes.csv` row, about 20 Aurelite per level layout. Distinct from Duskite and from the rare ore objective. Look: [[color-code]].
- Run stock: Aurelite picked up during a run is a run stock, shown on the HUD under the Duskite. The run-lost recap shows "Aurelite kept: 26 of 32", the level-end screen the stock, the run-won screens the credited amount and its bonus. Run lost on any level (death, missed shuttle, pause menu Exit): 80 % of the run stock, rounded down, is added to the slot balance. Run won: the run stock x 1.2, rounded down. Closing the game during a run credits nothing.
- Upgrades, step per level: Luck +1 point, Max Health +10, Damage +2 %, Reload Speed +1 %, Mining Speed +1 %, Fire Rate +1 %, Pickup Radius +2 %, XP Gain +2 %, Critical Chance +1 point, Critical Damage +2 %, Starting Duskite +3, Move Speed +1 %. Level n gives n steps; the bonus adds like a level-up card of the same stat (weapon stats as global bonuses); Starting Duskite is the Duskite a run starts with. Magazine size and piercing have no meta upgrade.
- Max level 15 for each, cost of level n: 2 for level 1, then 5 x (n - 1) (2, 5, 10, 15, 20 ... 70); max levels and costs in a data table. Refund All gives back every Aurelite spent.
- Save: 3 slots per Windows user, outside the repository: Aurelite balance, upgrade levels, runs started, play time, last save date and time; written at slot creation, upgrade bought or refunded, run start, run end and game quit.

## Relations
- [[run-index]] — parent index.
- [[extraction]] — the moment ore is secured.
- [[wishlist]] — the meta shop.
- [[run-shop]] — the in-run shop paid in ore.
- [[xp-level-up]] — the level-up reroll paid in ore.
