---
id: task-565-01-cpp-trajectory
description: "Cpp: always-lob trajectory, constant speed, minimum apex, fire time so the impact lands at the full circle"
parent: task-565-elite-shooter-lob-shot
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle: cpp

- goal: always-lob trajectory, constant speed, minimum apex, fire time so the impact lands at the full circle
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), sys-ground-telegraph (vault/reference/tech/systems/combat/sys-ground-telegraph.md), task-556-elite-shooter (vault/reference/tasks/task-556-elite-shooter.md)
- expected_output: see done_when
- done_when: Automated test or logged run shows, at a near, mid and far target: lob apex >= the minimum, same horizontal speed, impact time = circle full time within one frame, shot before the circle for a flight over 1.5 s; launch angle exposed for the arm; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-565
- usage: included in the executor run of task-565
- runs: 1
- milestone: M2
- started: 2026-11-20T11:55:43Z
- waiting_for: none
- result: Commit a6a2fd23. ARREliteShell always lobbed: FRRLobArc + ComputeLobArc (constant horizontal speed GroundShotLobSpeed 533 = earlier lob over 800 uu in 1.5 s; reference gravity 2133 = earlier 600 uu apex at 1.5 s; apex >= GroundShotMinApexHeight 200 above the launch point, gravity raised for short arcs). Timing: impact = commit + max(flight, 1.5 s); launch delay max(0, 1.5 - flight) (robot in Aim, arm raised); zone shows at max(0, flight - 1.5). Straight shot and GroundShotStraightSpeed/LobApexHeight removed. Arm: ARRShooter::GetArmPitchDegrees (= launch angle from commit to end of fire clip), Custom Primitive Data index 2 (radians) on BodyMesh, GetGroundShotLaunchOrigin = muzzle turned about GroundShotArmPivot (0,44,109.03 x elite scale, provisional until bp-arm). Tests RogueRigs.Shooter 9/9 (new EliteLobArc; EliteGroundShot near 300/mid 700/far 1300 uu: flight 0.29/1.04/2.17 s, speed 533 +-1 %, apex 200/215/1152, impact = circle full within one frame, far shell leaves 0.67 s before the circle). Build green.

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
