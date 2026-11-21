---
id: sys-objectives-special-barrels
description: "Special barrels as built: Barrel cells made from rock in walls and rock masses, mast beacon marker, destruction count. Open to change them."
parent: sys-objectives
kind: doc
---
# Objectives — special barrels

Built in [[task-559-special-barrels]] (9157de5a, 02c79864, e89843e3; rules: [[objective-variants]] "Special barrels", owner 2026-11-14, provisional). The third secondary objective type of [[sys-objectives-secondary]].

- responsibility: turn `ItemCount` layout rock cells per level (row `SpecialBarrels`, doubled in task-569) into marked barrels, half in walls along paths and half inside rock masses, draw their band and beacon, and count every destruction on the level's secondary objective counter.
- main_classes: `ERRSecondaryObjectiveType::SpecialBarrels`; grid side in `Grid/RRArenaGridSpecialBarrels.cpp` (`FRRGridSpecialBarrel` Cell, bInWall, BurialDepth, bDestroyed; `CellSpecialBarrelId`; `SpecialBarrelMarkers`, one transient `UStaticMeshComponent` per barrel on `GridRoot`). No new cell type: a special barrel is an ordinary `Barrel` cell, so health, fuse, telegraph, chain and explosion are the barrel rules of [[sys-grid-barrels]].
- data: `SecondaryObjectives.csv` row `SpecialBarrels` (`Label`, `ItemCount`, `TargetCount`, `MinItemSpacing`, `LuckReward`; `BurialDepth` = rock rings around a rock-mass barrel). Grid property `SpecialBarrelMarkerMesh` (SM_SpecialBarrelMarker in [[bp-arena-grid]], [[barrel-asset]]).
- placement: `PlaceSpecialBarrels` runs after `PlaceBlackBoxes` (full and incremental builds) when the drawn type is SpecialBarrels. Wall spots: plain layout Rock with a Floor cell on one side and a rock-piece cell on the opposite side, no barrel in its 8 neighbours. Rock spots: plain Rock with `BurialDepth` rings of rock-piece cells around (checked depth capped at the row value). Each list is ordered by a hash of the cell, `OreSeed` and the layout name; `(ItemCount + 1) / 2` are taken from the walls, the rest from the rock masses, then walls again if short, `MinItemSpacing` apart (then half, then none). Since task-569 a wall spot must touch floor walked from the spawn and a rock spot lie exactly `BurialDepth` cells of rock from it (nearest walkable floor on ring `BurialDepth` + 1); other wall then rock spots are fallbacks taken last ([[sys-objectives-secondary]] path rule). Log: placed, wall and rock counts, candidates, cells.
- mesh (task-578, c0286013): with grid property `SpecialBarrelMesh` set (SM_SpecialBarrel, [[special-barrel-mesh]]), `GetBlockRenderTransform` collapses the special barrel's barrel instance (scale 0.001; collision instance unchanged), and the marker component draws SpecialBarrelMesh with `GetSpecialBarrelRenderTransform` (fit to one cell and BarrelHeight like the barrel, about 67 x 64 x 87 uu) instead of SpecialBarrelMarkerMesh; `WriteCellCustomData` also writes the fuse progress (BarrelFuseCustomDataIndex 4) to its custom primitive data, read by M_SpecialBarrel for the orange-white blink. The lamp slot blinks orange (owner 2026-11-21), not the white beacon of the other objective items.
- free space (task-578, owner 2026-11-21 "un peu d'espace autour des barils spéciaux"): `SecondaryObjectives.csv` row `SpecialBarrels` column `FreeCells` (provisional): at placement each wall barrel turns the plain layout Rock within that many rings to Floor (ore, deposits and barrels kept), counted in `ClearedCells` and `SpecialBarrelClearedCells` (`IsSpecialBarrelClearedCell`, which the layout loader counts as file rock); rock-mass barrels are not cleared (a pocket would be a sealed floor area).
- marker: `BuildSpecialBarrelMarkers` (end of `BuildInstances` and of the incremental build) gives each standing special barrel a marker component with the barrel's render transform (`GetBlockRenderTransform`), no collision, no shadow; the grid tick moves it with the barrel's dig or fuse shake (`UpdateSpecialBarrelMarker`), and it goes with the barrel. The beacon sits on a mast, light top about 165 uu, above the 153 uu rock top, so it shows from the game camera over wall notches and rock pits (owner 2026-11-14, "B : mât").
- entry_points: `GetSpecialBarrelId`, `GetSpecialBarrelCount`, `GetDestroyedSpecialBarrelCount`, `GetSpecialBarrel`, `GetSpecialBarrelMarker`. `DestroySingleCell` on a special barrel cell (once its fuse ended in its own explosion, or at once outside a game world, or under the extractor) calls `OnSpecialBarrelDestroyed`: marker removed, `bDestroyed`, log, then `ReportItemDone(SpecialBarrels)` for every source except `Extractor` (an implementation choice: the extractor removes a barrel without exploding). A lit fuse does not count until the barrel breaks.
- other touches: `ChooseSecondaryObjective` accepts 3 (`-RRSecondaryObjective=3`, `rr.SecondaryObjective.Force 3`); `BeginArmoredCrates` starts the objective with the special barrels placed; layout loader counts special barrel cells as file rock.
- debug (not shipping, `Debug/RRSpecialBarrelDebugCommands.cpp`): `rr.SpecialBarrel.List`, `rr.SpecialBarrel.Goto <id> [cells]` (nearest floor, then further out), `rr.SpecialBarrel.Blast <id>` (destroys it as a shot: fuse lit).
- measured after task-569: 16 per level on the sample of generated levels, wall barrels 1 cell and rock barrels 3 cells from a walkable floor, none deeper. Before (seed 1): arena_m1_fine, arena_l2, arena_l3, arena_l4: 8 each, 4 in walls and 4 in rock at depth 2; 3020 to 3691 wall and 8158 to 9547 rock candidate spots. Seen in -game: Saved/Captures/t559_04 (band, beacon, counter 0/6 to 1/6), t559_02c (mast beacon at the game camera).
- gotchas: a rock-mass barrel cannot be shot (shots stop on blocks): the drone digs to it or an explosion lights it. Unverified in -game: drone dig, kamikaze, extractor (tests only).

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
