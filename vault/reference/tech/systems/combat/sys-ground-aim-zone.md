---
id: sys-ground-aim-zone
description: "Ground aim marker of lobbed weapons: small teal floor ring at the mouse or gamepad cursor distance, block stop, range dimming, tuning."
parent: systems-combat-index
kind: doc
---
# Ground aim marker (ex ground aim zone)

- responsibility: draw the Ground aim marker of [[aim-indicator]] (task-616, owner 2026-11-27, values provisional; it replaced the task-614 strip and landing circles, ids and class names kept, Q6): one small teal ring flat on the floor at the cursor distance along the aim line, since the red laser of [[sys-aim-indicator]] (unchanged) gives only the direction. Pure visual.
- main_classes: `Source/RogueRigs/AimIndicator/RRGroundAimZoneComponent.h/.cpp`: `URRGroundAimZoneComponent` (`USceneComponent`, Config=Game, commit f97cbbdc4), default subobject `GroundAimZone` of `ARRMiner` (`GetGroundAimZone()`). Struct `FRRGroundAimZone` (bVisible, Origin, Direction, bVirtualCursor, AimDistance, Distance, bStoppedOnBlock, LongestRange, bInRange, Centre). At `BeginPlay` it loads the engine Plane and `MaterialPath` ([[bp-ground-aim-zone-material]]) and creates one transient plane `GroundAimMarker` with its dynamic instance; no collision, shadow, decal or navigation.
- opt_in (task-614 Q1, kept): `ARRWeapon::ShowsGroundAimZone()`, true for the grenade and the grenade launcher ([[sys-weapons]]). One marker whatever the number of such weapons. The task-614 landing query `GetGroundAimLanding` was removed.
- entry_points: `RefreshZone()` (each tick, TG_PostPhysics), `HideZone()` (called by `ARRMiner::HandleDeath`), `ComputeZone(Miner)` (geometry without the plane, used by the test), `GetZone()`, `GetMarkerDiameter()`, `GetMarkerMesh()`.
- geometry: hidden when the miner is dead or owns no opted-in weapon; independent of the Options aim toggle. Origin = miner axis on the floor (capsule bottom minus the walkable floor gap, as the throws); direction = `ARRMiner::GetAimDirection` flattened. `AimDistance` = mouse: the cursor floor point (`GetMouseAimPoint`) projected on the aim line; gamepad: the virtual cursor `ARRMiner::GetStickAimDistance` ([[sys-player-input-aim]]); otherwise (rr.Debug.Aim) the longest Range. Never capped by Range (Q1). Block stop (task-614 Q2, kept): when `ARRArenaGrid::GetClearDistance` (rock, ore, arena walls and cliffs, barrel cells) is shorter, `Distance` = clear distance minus the marker radius, so the ring touches the block face; robots never stop it. `bInRange` = `Distance` <= longest Range of the opted-in weapons.
- look (Q2, Q4, provisional): Shape 1 of the material, `MarkerDiameter` 24 uu, `RingWidth` 3 uu (pushed as 3 / 12 of the radius), `RingOpacity` 0.6 over `FillOpacity` 0.1, both x `BeyondRangeOpacityScale` 0.5 past the longest Range (pushed only on a state change); `Color` linear (0, 0.85, 0.75) x `EmissiveGain` 0.33 (task-614 tuning kept: at 1 a 10 % fill read solid); `FloorLift` 1.5 uu. Static, unlit. The task-614 strip values, `TraceReach` and the 40 uu `StripStartOffset` were removed.
- data: header defaults only; `MeshPath`, `MaterialPath` in Config `[/Script/RogueRigs.RRGroundAimZoneComponent]`.
- depends_on: [[sys-player]], [[sys-weapons]], [[sys-grid]].
- implements: [[aim-indicator]] (Ground aim marker).
- gotchas: the mouse marker sits on the miner-axis line at the cursor, while the laser starts at the hand Muzzle, so the ring reads about 15 uu beside the laser. At a wall the cliff mesh overhangs the grid cell edge and hides the far half of the ring. A missing mesh or material logs one warning and draws nothing.
- verified: build; test `RogueRigs.Weapons.GroundAimZone` (rifle alone hidden, one marker plane with both weapons, marker at and following the cursor distance, stopped at the rock face with a robot on the line, not capped and beyond-range past the longest Range, mouse throws capped at Range; gamepad: deflection just past the dead zone about 100 uu, full = longest Range, smoothed, released stick keeps the distance, gamepad throws at the virtual cursor capped by Range, stopped at the rock); `RogueRigs.Weapons.Grenade*` 6/6. -game captures `Saved/Captures/Marker616b`, `Marker616g`, sheet `Saved/Captures/task616-sheet/sheet.png` against `task614-sheet` (task-616-03); the gamepad cursor is not driven in -game.

## Relations
- [[systems-combat-index]] — parent index.
- [[aim-indicator]] — the gdd feature, Ground aim marker line.
- [[sys-aim-indicator]] — the red laser beside it, unchanged.
- [[sys-weapons]] — opt-in flag and the shared throw it mirrors.
- [[sys-player-input-aim]] — the gamepad virtual cursor it shows.
- [[bp-ground-aim-zone-material]] — M_GroundAimZone and its parameters.
- [[task-614-lob-ground-aim-zone]] — the task that built the first zone.
- [[task-616-lob-ground-aim-marker]] — the rework into the marker.
