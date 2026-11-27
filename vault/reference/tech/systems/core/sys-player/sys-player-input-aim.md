---
id: sys-player-input-aim
description: "Player input axes, mouse and stick aim, gamepad virtual cursor from the stick deflection, dig trigger by contact. Open to change controls or aiming."
parent: sys-player
kind: doc
---
# Player — input aim

  - `ApplyMoveInput(FVector2D)`, `ApplyStickAimInput(FVector2D)`, `UseMouseAim()`, `GetMouseAimPoint(FVector&)` (last cursor point on the aim plane, mouse aim only); `GetAimDirection()`, `IsUsingMouseAim()`, `GetRRAbilitySystemComponent()`.
  - Input axes: screen axes, X = right, Y = up, rotated by the arm's world yaw. A raw gamepad stick needs no modifier; WASD needs the usual swizzle on W/S and negate on S/A. Actions are bound on `Triggered`.
  - Dig trigger (end of `Tick`, arc mining by contact, task-029-05): `ApplyMoveInput` stores the world-space move input of the frame; `Tick` consumes it (zero when idle). Contact = a block cell whose square (2D) is within capsule radius + `DigContactMargin` of the miner location (no push needed); `IsTouchingRock()` (BlueprintPure) reports it. Wall direction = opposite of the mean contact normal (nearest block point to miner; facing direction if the normals cancel). Arc direction = the move input when longer than `DigMinMoveInput` and pointing into the wall, else the wall direction. Contact: `Drone->RequestArcDig(ArenaGrid, ArcDirection)`; no contact or dead: `Drone->ReleaseDig()` ([[sys-drone]]). Grid assumed unrotated.
  - Mouse aim: each tick the cursor ray is intersected with a horizontal plane at the capsule bottom + `MouseAimPlaneHeight`; a stick input switches to stick aim, any mouse aim trigger switches back.
  - Gamepad virtual cursor (task-616-01, commit f97cbbdc4; owner Q7 2026-11-27, values provisional): the aim stick still sets only the direction (inputs at or below `StickAimMinInput` 0.1 ignored); its deflection past 0.1 also sets a distance along the aim, linear from `StickAimNearDistance` 100 uu (just past the dead zone) to `GetLongestLobbedRange()` (longest `Range` of the owned weapons with `ShowsGroundAimZone`, [[sys-weapons]]) at full deflection. `UpdateStickAimDistance(DeltaSeconds)` (each `Tick` while alive, and tests) smooths the deflection (`FInterpTo`, `StickAimDistanceInterpSpeed` 10) and detects a release (no input above the dead zone since the last update): the target goes back to the deflection held `StickAimReleaseLookback` 0.1 s before the last input, so the spring-back of the stick does not pull the cursor in and the distance is kept. Full reach before the first stick input. `GetStickAimDistance(float&)`: false with mouse aim, rr.Debug.Aim or without a lobbed weapon. Read by the ground aim marker ([[sys-ground-aim-zone]]) and the grenade throws (`RRGrenadeThrow::ComputeLanding`, capped by `Range`). Tested in `RogueRigs.Weapons.GroundAimZone`.

## Relations
- [[sys-player]] — parent hub: summary and verdict.
- [[sys-drone]] — referenced above.
- [[sys-ground-aim-zone]] — ground aim marker placed at the gamepad virtual cursor.
- [[sys-weapons]] — lobbed weapons whose Range sets the virtual cursor reach, and the throws that aim at it.
