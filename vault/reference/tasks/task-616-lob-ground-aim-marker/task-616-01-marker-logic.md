---
id: task-616-01-marker-logic
description: "Cpp: Single marker replaces the strip and per-weapon circles: cursor distance on the aim line, throw stop rule, range flag, gamepad placement"
parent: task-616-lob-ground-aim-marker
kind: task
status: done
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles: cpp

- goal: Single marker replaces the strip and per-weapon circles: cursor distance on the aim line, throw stop rule, range flag, gamepad placement
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-ground-aim-zone (vault/reference/tech/systems/combat/sys-ground-aim-zone.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), task-614-lob-ground-aim-zone (vault/reference/tasks/task-614-lob-ground-aim-zone.md)
- expected_output: see done_when
- done_when: Build passes. The component computes one marker (no strip, no per-weapon circle): mouse = cursor world point projected on the aim line, capped at the throw clear distance (rock, ore, walls and cliffs, barrels; robots ignored), no Range cap; gamepad = a virtual cursor per the global Q7 (aim direction, distance from the right-stick deflection: just past the 0.1 dead zone about 100 uu, full deflection the longest owned lobbed Range, smoothed, kept when the stick is released, relative to the miner), capped the same way; the gamepad grenade and grenade launcher throws aim at that virtual cursor capped by their Range, as mouse throws aim at the cursor; mouse throws unchanged; an in-range or beyond-range state from the longest owned opted-in Range; hidden when dead or no opted-in weapon. Test RogueRigs.Weapons.GroundAimZone updated to these cases and passing (rifle alone hidden; one marker with both weapons; marker at the cursor distance; stopped at the rock face with a robot on the line; beyond-range state past the longest Range; gamepad: small and full deflection give about 100 uu and the longest Range, released stick keeps the distance, the gamepad throw lands at the virtual cursor capped by Range); RogueRigs.Weapons.Grenade* pass (a gamepad Range-ahead expectation may be updated to Q7). Red laser code untouched; the stick still sets the aim direction as before.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-616
- usage: included in the executor run of task-616
- runs: 1
- milestone: M2
- started: 2026-11-27T18:22:59Z
- waiting_for: none
- result: Done (f97cbbdc4). URRGroundAimZoneComponent now computes one marker (FRRGroundAimZone: AimDistance, Distance, bStoppedOnBlock, bInRange, bVirtualCursor, Centre) on one transient plane, Shape 1, 24 uu, ring 3 uu at 60 %, fill 10 %, x0.5 past the longest Range; mouse = cursor point projected on the aim line, gamepad = ARRMiner::GetStickAimDistance (deflection past 0.1 maps 100 uu to GetLongestLobbedRange, FInterpTo speed 10, release keeps the deflection held 0.1 s before the last input), else longest Range (rr.Debug.Aim); stopped at GetClearDistance minus the marker radius, no Range cap. RRGrenadeThrow::ComputeLanding uses the virtual cursor with stick aim (capped by Range); mouse throws unchanged. GetGroundAimLanding removed from ARRWeapon, grenade and launcher; strip parameters, TraceReach and StripStartOffset removed. Tests: build OK, RogueRigs.Weapons.GroundAimZone 1/1 (rewritten with gamepad cases), RogueRigs.Weapons.Grenade 6/6 unchanged.

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
