---
id: task-576-02-point-blank-fix
description: "Cpp: mouse aim at the robot under the cursor (option A) and aim assist raised, with a point-blank cursor test"
parent: task-576-point-blank-robot-hits
kind: task
status: done
---
# Burst rifle shots must hit robots very close to the miner: cpp

- goal: Option A in the miner mouse aim (a cursor over a robot aims at its centre, floor point elsewhere) and the burst rifle aim assist raised to the Q5 value, per the global Q5-Q8 answers
- agent: cpp
- depends_on: task-576-01-point-blank-test
- inputs: miner (vault/reference/gdd/player/miner.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), Source/RogueRigs/Tests/RRPointBlankTests.cpp (subtask 01 test and its findings)
- expected_output: see done_when
- done_when: A3, A4 and A5 of the global hold: cursor on a chaser or a heavy at contact to 100 uu on every side of the miner, below it on screen included, hits on every shot in an automated test; cursor on floor unchanged; aim assist at the Q5 value for both angles with the existing aim assist tests passing (only old-value expectations updated); Q4 priority kept; stick aim (per Q6), turret placement (per Q8), rock blocking, pierce and the existing weapon, aim and projectile tests unchanged; the aim laser follows Q7.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-576
- usage: included in the executor run of task-576
- runs: 1
- milestone: M2
- started: 2026-11-21T01:24:30Z
- waiting_for: none
- result: Commit f574afc2. ARRMiner::ApplyMouseAimRay (called by UpdateMouseAim each tick): the cursor ray is traced (Pawn object query, ray origin to the floor point) and the first living ARREnemy it crosses (chaser, kamikaze, shooter, heavy; never barrels or blocks) is aimed at its centre; else the floor point as before. The floor point stays MouseAimPoint, so turret placement is unchanged (Q8); stick aim clears the robot and keeps its direction (Q6); the aim laser reads GetAimDirection so it follows the robot under the cursor (Q7). WeaponStats.csv BurstRifle AimAssistDeg 5 -> 8 (one value used for both the max turn and the search cone, Q5); RogueRigs.Weapons.AimAssist only its 'at most 5' bound updated to 8. Q4 unchanged (a straight shot that meets a robot first is never turned). RogueRigs.Weapons.PointBlank now asserts the cursor cases: cursor on the body centre and half a half-width to each side on screen, chaser and heavy, gaps 0/25/50/100 uu, 8 bearings including below the miner on screen: chaser 576/576, heavy 576/576 hits (were 131/192 and 120/192), aim within 0.5 deg of the robot centre; aim-line cases still 720/720; cursor on bare floor aims at and keeps the floor point; stick aim unchanged. Checks: build OK; RogueRigs.Weapons 17/17 passed; RogueRigs.Turret plus Integration.PlaceTurretInputKillsRobot 8/8 passed.

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
