---
id: sys-weapons-aim-assist
description: "Burst rifle light aim assist (task-463, task-587): when a bullet turns toward a robot, angle by target distance, data, tests. Open to tune it."
parent: sys-weapons
kind: doc
---
# Weapons — light aim assist

- responsibility: turn a miner bullet that would miss by a few degrees toward a robot, without stealing a shot already on a robot or a barrel (task-463, owner 2026-11-06, Q39 to Q45 defaults, provisional; request and decisions in [[task-463-aim-assist]]).
- main_classes: `Weapons/RRAimAssist.h/.cpp` (namespace `RRAimAssist`: `FShotQuery`, `FAssistAngle` {NearDeg, FarDeg, NearDistance, `MaxDegAt(Distance, Range)`}, `EFirstHit` {Nothing, Robot, Barrel, Block}, `PredictFirstHit`, `EdgeAimPoint(Centre, Radius, Near, Inset)`, `FindAssistedDirection(World, Query, ShotDirection, Angle, EdgeInset, ...)`); `ARRWeapon::GetAimAssistedRotation(Placement, ShotRotation, OutTarget)`, `ARRWeapon::GetAimAssistDegAt(Distance)`; commits d7210d03, 62c97760 (distance curve, task-587), cc298586 (edge aim point, task-588).
- rules (per bullet, in `ARRWeapon::FireOnce` after the random spread, so each bullet of a burst is decided on its own):
  1. `AimAssistDeg` <= 0: the shot is unchanged (no query at all).
  2. The shot as fired is predicted with the real projectile: the default object's capsule radius, the placement capsule half height, the capsule's own collision responses on the Projectile channel, swept from the miner axis to the Muzzle and then up to `Range`; it ignores the weapon, its owner and the miner. First a living robot hit capsule or a barrel cell (`ARRArenaGrid::GetCellFromHit`): unchanged. First another block (rock, ore, wall) or nothing: the assist may act.
  3. Candidates: living robots (not dead, no pending death) found by a sphere overlap of radius `Range` on the Pawn object type, hit capsule centre within `Range` and within the distance angle of the shot direction (flat, 2D). Barrels are never candidates.
  - distance angle (task-587 Q1, owner 2026-11-22, provisional): for a robot at flat distance d from the Muzzle, `AimAssistDeg` up to `AimAssistNearDistance`, then linear to `AimAssistFarDeg` at `Range`, clamped beyond (`FAssistAngle::MaxDegAt`). Each robot is judged at its own distance, and the same angle bounds the search cone and the turn: a little less help near, a little more far.
  4. Smallest turn first, each candidate's turned shot is predicted the same way; the first whose turned shot meets a robot first wins (a rock block or a barrel in the way, real shot width, rules it out). The cone and the order use the robot centre. The bullet then flies flat at the point of that robot's hit capsule outline nearest the shot line, moved `AimEdgeInset` (10 uu) toward its centre (`EdgeAimPoint`; task-588 Q2, owner 2026-11-22, provisional): a shot passing right of a robot hits its right side just inside the edge, not its centre. No lead.
- not affected: shotgun pellets (`ARRShotgun::FireOnce` does not call it, row value 0), turret bullets (`ARRTurret` never copies the value, it stays 0; launcher row 0). The 3 extra shots of 4-direction fire do not exist in code yet. Mouse and stick: same rule (it reads the shot direction only). The aim and its laser never move with the assist: only the bullet turns ([[sys-aim-indicator]], task-588). The robot under the mouse cursor uses the same edge rule ([[sys-weapons]] point-blank hits). No player option.
- entry_points: `ARRWeapon::GetAimAssistedRotation`; BlueprintPure `GetAimAssistDeg()`, `GetAimAssistFarDeg()`, `GetAimAssistNearDistance()`, `GetAimAssistDegAt(Distance)`.
- data: `WeaponStats.csv` columns `AimAssistDeg` (near angle in degrees; 0 turns the assist off for that weapon), `AimAssistFarDeg` (angle at `Range`) and `AimAssistNearDistance` (uu from the Muzzle), copied to the same-named `ARRWeapon` members in `ApplyStatsRow` (CSV constants, not attributes). Rifle values: row `BurstRifle` (provisional, owner 2026-11-22, task-587 Q1, replacing the flat angle of task-463 Q40 and task-576 Q5); shotgun and turret launcher rows 0.
- depends_on: [[sys-projectiles]] (capsule, ignored actors), [[sys-enemies]] (hit capsule), the arena grid (barrel cells).
- implements: [[burst-rifle]], [[miner]] (aim).
- test: `RogueRigs.Weapons.AimAssist` (spread forced to 0, cone read at the target distance): near miss turned to the robot and the fired bullet hits it; shot already on the robot, robot outside the cone, beyond range, behind a rock, `AimAssistDeg` 0 and a shot on a barrel with a robot beside it are unchanged; CSV rows rifle near angle above 0, far angle at least near, near distance within range, shotgun and turret launcher 0. `RogueRigs.Weapons.AimAssistDistance` (task-587, in an open lane of arena_m1 found at runtime): the curve values; a robot at the near distance off by more than the near angle is not chosen, the same angle at a far robot is; beyond its cone not; a robot near the range is turned close to the far angle; `AimAssistDeg` 0 off (turn checks bounded by the cone only since task-588: the turn now goes to the near edge). `RogueRigs.Weapons.AimEdge` (task-588): `EdgeAimPoint` cases (inside kept, outside left and right, on the axis, radius under the inset); chaser 2 and 4 cells away, shots just outside reach and deeper in the cone, left and right: the turned line passes 14 uu from the centre on the shot's side (24 uu hit capsule minus 10) and the bullet hits. `AimAssist` A1 now expects the edge yaw, not 0.
- gotchas: cost per bullet only when the value is above 0: one or two sweeps for the straight shot, one sphere overlap, one or two sweeps per candidate in the cone. Feel unverified in game (owner judges it).

## Relations
- [[sys-weapons]] — parent hub: FireOnce and the stats row.
- [[task-463-aim-assist]] — the request and the decided values.
- [[sys-projectiles]] — projectile capsule and what a shot ignores.
- [[sys-enemies]] — robot hit capsule.
- [[sys-aim-indicator]] — the laser, left on the raw aim.
- [[burst-rifle]] — the weapon assisted.
- [[miner]] — the aim the assist corrects.
- [[task-588-aim-laser-raw-aim]] — edge aim point and laser left on the raw aim.
