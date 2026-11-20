---
id: sys-enemies-shooter-elite
description: "Elite shooter ground shot: always-lob arc at constant speed, fire timing against the danger circle, raised arm, impact, tunables, tests. Open to change that attack."
parent: sys-enemies
kind: doc
---
# Elite shooter ground shot (`ARRShooter` elite, `ARREliteShell`)

- responsibility: the attack of the elite shooter (task-556, always lobbed since task-565, [[objective-variants]]): once `MakeElite` ran, the laser shots of [[sys-enemies-shooter]] are replaced by ground shots.
- main_classes: `ARRShooter::UpdateEliteBehavior`, `FireGroundShot`, `SetArmPitch`, `ResolveGroundShotImpact` (`Enemies/RRShooter.*`); `ARREliteShell`, `FRRLobArc` (`Projectiles/RREliteShell.*`, Blueprint [[bp-elite-shell]]). Commits bc1c2b30 (556), a6a2fd23, 2c2cc63c, 261f1398 (565), c59f0320, e1e19de2 (566).
- rule: movement unchanged. When the miner is within `AttackRange`, the robot on screen and `GroundShotInterval` passed since the last commit (the first at once): `FireGroundShot` commits a shot. Sight is not needed: every shell is lobbed.
- arc: `ComputeLobArc` = constant horizontal speed `GroundShotLobSpeed`, flight F = 2D distance / speed; natural parabola under `GroundShotLobGravity`, apex raised to at least `GroundShotMinApexHeight` above the launch point (gravity grows for short arcs, F kept). Launch angle = atan(vertical / horizontal speed).
- timing (from the commit): impact at max(F, `GroundShotDelay`); zone shown at max(0, F − delay), its progress circle full at the impact ([[sys-ground-telegraph]]); shell launch at max(0, delay − F). Short flight: the robot stays in Aim facing the zone (aim clip, `OnAimStart`, no laser) until the launch, then fire clip and `OnFire`. Flight over the delay: launch at once and the circle appears later. The launch re-reads the muzzle and keeps F.
- arm: at the commit `SetArmPitch(launch angle)` (4 passes, the muzzle turns with the arm): writes the angle in radians to Custom Primitive Data 2 of BodyMesh (`ArmPitchDataIndex`, read by MF_RobotAnimWPO, [[bp-robot-eye-material]]) and turns `MuzzlePoint` (and the charge glow on it) about `GroundShotArmPivot` × elite scale; back to 0 at the end of the fire clip and on reuse. `GetArmPitchDegrees`, `GetGroundShotLaunchOrigin`.
- aim (task-566, owner "un arc en pointillé qui pointe vers le centre du cercle", "Points qui avancent"): shell component `AimArc` (instanced dots, mesh and red material in [[bp-elite-shell]]). `UpdateAimArc` each frame while the zone shows: a dot every `AimArcDotSpacing` of arc length along the flight path (`GetArcPointAt`, from the launch point), the row marching toward the impact at `AimArcMarchSpeed`, plus a fixed dot on the zone centre; dots inside the zone radius × `AimArcZoneDotScale`. Shown with the zone, hidden at the impact, gone with the shell when the shooter dies. No straight laser for the elite. Seen from the top of the screen the arc is foreshortened toward a line (camera).
- impact: `ResolveGroundShotImpact` hurts the miner (`URRGE_DamageFlat`, CSV `Damage`) only if his centre is within the radius (2D); no terrain, no robot; then `OnImpact` and the shell is destroyed. A dead or destroyed shooter takes its zone and shell with it.
- entry_points: shell getters `GetLaunchDelay`, `GetZoneShowDelay`, `GetImpactDelay`, `GetArc`, `IsLaunched`, `GetZoneProgress`, `GetMaxShellHeight` (above the launch point); events `OnLaunch(Origin, bIsLobbed = true)`, `OnImpact`.
- data (`EditDefaultsOnly`, `Shooter|Elite`): `GroundShotRadius` 250, `GroundShotDelay` 1.5 s, `GroundShotInterval` 2.5 s (owner 2026-11-14, provisional); `GroundShotLobSpeed` 533 (the earlier lob: 800 uu in 1.5 s), `GroundShotMinApexHeight` 200 (owner 2026-11-20 Q2, provisional); `GroundShotLobGravity` 2133 (earlier 600 uu apex at 1.5 s); `GroundShotArmPivot` (2, 36, 125) mesh cm, shoulder of the cannon arm; `GroundShotShellClass` (BP_Shooter sets BP_EliteShell). Shell `Elite Shell|Aim`: `AimArcDotSpacing` 60, `AimArcDotSize` 16, `AimArcMarchSpeed` 240 uu/s (one step per 0.25 s), `AimArcZoneDotScale` 1.6, `AimArcMeshSize` 100 (provisional, owner 2026-11-20 preview go). Removed: `GroundShotStraightSpeed`, `GroundShotLobApexHeight`.
- depends_on: [[sys-enemies-shooter]], [[sys-ground-telegraph]], [[sys-grid]].
- implements: [[objective-variants]] (elite shooter attack), [[ground-telegraph]].
- tests: `RogueRigs.Shooter.EliteLobArc` (speed, apex, landing, angle at 50 to 1400 uu); `RogueRigs.Shooter.EliteGroundShot` (300 / 700 / 1300 uu: flights 0.23 / 1.0 / 2.1 s, speed 533, apex ≥ 200, impact = circle full within one frame, far shell leaves before the circle; damage, cadence, terrain, bystander, arm back down; lob behind rock), `RogueRigs.Shooter.EliteAimArc` (300 / 1300 uu: shown exactly with the zone, ends on the centre, starts at the cannon, arched, dots move, gone at the impact and with the robot), `RogueRigs.RunFlow.EliteShooterKind` ([[sys-automation-tests]]).
- gotchas: the elite often fires from under the HUD top bar (on-screen rule). Launch angles are steep (60 to 83°); the top-down camera foreshortens the raised arm. Debug: `rr.Elite.Kind 1`, `rr.Elite.Place <X> <Y>` ([[sys-cheats]]).

## Relations
- [[sys-enemies]] — parent index.
- [[sys-enemies-shooter]] — the regular shooter it replaces the shots of.
- [[bp-elite-shell]] — the shell Blueprint.
- [[bp-shooter]] — the arm pivot default and the muzzle.
- [[bp-robot-eye-material]] — MF_RobotAnimWPO turns the arm.
- [[sys-objectives-elite]] — the elite objective that spawns it.
