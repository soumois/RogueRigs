---
id: sys-objectives-black-boxes
description: "Black boxes as built: Rig pods on open floor with 150 health, shot and explosion damage, hit feedback, break-apart, count and chip. Open to change black boxes."
parent: sys-objectives
kind: doc
---
# Objectives — black boxes

Built in [[task-558-black-boxes]], rules replaced in [[task-577-black-box-shootable]] (c28d81e1, 43753881, 7734fe2c; rules: [[objective-variants]] "Black boxes", owner 2026-11-20, provisional). The second secondary objective type of [[sys-objectives-secondary]].

- responsibility: place `ItemCount` Rig pods per level on open floor, let shots and explosions wear their health down, show each hit, break them apart at 0, count the destruction and pop the data chip as a reward.
- main_classes: `ERRSecondaryObjectiveType::BlackBoxes`; `ERRCellType::BlackBox`; grid side in `Grid/RRArenaGridBlackBoxes.cpp` (`FRRGridBlackBox` MinCell, FreeCells, Health, MaxHealth, bOpened; `CellBlackBoxId`; `BlackBoxCollision` collision only, visual slot 7); display `ARRBlackBox` (`Objectives/RRBlackBox.h`: Body = SM_BlackBoxPod, HealthBar = screen-space `UWidgetComponent` with `URRWorldHealthBarWidget` (`UI/`, painted natively, no asset)).
- data: `SecondaryObjectives.csv` row `BlackBoxes`: `Health` 150, `FreeCells` 3, `ChipXP` 8, `BurialDepth` 0 (no longer used by black boxes). Grid: `BlackBoxHeight` 90 (collision top), `BlackBoxSpawnClearCells` 12, `BlackBoxDebrisPerCell` 8, `BlackBoxDamageNumberHeight` 130, `BlackBoxChipHeight` 60, `BlackBoxClass`, `BlackBoxChipClass` (BP_PickupXPBig). Actor: `FlashSeconds` 0.06, `FlashStrength` 1.5, `FlashColorParameter` EmissiveColor, `FlashStrengthParameter` EmissiveStrength, `HealthBarHeight` 105, `HealthBarSize` 72 x 10, `DestroyDelay` 2.
- placement: `PlaceBlackBoxes` after `PlaceArmoredCrates`: 2 x 2 squares of plain layout floor whose rings 1 to `FreeCells` are all floor, more than `BlackBoxSpawnClearCells` from the spawn (the arrival extractor clears 16 x 12 + 2 around it), walkable from the spawn first ([[sys-objectives-secondary]] path rule), hashed order, `MinItemSpacing` apart (then half, then none). The free rings are measured (up to 12) into `FreeCells`. Layout loader counts the cells as file floor. Owner 2026-11-21 asked for "au moins 2 dalles de vide": kept at 3 cells (67 uu each); the floor texture flagstones (about 350 uu) are decorative.
- damage: `ApplyShotDamage` on a black box cell (projectile path, bDamagesTerrain shots) and `DamageBlackBoxesInRadius` (called by `URRExplosionSubsystem::Explode` with the row Damage, a cell centre in the 2D radius) go to `DamageBlackBox`: health down, a damage number at the centre + 130 (`URRDamageNumberSubsystem::AddHit`), `ARRBlackBox::NotifyDamaged` (white emissive flash on every Body slot, health bar shown with health / max). Explosions never destroy its cells through the terrain pass. The drone does not dig it (`IsDiggableCell` false, `ApplyTerrainDamage` refuses it).
- destruction: at 0, `DestroyBlackBox`: 4 cells to floor, Rig teal debris through `URRExplosionSubsystem::PlayBlockDebris` (32 particles, no damage), `ARRBlackBox::Break` hides it, one uncounted big XP chip (`ChipXP`), `ReportItemDone(BlackBoxes)` at once. The extractor (`DestroyCell` source Extractor) removes it without counting, chip at rest.
- debug (not shipping, `Debug/RRBlackBoxDebugCommands.cpp`): `rr.BlackBox.List` (health, destroyed), `rr.BlackBox.Goto <id> [cells=3] [side 0..3]` (miner on the floor beside it, facing it), `rr.BlackBox.Damage <id> [amount=25]`.
- tests: `RogueRigs.BlackBox` Placement (4 layouts: 8 each, free rings, reachable, clear of the spawn), Shots, Explosion; `RogueRigs.SecondaryObjective` sample (24 generated levels, 8 of 8).
- measured: rifle 10 per shot, about 4 s of fire; seen in -game `Saved/Captures/t577_06` (owner sheet `owner_sheet.png`), beacon blink `Saved/Captures/t577_05e/zoom.png`.
- gotchas: the hit flash needs `EmissiveColor` and `EmissiveStrength` on the slot materials (M_BlackBoxPod has them); a slot without them does not flash. Unverified in -game: a barrel or kamikaze blast on a box (tests only).

## Relations
- [[sys-objectives]] — parent hub.
- [[sys-objectives-secondary]] — the counter, reward and the crate type it extends.
- [[objective-variants]] — the rules built here.
- [[bp-black-box]] — the Blueprint and its materials.
- [[black-box-mesh]] — the owner's pod mesh.
- [[black-box-wreck-asset]] — the previous wreck mesh.
- [[task-558-black-boxes]] — the task that first built it.
- [[task-577-black-box-shootable]] — the task that made it shootable.
