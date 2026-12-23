---
id: sys-aurelite
description: "Aurelite as built: OreTypes row and deposits, BP_PickupAurelite, run stock, run end credit 80 % lost and x1.2 won, HUD and end lines, rr.Aurelite commands."
parent: systems-core-index
kind: doc
---
# Aurelite

- name: Riftstone (sapphire) until 2026-12-23, then the golden Aurelite of the trial (owner). Code, assets and texts are renamed; only the two save properties keep the old name ([[sys-save]]).
- responsibility: the meta ore of [[ore-economy]] Meta-progression in a run: its deposits, its pickup, the run stock and the credit to the save slot at the run end. Task-593-03 (c50b6dd9), screens task-593-08.
- main_classes:
  - `FRROreTypeRow` columns `PickupClass` and `DepositMaterial` (new, empty = grid defaults); `FRRGridDeposit::PickupClass` and `CrystalMaterial`, filled by `ARRArenaGrid::ApplyOreTypeToDeposit`. `BuildDepositCrystals` batches deposit crystals per (mesh variant, material), so Aurelite draws on the Duskite meshes with its own material. `SpawnPickups` takes the deposit's pickup class.
  - `ARRPickup::bAurelite` (`IsAurelite`): an Ore pickup of that class adds its `OreValue` to the run stock (`URRRunFlowSubsystem::AddAurelite`) instead of the carried Duskite, with an amber "+N" (`URRDamageNumberSubsystem::AddAurelite`, `AureliteColor`). Set on `BP_PickupAurelite` ([[bp-pickup-aurelite]]).
  - `URROreBankSubsystem` `AureliteRunStock` (`AddAurelite`, `ResetAurelite` in `URRRunSubsystem::ResetRun`); `URRRunFlowSubsystem::GetAureliteRunStock`, `OnAureliteChanged`, `CreditAureliteAtRunEnd(bRunWon, Reason)`, `ComputeAureliteCredit`, `GetLastAureliteCredit`.
  - Screens: `URRHUDWidget::HandleAureliteChanged` (text `AureliteText`, [[wbp-ore-counter]]) and `ShowAureliteEarned` (text `EndAureliteText`, [[wbp-alert-objectives]]); `FRRRunLostRecap::AureliteText` ("26 of 32", text `AureliteValue`, [[wbp-run-lost]]); `FRRIntermissionRecap::RunAurelite` and `AureliteCredit` (text `AureliteValue`, [[wbp-intermission]]; on a won run the credit is shown there before the run-won screen records it).
  - `Debug/RRAureliteDebugCommands.cpp` (not shipping): `rr.Aurelite.Goto [n] [cells]`, `rr.Aurelite.Dig [n]`, `rr.Aurelite.Grant <n>`.
- data: `OreTypes.csv` row `Aurelite` (cell type Ore, 5 single 2 x 2 deposits, chunk value 1: 20 per layout, values only there); credit factors `URRRunSettings::AureliteKeptOnLoss` 0.8 and `AureliteWonMultiplier` 1.2 (`[/Script/RogueRigs.RRRunSettings]`). Look: golden amber ([[color-code]], [[bp-pickup-aurelite]]). `ARRArenaGrid::BuildDeposits` places the ores with their own pickup class last, so the Duskite of a layout never depends on this row or its name.
- flow: credit once per run, before the screen shows it: run lost on death or missed shuttle (`URRRunLostSubsystem::ShowRunLost`), pause menu Exit (`URRRunFlowSubsystem::ReturnToMainMenu` with a run in progress), run won (`ShowRunWonEndScreen`); floor(factor x stock) is passed to `URRSaveSubsystem::RecordRunEnd` ([[sys-save]]). Closing the game mid-run credits nothing.
- depends_on: [[sys-save]], [[sys-objectives-run-flow]], [[sys-objectives-ore-counter]].
- implements: [[ore-economy]] (Aurelite, run stock), [[ore-blocks]] (one more ore type row).
- gotchas: tests `RogueRigs.Aurelite.Placement` (20 per layout on the 4 run layouts, own pickup class and material) and `RogueRigs.Aurelite.PickupAndCredit`; `RogueRigs.Ore.Placement` counts Duskite deposits only, and the material check of `RogueRigs.Dig.RockDamageData` skips deposits with their own material. Aurelite deposits are Ore cells: whatever counts Ore cells (console marks, chest drops by type) counts them too. Verified -game: deposit in view, HUD 4 after a dig, kept 3 of 4, earned 12 of 10.

## Relations
- [[systems-core-index]] — parent index.
- [[sys-save]] — receives the credit.
- [[bp-pickup-aurelite]] — the pickup and its assets.
- [[sys-objectives-ore-counter]] — the Duskite counter it sits beside.
- [[task-593-meta-progression-save]] — the task that built it.
