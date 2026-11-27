---
id: sys-ground-aim-zone
description: "Ground aim zone of lobbed weapons: teal floor strip along the aim, range split, landing circles, per-weapon opt-in, tuning. Open to change it."
parent: systems-combat-index
kind: doc
---
# Ground aim zone

- responsibility: draw the Ground aim zone of [[aim-indicator]] (task-614, owner 2026-11-27, values provisional): a flat teal strip on the floor along the aim and one landing circle per owned lobbed weapon, separate from the red laser of [[sys-aim-indicator]] (unchanged). Pure visual.
- main_classes: `Source/RogueRigs/AimIndicator/RRGroundAimZoneComponent.h/.cpp`: `URRGroundAimZoneComponent` (`USceneComponent`, Config=Game, commit ec744197c; look values b8d708608), default subobject `GroundAimZone` of `ARRMiner` (`GetGroundAimZone()`). Structs `FRRGroundAimZone` (bVisible, Origin, Direction, StripLength, InRangeLength, Circles) and `FRRGroundAimCircle` (Weapon, Centre, Radius). At `BeginPlay` it loads the engine Plane and `MaterialPath` ([[bp-ground-aim-zone-material]]) and creates two transient strip planes; circle planes are created when first needed. Each plane has its own dynamic instance; no collision, shadow, decal or navigation.
- opt_in (Q1): `ARRWeapon::bShowsGroundAimZone` (EditDefaultsOnly, default false, `ShowsGroundAimZone()`), set true in the constructors of `ARRGrenadeWeapon` and `ARRGrenadeLauncher`; virtual `ARRWeapon::GetGroundAimLanding(OutLanding)` (default false) returns, for both, the landing of their `ComputeThrow` brought down `LandingHeight` to the floor, so a circle sits exactly where the throw fired now lands ([[sys-weapons]] shared throw).
- entry_points: `RefreshZone()` (each tick, TG_PostPhysics), `HideZone()` (called by `ARRMiner::HandleDeath`), `ComputeZone(Miner)` (geometry without planes, used by the test), `GetZone()`.
- geometry: hidden when the miner is dead or owns no opted-in weapon. Origin = miner axis on the floor (the throw origin); direction = `ARRMiner::GetAimDirection` flattened (raw aim). `StripLength` = `ARRArenaGrid::GetClearDistance` from the miner over `TraceReach` 10000: the throw stop rule (rock, ore, arena walls and cliffs, barrel cells); robots never stop it (Q2). `InRangeLength` = min(longest `Range` of the opted-in weapons, StripLength). Circles: one per opted-in weapon with a positive `Radius`, at `GetGroundAimLanding`, diameter 2 x `Radius`.
- look (Q4, provisional): `Color` linear (0, 0.85, 0.75) as MI_LockMarker, pushed x `EmissiveGain` 0.33 (at 1 the exposure and tone mapper made the 10 % fill read as a solid disc, capture `Saved/Captures/Zone614a`); strip `StripWidth` 16 uu from `StripStartOffset` 40 uu off the miner axis, `InRangeOpacity` 0.25 to the range, `BeyondRangeOpacity` 0.1 past it (two planes, sort 0); circles Shape 1, `RingWidth` 4 uu (pushed as 4 / Radius) at `RingOpacity` 0.6 over `FillOpacity` 0.1 (sort 1, 0.1 uu higher per circle); planes `FloorLift` 1.5 uu above the floor. Static, unlit.
- data: header defaults only; `MeshPath`, `MaterialPath` in Config `[/Script/RogueRigs.RRGroundAimZoneComponent]`. Not tied to the Options aim indicator toggle (the gdd visibility line does not name it).
- depends_on: [[sys-player]], [[sys-weapons]], [[sys-grid]].
- implements: [[aim-indicator]] (Ground aim zone).
- gotchas: the circle shows the blast radius, so near a wall or cliff edge it may spill past the edge while the strip stops at it. A missing mesh or material logs one warning and draws nothing.
- verified: build; test `RogueRigs.Weapons.GroundAimZone` (rifle alone hidden, opt-in flags, strip stops at the rock face with a robot on the line, two circles at the `ComputeThrow` landings with their radii, open aim: bright part = longest Range, circles Range ahead); `RogueRigs.Weapons.Grenade*` 6/6. -game captures `Saved/Captures/Zone614b`, `Zone614c`, sheet `Saved/Captures/task614-sheet/sheet.png` (task-614-03).

## Relations
- [[systems-combat-index]] — parent index.
- [[aim-indicator]] — the gdd feature, Ground aim zone line.
- [[sys-aim-indicator]] — the red laser beside it, unchanged.
- [[sys-weapons]] — opt-in flag, landing query and the shared throw it mirrors.
- [[bp-ground-aim-zone-material]] — M_GroundAimZone and its parameters.
- [[task-614-lob-ground-aim-zone]] — the task that built it.
