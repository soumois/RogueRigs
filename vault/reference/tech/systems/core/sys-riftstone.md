---
id: sys-riftstone
description: "Riftstone as built: OreTypes row and deposits, BP_PickupRiftstone, run stock, run end credit 80 % lost and x1.2 won, HUD and end lines, rr.Riftstone commands."
parent: systems-core-index
kind: doc
---
# Riftstone

- responsibility: the meta ore of [[ore-economy]] Meta-progression in a run: its deposits, its pickup, the run stock and the credit to the save slot at the run end. Task-593-03 (c50b6dd9), screens task-593-08.
- main_classes:
  - `FRROreTypeRow` columns `PickupClass` and `DepositMaterial` (new, empty = grid defaults); `FRRGridDeposit::PickupClass` and `CrystalMaterial`, filled by `ARRArenaGrid::ApplyOreTypeToDeposit`. `BuildDepositCrystals` batches deposit crystals per (mesh variant, material), so Riftstone draws on the Duskite meshes with its own material. `SpawnPickups` takes the deposit's pickup class.
  - `ARRPickup::bRiftstone` (`IsRiftstone`): an Ore pickup of that class adds its `OreValue` to the run stock (`URRRunFlowSubsystem::AddRiftstone`) instead of the carried Duskite, without a Duskite number. Set on `BP_PickupRiftstone` (child of BP_PickupOre, override materials `MI_RiftstoneChunk_Bright`, `MI_RiftstoneChunk_Dark`).
  - `URROreBankSubsystem` `RiftstoneRunStock` (`AddRiftstone`, `ResetRiftstone` in `URRRunSubsystem::ResetRun`); `URRRunFlowSubsystem::GetRiftstoneRunStock`, `OnRiftstoneChanged`, `CreditRiftstoneAtRunEnd(bRunWon, Reason)`, `ComputeRiftstoneCredit`, `GetLastRiftstoneCredit`.
  - Screens: `URRHUDWidget::HandleRiftstoneChanged` (text `RiftstoneText`, [[wbp-ore-counter]]) and `ShowRiftstoneEarned` (text `EndRiftstoneText`, [[wbp-alert-objectives]]); `FRRRunLostRecap::RiftstoneKept` and `URRRunLostWidget::ShowRunLost` (text `RiftstoneKeptText`, [[wbp-run-lost]]).
  - `Debug/RRRiftstoneDebugCommands.cpp` (not shipping): `rr.Riftstone.Goto [n] [cells]`, `rr.Riftstone.Dig [n]`, `rr.Riftstone.Grant <n>`.
- data: `OreTypes.csv` row `Riftstone` (cell type Ore, 5 single 2 x 2 deposits, chunk value 1: 20 per layout, values only there); credit factors `URRRunSettings::RiftstoneKeptOnLoss` 0.8 and `RiftstoneWonMultiplier` 1.2 (`[/Script/RogueRigs.RRRunSettings]`). Look (task-594-06): sapphire per [[color-code]], `MI_RiftstoneDeposit_Crystal` (from M_DepositCrystalGlow) named in the `DepositMaterial` column, chunks `MI_RiftstoneChunk_Bright` and `_Dark` (from M_XPNutGlow); the `_Temp` instances were renamed. HUD and Upgrades icon T_Meta_Icon_Riftstone ([[meta-progression-ui-assets]]). Verified -game 1920 x 1080: deposit, chunks beside Duskite chunks and HUD icon (`Saved/Captures/T594_L_pick/l1_00.png`).
- flow: credit once per run, before the screen shows it: run lost on death or missed shuttle (`URRRunLostSubsystem::ShowRunLost`), pause menu Exit (`URRRunFlowSubsystem::ReturnToMainMenu` with a run in progress), run won (`ShowRunWonEndScreen`); floor(factor x stock) is passed to `URRSaveSubsystem::RecordRunEnd` ([[sys-save]]). Closing the game mid-run credits nothing.
- depends_on: [[sys-save]], [[sys-objectives-run-flow]], [[sys-objectives-ore-counter]].
- implements: [[ore-economy]] (Riftstone, run stock), [[ore-blocks]] (one more ore type row).
- gotchas: tests `RogueRigs.Riftstone.Placement` (20 per layout on the 4 run layouts, own pickup class and material) and `RogueRigs.Riftstone.PickupAndCredit`; `RogueRigs.Ore.Placement` counts Duskite deposits only, and the material check of `RogueRigs.Dig.RockDamageData` skips deposits with their own material. Riftstone deposits are Ore cells: whatever counts Ore cells (console marks, chest drops by type) counts them too. Verified -game: deposit in view, HUD 4 after a dig, kept 3 of 4, earned 12 of 10.

## Relations
- [[systems-core-index]] — parent index.
- [[sys-save]] — receives the credit.
- [[sys-objectives-ore-counter]] — the Duskite counter it sits beside.
- [[task-593-meta-progression-save]] — the task that built it.
