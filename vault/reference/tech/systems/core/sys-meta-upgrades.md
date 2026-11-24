---
id: sys-meta-upgrades
description: "Meta upgrades as built: MetaUpgrades.csv, URRMetaUpgradeSubsystem buy and Refund All, bonuses given to every miner of a run, starting Duskite, rr.Meta commands."
parent: systems-core-index
kind: doc
---
# Meta upgrades

- responsibility: the 12 permanent upgrades bought with the Riftstone of the loaded save slot ([[ore-economy]] Meta-progression) and their bonuses in every run. Task-593-02 (2c6e8184).
- main_classes:
  - `FRRMetaUpgradeRow` (`Upgrades/RRMetaUpgradeRow.h`): `Stat` (ERRUpgradeStat name or `StartingDuskite`), `Target` (Player or AllWeapons), `Operation`, `StepValue`, `MaxLevel`, `FirstLevelCost`, `CostStep`, `DisplayStep`, `DisplaySuffix`, `DisplayName`, `Description`, `Icon`.
  - `URRMetaUpgradeSubsystem` (`Upgrades/RRMetaUpgradeSubsystem.h`, game instance) and `FRRMetaUpgradeInfo` (screen data: level, max, next cost, `bMaxed`, `bCanBuy`, `LevelText` n/max, current and next value texts, cost text, icon).
  - `URRUpgradeComponent::ApplyMetaCards` and `GetMetaCards` ([[sys-upgrades]]): applies the meta cards once per miner and keeps them out of the picked list; `ReplayGlobalUpgrades` replays the all-weapons meta cards on weapons acquired later.
  - `URRRunFlowSubsystem::GrantStartingOre`: Starting Duskite added to the secured ore, `OnOreChanged`.
  - `RRMetaUpgradeDebugCommands.cpp` (not shipping): `rr.Meta.List`, `rr.Meta.Buy <Id> [count]`, `rr.Meta.Refund`, `rr.Meta.Grant <n>` (Riftstone to the slot).
- entry_points: `GetUpgradeIds` (table order = tile order), `GetRow`, `GetUpgradeInfo`, `GetLevel`, `GetLevelCost(Row, Level)`, `GetBalance`, `GetSpent`, `Buy(Id)`, `RefundAll()`, `BuildMetaCards`, `GetStartingDuskite`, `ApplyToMiner(Miner, bRunStart)`, `OnMetaUpgradesChanged`.
- data: `Content/RogueRigs/Data/Tables/MetaUpgrades.csv` (12 rows; values only there): cost of level n = `FirstLevelCost` for 1, else `CostStep` x (n - 1); `MaxLevel` caps the purchase and the screen (no code change). Levels, balance and `RiftstoneSpent` live in the slot ([[sys-save]]). The `Icon` column names the existing stat icons (temporary look, [[wbp-upgrades]]).
- flow: `Buy` refuses without a slot, at max or when short; takes the cost, adds it to `RiftstoneSpent`, writes the slot. `RefundAll` gives back `RiftstoneSpent`, resets every level, writes the slot. `URRRunSubsystem::HandleMinerBeginPlay` calls `ApplyToMiner` on every new miner of a run: at the run start (with Starting Duskite) and on each later level before the snapshot replay (so replayed weapons get the global bonuses and restored health fits the raised max health); a level continued in the same world keeps its miner. Level n gives one card of value n x `StepValue`, added like a level-up card ([[sys-status-effects]]). The pause menu stats sum the meta cards with the all-weapons picks; player stats read the attributes.
- depends_on: [[sys-save]], [[sys-upgrades]], [[sys-run]].
- implements: [[ore-economy]] (Upgrades), [[player-stats]] (meta bonuses).
- gotchas: tests `RogueRigs.MetaUpgrades.BuyRefund` (costs and caps from the CSV row, refund, saved) and `RogueRigs.MetaUpgrades.ApplyToMiner` (Max Health 2 = +2 steps, Luck 3, Damage 3 on the rifle, stacking with a card, a weapon acquired later). Without a loaded slot (editor, PIE) no bonus applies.

## Relations
- [[systems-core-index]] — parent index.
- [[sys-save]] — where levels and balance are stored.
- [[sys-upgrades]] — the card application it reuses.
- [[wbp-upgrades]] — the screen that buys them.
- [[task-593-meta-progression-save]] — the task that built it.
