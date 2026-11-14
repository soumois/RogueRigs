---
id: task-557-03-objective-core
description: "Cpp: Secondary objective draw, counter data and luck reward; armored crate grid object, placement, explosion-only opening and Duskite drop"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: cpp

- goal: Secondary objective draw, counter data and luck reward; armored crate grid object, placement, explosion-only opening and Duskite drop
- agent: cpp
- depends_on: task-557-02-model
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), barrel (vault/reference/gdd/terrain/barrel.md), explosions (vault/reference/gdd/terrain/explosions.md), ore-blocks (vault/reference/gdd/terrain/ore-blocks.md), sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md)
- expected_output: see done_when
- done_when: A1 to A3, A5 and A6 hold, crate counts and barrel distances reported per layout.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-557
- usage: included in the executor run of task-557
- runs: 1
- milestone: M2
- started: 2026-11-14T17:24:29Z
- waiting_for: none
- result: 7f1ca756. A1-A3, A5, A6 hold: URRSecondaryObjectiveSubsystem (draw ArmoredCrates only, counter, +3 luck via URRUpgradeComponent::GrantRewardCard, kept for the run), SecondaryObjectives.csv; ERRCellType::ArmoredCrate 2x2 placed after BuildDeposits on plain floor with a floor ring, barrel <= 350 uu; refuses dig/shot damage, drone skips it, explosion or extractor opens it whole, 15 Duskite; ARRArmoredCrate actor; URRSecondaryObjectiveWidget; rr.Crate.List/Goto/Blast. Per layout 4 crates, nearest barrel (uu): arena_m1_fine 345/345/171/345, arena_l2 237/303/332/195, arena_l3 171/195/171/237, arena_l4 255/171/171/332. Tests: ArmoredCrate 3/3; Ore, Barrel, BarrelFuse, Explosions, LayoutLoader, FlowField, Upgrades, Extraction, BlobShadow, Console, PulseDesync pass; Dig 19/19 after updating the shared instance-map check (crate cells are collision-only by design, 6 tests had failed on it). Console, elite, ore and heal veins unchanged (their tests pass).

## Relations
- [[task-557-armored-crates]] — parent global task.
