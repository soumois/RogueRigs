---
id: sys-objectives-black-boxes
description: "Black boxes as built: BlackBox cells buried in rock, dug as one, freed by explosions, data chip counted on pickup. Open to change black boxes."
parent: sys-objectives
kind: doc
---
# Objectives — black boxes

Built in [[task-558-black-boxes]] (c6848eab, 21b43fb9; rules: [[objective-variants]] "Black boxes", owner 2026-11-14, provisional). The second secondary objective type of [[sys-objectives-secondary]].

- responsibility: place `ItemCount` Rig wrecks per level (row `BlackBoxes`, doubled in task-569) inside rock masses beside the paths, let the drone dig one out (or an explosion free it), pop its data chip and count the chip pickup on the level's secondary objective counter.
- main_classes: `ERRSecondaryObjectiveType::BlackBoxes`; `ERRCellType::BlackBox`; grid side in `Grid/RRArenaGridBlackBoxes.cpp` (`FRRGridBlackBox` MinCell, BurialDepth, bOpened; `CellBlackBoxId`; `BlackBoxInstances` empty render template, `BlackBoxCollision` rock-cube collision, visual slot 7 of 8); display `ARRBlackBox` (`Objectives/RRBlackBox.h`: Body = SM_BlackBoxWreck, no collision, no shadow; `Open` hides it, life span `DestroyDelay` 2 s).
- data: `SecondaryObjectives.csv` row `BlackBoxes` (`Label`, `ItemCount`, `TargetCount`, `MinItemSpacing`, `LuckReward`, new columns `ChipXP` and `BurialDepth`; the crate row has 0 there). Grid properties: `BlackBoxHealth` 2 dig-seconds (as `OreHealth`), `BlackBoxClass` (BP_BlackBox in [[bp-arena-grid]]), `BlackBoxChipClass` (C++ default BP_PickupXPBig), `BlackBoxChipHeight` 60.
- choice: `ChooseSecondaryObjective` (used by `PlaceArmoredCrates` for every build): the test field `ForcedSecondaryObjective`, else in non-shipping builds the command-line switch `-RRSecondaryObjective=<n>` or the console variable `rr.SecondaryObjective.Force` (1 crates, 2 black boxes; the variable only reaches later builds, a `-dpcvars` value arrives after the map grid is built), else `DrawType(level, OreSeed)` over both built types. `bPlaceArmoredCrates` off places neither type.
- placement: `PlaceBlackBoxes` runs right after `PlaceArmoredCrates` (full and incremental builds) when the type is BlackBoxes: every 2 x 2 square of plain layout Rock whose rings at distance 1 to `BurialDepth` are all rock-piece cells (rock or ore kinds); since task-569 the squares whose nearest floor walked from the spawn lies on ring `BurialDepth` + 1 (exactly `BurialDepth` cells of rock from a path) come first, the deeper ones or those by the void edge or a sealed pocket only as fallback ([[sys-objectives-secondary]] path rule); ordered by a hash of the cell, `OreSeed` and the layout name, `ItemCount` taken `MinItemSpacing` apart (then half, then none). The cells become BlackBox; the rock pieces around draw a 2 x 2 opening with the orange rim, the wreck's top shows above the 153 uu rock top. Log: placed, candidates, cells.
- entry_points: `GetBlackBoxId`, `GetBlackBoxCount`, `GetOpenedBlackBoxCount`, `GetBlackBox`, `GetBlackBoxCenter`, `GetBlackBoxActor`, `GetBlackBoxChipClass`. `GetDepositCells` returns the standing cells of a black box, so the drone digs the 4 as one (diggable, `IsDiggableCell` true). `DestroyCell` on a black box cell (dig at 0, barrel, kamikaze, extractor) calls `OpenBlackBox`: 4 cells to Floor through `DestroySingleCell` (no drop of their own), one chip through `URRPickupSubsystem::RequestObjectiveXPChip` (XP `ChipXP`, tagged `ARRPickup::SetSecondaryObjectiveItem(BlackBoxes)`, at rest under the extractor), actor `Open`, log. Shots do nothing. The count comes from `ARRPickup::Collect` (`ReportItemDone`), not from the opening.
- other touches: layout loader counts black box cells as file rock; run log name `black_box`; debris colour `RRBlockColors::BlackBox` (Rig teal); `BeginArmoredCrates` spawns the black box actors (`BeginBlackBoxes`) and starts the objective with the black boxes placed.
- debug (not shipping, `Debug/RRBlackBoxDebugCommands.cpp`): `rr.BlackBox.List`, `rr.BlackBox.Goto <id>` (floor at the end of the shortest straight way out), `rr.BlackBox.Reach <id>` (clears that 2-cell corridor and puts the miner against the wreck, so the drone digs it).
- measured after task-569: 8 per level on the sample of generated levels, each 4 cells from a walkable floor (3 of rock), none deeper; seen in -game at the game camera with the beacon (Saved/Captures/t569_02b). Before (seed 1, burial depth per black box): arena_m1_fine 4 / 3 / 3 / 7, arena_l2 3 / 6 / 6 / 5, arena_l3 3 / 4 / 5 / 4, arena_l4 3 / 3 / 5 / 3; 3972 candidate spots on arena_m1_fine. Dig 120 frames at 60 Hz (2 s). Seen in -game: Saved/Captures/t558_05.
- gotchas: `FRRGridBlackBox::BurialDepth` is the depth checked, capped at the row value (the test measures the full depth). Unverified in -game: freeing by explosion, the extractor case (tests only).

## Relations
- [[sys-objectives]] — parent hub.
- [[sys-objectives-secondary]] — the counter, reward and the crate type it extends.
- [[sys-grid-deposits]] — the dig-as-one rule it reuses.
- [[objective-variants]] — the rules built here.
- [[bp-black-box]] — the wreck Blueprint and materials.
- [[black-box-wreck-asset]] — the wreck mesh.
- [[task-558-black-boxes]] — the task that built it.
