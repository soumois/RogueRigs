---
id: sys-enemies-shooter-elite
description: "Elite shooter ground shot as built: ARREliteShell danger zone, delay, straight or lobbed shell, impact rules, tunables, tests. Open to change the elite shooter attack."
parent: sys-enemies
kind: doc
---
# Elite shooter ground shot (`ARRShooter` elite, `ARREliteShell`)

- responsibility: the attack of the elite shooter (task-556, [[objective-variants]]): once `MakeElite` ran, the laser shots of [[sys-enemies-shooter]] are replaced by ground shots.
- main_classes: `ARRShooter::UpdateEliteBehavior`, `FireGroundShot`, `ResolveGroundShotImpact`, `FaceLocation` (`Enemies/RRShooter.*`); `ARREliteShell` (`Projectiles/RREliteShell.*`, Blueprint [[bp-elite-shell]]). Commit bc1c2b30.
- rule: movement unchanged (Approach, Hold, Reposition). Each tick, when the miner is within `AttackRange` (CSV row `Shooter`, not scaled for this elite), the robot on screen (`IsOnScreen`) and `GroundShotInterval` passed since the last shot (the first at once): `FireGroundShot`. Line of sight is not needed: with grid sight the shell is straight, without it is lobbed.
- shot: zone centre = the miner's position at the shot on the grid floor height; a `GroundShotShellClass` actor spawns there and `InitShot` shows its `GroundTelegraph` (Danger, radius `GroundShotRadius`, progress = elapsed / `GroundShotDelay`, [[sys-ground-telegraph]]). Straight: launch delay = delay − distance / `GroundShotStraightSpeed`; the robot stays in Aim facing the zone (aim clip, `OnAimStart`, no laser) until then, then fire clip and `OnFire`. Lobbed: launch at once (fire clip, `OnFire`), parabola with apex `GroundShotLobApexHeight` over the higher end, flight = the whole delay. The shell reads the muzzle at launch; no collision, it never stops on rock.
- impact: at `GroundShotDelay`, `ResolveGroundShotImpact` hurts the miner (`URRGE_DamageFlat`, CSV `Damage`) only if his centre is within the radius (2D); no terrain damage, no robot damage; then `OnImpact(Center, Radius, bHitMiner)` and the shell is destroyed. A dead or destroyed shooter takes its zone and shell with it.
- entry_points: `ResolveGroundShotImpact`, `GetLastGroundShot`, `GetGroundShotRadius`, `GetGroundShotDelay`, `GetGroundShotInterval`; shell getters `GetZoneCenter`, `GetZoneRadius`, `GetZoneDelay`, `GetLaunchDelay`, `IsLobbed`, `IsLaunched`, `GetZoneProgress`, `GetMaxShellHeight`; events `OnLaunch(Origin, bIsLobbed)`, `OnImpact`.
- data: `EditDefaultsOnly` on `ARRShooter` (`Shooter|Elite`): `GroundShotRadius` 250, `GroundShotDelay` 1.5 s, `GroundShotInterval` 2.5 s (owner 2026-11-14 Q1, Q4, provisional), `GroundShotStraightSpeed` 2400 (2 × the regular shot), `GroundShotLobApexHeight` 600 (task-556 choices), `GroundShotShellClass` (native, BP_Shooter sets BP_EliteShell). Elite kind ELITE SHOOTER in [[sys-objectives-elite]].
- depends_on: [[sys-enemies-shooter]], [[sys-ground-telegraph]], [[sys-grid]].
- implements: [[objective-variants]] (elite shooter attack), [[ground-telegraph]].
- tests: `RogueRigs.Shooter.EliteGroundShot` (straight: zone at the miner, launch late, impact 1.5 s, damage inside, none outside, second shot 2.5 s later, a robot in the zone and the terrain untouched, no laser shot; lobbed behind rock: launch at once, apex 652 uu, impact 1.5 s, damage), `RogueRigs.RunFlow.EliteShooterKind` ([[sys-automation-tests]]).
- gotchas: the on-screen rule uses the floor rectangle under the HUD too, so the elite often fires from the top edge, partly under the alert bar (seen in the task-556 captures). The zone decal also draws on rock tops in the radius (as every ground telegraph). Debug: `rr.Elite.Kind 1`, `rr.Elite.Place <X> <Y>` ([[sys-cheats]]).

## Relations
- [[sys-enemies]] — parent index.
- [[sys-enemies-shooter]] — the regular shooter it replaces the shots of.
- [[bp-elite-shell]] — the shell Blueprint.
- [[sys-objectives-elite]] — the elite objective that spawns it.
