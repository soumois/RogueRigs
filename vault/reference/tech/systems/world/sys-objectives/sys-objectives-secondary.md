---
id: sys-objectives-secondary
description: "Secondary objective as built: per-level draw, counter, luck reward card, HUD panel and the armored crate grid object. Open to change secondary objectives or crates."
parent: sys-objectives
kind: doc
---
# Objectives — secondary objective and armored crates

Built in [[task-557-armored-crates]] (rules: [[objective-variants]] "Secondary objective", owner 2026-11-14, provisional).

- data: `Content/RogueRigs/Data/Tables/SecondaryObjectives.csv`, row struct `FRRSecondaryObjectiveRow` (`Objectives/RRSecondaryObjectiveRow.h`): `Label`, `ItemCount`, `TargetCount`, `BarrelMaxDistance`, `MinItemSpacing` (placement spread, an implementation value, not an owner value), `DuskiteDrop`, `LuckReward`; row `ArmoredCrates`. Values live only in the CSV.
- `URRSecondaryObjectiveSubsystem` (world subsystem, game and PIE worlds, `Objectives/RRSecondaryObjectiveSubsystem.h`): `ERRSecondaryObjectiveType` None, ArmoredCrates. `GetBuiltTypes` (ArmoredCrates only until tasks 558 and 559), `DrawType(Level, Seed)` (lowbias32 hash of the run level and the grid `OreSeed`, deterministic), `GetRow`. `Begin(Type, ItemsPlaced)` resets the counter, target = min(`TargetCount`, items placed) (Warning when lowered), logs and fires `OnChanged(Type, Count, Target)`. `ReportItemDone(Type)` counts an item of the active type; at the target, once: `bCompleted`, the luck card (below), then `OnCompleted(Type, LuckReward)`. Items after the target still count; `GetCounterText` ("ARMORED CRATES 1/3") shows at most the target. Getters `GetType`, `IsActive`, `GetCount`, `GetTarget`, `GetItemsPlaced`, `IsCompleted`, `GetLabel`, `GetLuckReward`, `WasRewardGranted`. Never touches the alert bar; nothing at level end when unfinished.
- luck reward: a player stat card (Stat Luck, Tier Blue, Value `LuckReward`, AddBase, text "Luck", "+3") given through `URRUpgradeComponent::GrantRewardCard` (new): applied on the miner ASC, added to the picked cards (the run snapshot replays it on the next levels, so it lasts the run) and broadcast on `OnUpgradeApplied` (the run log counts it as a card), without closing a current offer. Miner = the player pawn, else the first `ARRMiner` of the world (test worlds have no controller).
- grid side (`Grid/RRArenaGridCrates.cpp`, [[sys-grid]]): new cell type `ERRCellType::ArmoredCrate` (block type, after Spawn, never in a layout file). `PlaceArmoredCrates` runs right after `BuildDeposits` (full and incremental builds): draws the type from the run level (1 outside a run) and `OreSeed`; for ArmoredCrates it lists every 2 x 2 square whose cells and one-cell ring are all plain Floor (never on the spawn, a barrel or a block, never closing a passage) with a barrel centre within `BarrelMaxDistance` of the square centre, orders them by a hash of the cell, `OreSeed` and the layout name, then takes `ItemCount` squares at least `MinItemSpacing` apart (then half, then no spacing). Crates: `FRRGridArmoredCrate` (MinCell, BarrelDistance, bOpened), `CellCrateId`. Log per build: crates placed, candidate spots, nearest barrel per crate.
- crate cells: collision only (`ArmoredCrateCollision`, rock cube, top `ArmoredCrateHeight` 100), no render instance (`ArmoredCrateInstances` template stays empty), visual slot 6 (7 slots). `ApplyTerrainDamage` refuses them; the drone never targets them (`IsDiggableCell`, used by the drone dig selection); shots only spark on them (`ApplyShotDamage` is barrels only). `DestroyCell` on a crate cell opens it only for an explosion source or the extractor (`BreaksDepositWhole`), else returns false. `OpenArmoredCrate`: the 4 cells become Floor through `DestroySingleCell` (OnCellDestroyed per cell; a crate cell drops nothing itself), `DuskiteDrop` ore pickups of value 1 shared over the 4 cells (at rest under the extractor), the actor's `Open`, log, `OnArmoredCrateOpened(CrateId, Source)`, then `ReportItemDone`. A crate opens once.
- display: `ARRArmoredCrate` (`Objectives/RRArmoredCrate.h`): Body static mesh (SM_ArmoredCrate default, no collision, no light shadow) and a blob shadow 134 uu. The grid spawns `ArmoredCrateClass` (default the C++ class; BP_ArmoredCrate in [[bp-arena-grid]]) at each crate centre at the end of the build in game worlds (`BeginArmoredCrates`, which also calls `Begin` on the subsystem) and destroys them on rebuild. `Open` (BlueprintNativeEvent) hides the actor, life span `DestroyDelay` 2 s.
- HUD: `URRSecondaryObjectiveWidget` (`UI/RRSecondaryObjectiveWidget.h`, a `URRHUDPanelWidget`): binds the subsystem at construct; `CounterText` / `CounterPanel` show the counter while active (collapsed otherwise); at completion `BannerText` = "ARMORED CRATES COMPLETE  +3 LUCK" and `BannerPanel` show for `BannerSeconds` 4. Hooks `OnCounterShown`, `OnBannerShown`. Blueprint: [[wbp-secondary-objective]].
- other touches: layout loader counts crate cells as file floor; run log type name `armored_crate`; debris colour `RRBlockColors::ArmoredCrate`.
- debug (not shipping, `Debug/RRArmoredCrateDebugCommands.cpp`): `rr.Crate.List`, `rr.Crate.Goto <id> [distance]`, `rr.Crate.Blast <id>` (lights the barrel nearest to the crate).
- tests: `RogueRigs.ArmoredCrate.Placement`, `.Opening`, `.Objective` ([[sys-automation-tests]]); measures below.

## Relations
- [[sys-objectives]] — parent hub.
- [[objective-variants]] — the rules built here.
- [[sys-grid]] — the grid the crates live in.
- [[sys-grid-deposits]] — the build step before the crate placement and the explosion-source rule.
- [[sys-upgrades]] — the reward card path.
- [[wbp-secondary-objective]] — the HUD panel Blueprint.
- [[bp-armored-crate]] — the crate Blueprint and its materials.
- [[armored-crate-asset]] — the crate mesh.
- [[task-557-armored-crates]] — the task that built it.
