---
id: sys-objectives-special-barrels
description: "Special barrels as built: explosive crate x2 on walkable open floor with free rings, placement rules, crate visual and fuse data, destruction count. Open to change them."
parent: sys-objectives
kind: doc
---
# Objectives — special barrels

Built in [[task-559-special-barrels]] (9157de5a, 02c79864, e89843e3; rules: [[objective-variants]] "Special barrels", owner 2026-11-14, provisional). The third secondary objective type of [[sys-objectives-secondary]].

- responsibility: turn `ItemCount` walkable layout floor cells per level (row `SpecialBarrels`) into special barrels drawn as the explosive crate, on open floor with free space around (task-578-07; before: half in walls, half buried in rock masses, task-559), and count every destruction on the level's secondary objective counter.
- main_classes: `ERRSecondaryObjectiveType::SpecialBarrels`; grid side in `Grid/RRArenaGridSpecialBarrels.cpp` (`FRRGridSpecialBarrel` Cell, bInWall, BurialDepth, bDestroyed; `CellSpecialBarrelId`; `SpecialBarrelMarkers`, one transient `UStaticMeshComponent` per barrel on `GridRoot`). No new cell type: a special barrel is an ordinary `Barrel` cell, so health, fuse, telegraph, chain and explosion are the barrel rules of [[sys-grid-barrels]].
- data: `SecondaryObjectives.csv` row `SpecialBarrels` (`Label`, `ItemCount`, `TargetCount`, `MinItemSpacing`, `LuckReward`, `FreeCells` = free rings of floor beyond the crate overhang, 2 provisional; `BurialDepth` 0, unused since task-578-07). Grid properties `SpecialBarrelMesh`, `SpecialBarrelScale`, `SpecialBarrelSpawnClearCells` (12) and the old `SpecialBarrelMarkerMesh` ([[bp-arena-grid]]).
- placement (task-578-07, owner 2026-11-21 "Il y a encore, des cas ou c'est dans le mur"): `PlaceSpecialBarrels` runs after `PlaceBlackBoxes` (full and incremental builds) when the drawn type is SpecialBarrels. A spot is a Floor cell whose square of `GetSpecialBarrelOverhangRings()` (rings the crate overhangs: 1 at scale 2) + `FreeCells` rings is all plain Floor (no rock, ore, barrel, item or void), more than `SpecialBarrelSpawnClearCells` from the spawn (arrival extractor). Walkable spots (path distance 0 from the spawn) first, sealed pockets as fallback; ordered by a hash of the cell, `OreSeed` and the layout; `MinItemSpacing` apart, then relaxed (`PlaceSpread`). `FRRGridSpecialBarrel.FreeCells` = free rings measured at placement. No rock is carved and no barrel is buried any more; the layout loader counts the cells as file floor.
- mesh (task-578, c0286013): with grid property `SpecialBarrelMesh` set (SM_SpecialBarrel, [[special-barrel-mesh]]), `GetBlockRenderTransform` collapses the special barrel's barrel instance (scale 0.001; collision instance unchanged), and the marker component draws SpecialBarrelMesh with `GetSpecialBarrelRenderTransform` (fit to one cell and BarrelHeight like the barrel, then times grid `SpecialBarrelScale`, 2 since task-578-06: owner 2026-11-21 "Tu peux le faire 2 fois plus gros, il faut qu'il ressorte", provisional; about 134 x 128 x 174 uu, centred on its cell, so it overhangs half a cell into each neighbour and, buried in a rock pit, its top rises above the rock top; its collision instance (`GetBarrelCollisionTransform`, width and top) and its blob shadow (`SpecialBarrelScale` cells wide) grow by the same factor; the grid cell, health, fuse and explosion are unchanged) instead of SpecialBarrelMarkerMesh; `WriteCellCustomData` also writes the fuse progress (BarrelFuseCustomDataIndex 4) to its custom primitive data, read by M_SpecialBarrel for the orange-white blink. The lamp slot blinks orange (owner 2026-11-21), not the white beacon of the other objective items.
- free space: see placement; the carving of rock around wall barrels (task-578-03/06) is gone.
- marker: `BuildSpecialBarrelMarkers` (end of `BuildInstances` and of the incremental build) gives each standing special barrel a marker component with the barrel's render transform (`GetBlockRenderTransform`), no collision, no shadow; the grid tick moves it with the barrel's dig or fuse shake (`UpdateSpecialBarrelMarker`), and it goes with the barrel. The beacon sits on a mast, light top about 165 uu, above the 153 uu rock top, so it shows from the game camera over wall notches and rock pits (owner 2026-11-14, "B : mât").
- entry_points: `GetSpecialBarrelId`, `GetSpecialBarrelCount`, `GetDestroyedSpecialBarrelCount`, `GetSpecialBarrel`, `GetSpecialBarrelMarker`. `DestroySingleCell` on a special barrel cell (once its fuse ended in its own explosion, or at once outside a game world, or under the extractor) calls `OnSpecialBarrelDestroyed`: marker removed, `bDestroyed`, log, then `ReportItemDone(SpecialBarrels)` for every source except `Extractor` (an implementation choice: the extractor removes a barrel without exploding). A lit fuse does not count until the barrel breaks.
- other touches: `ChooseSecondaryObjective` accepts 3 (`-RRSecondaryObjective=3`, `rr.SecondaryObjective.Force 3`); `BeginArmoredCrates` starts the objective with the special barrels placed; layout loader counts special barrel cells as file rock.
- debug (not shipping, `Debug/RRSpecialBarrelDebugCommands.cpp`): `rr.SpecialBarrel.List`, `rr.SpecialBarrel.Goto <id> [cells]` (nearest floor, then further out), `rr.SpecialBarrel.Blast <id>` (destroys it as a shot: fuse lit).
- measured (task-578-07): 16 of 16 on the 4 fixed layouts (free rings 2 to 5) and on the 24 generated levels of `RogueRigs.SecondaryObjective.Sample`, 0 touching rock (asserted in both tests); arena_m1_fine seed 1: 2431 walkable candidate spots. Seen in -game: Saved/Captures/t578_07scan/contact_sheet.png.
- gotchas: the crate collision overhangs half a cell into its neighbours, which are floor on the grid: robots may path into it and slide along. Unverified in -game: drone dig of a special barrel, kamikaze, extractor (tests only).

## Relations
- [[sys-objectives]] — parent hub.
- [[sys-objectives-secondary]] — the counter, reward and draw it extends.
- [[sys-grid-barrels]] — the barrel rules a special barrel keeps.
- [[objective-variants]] — the rules built here.
- [[barrel-asset]] — the barrel mesh and the marker mesh.
- [[bp-arena-grid]] — holds SpecialBarrelMarkerMesh.
- [[sys-automation-tests]] — the SpecialBarrel test family.
- [[task-559-special-barrels]] — the task that built it.
- [[special-barrel-mesh]] — the explosive crate mesh drawn since task-578.
- [[task-578-special-barrel-new-mesh]] — the task that changed the mesh and added the free space.
