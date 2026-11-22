---
id: task-588-01-aim-laser-raw-aim-fix
description: "Cpp: Watch the owner video, then make the laser follow the raw aim only while bullets keep the assist and robot-under-cursor aim, with tests"
parent: task-588-aim-laser-raw-aim
kind: task
status: done
---
# Aim laser never moved by the aim assist; only the bullets turn: cpp

- goal: Watch the owner video, then make the laser follow the raw aim only while bullets keep the assist and robot-under-cursor aim, with tests
- agent: cpp
- depends_on: none
- inputs: C:/Users/soumo/Videos/2026-11-22 04-57-39.mp4, miner (vault/reference/gdd/player/miner.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), task-576-point-blank-robot-hits (vault/reference/tasks/task-576-point-blank-robot-hits.md)
- expected_output: see done_when
- done_when: A1 to A4 pass; RogueRigs.Weapons tests green, the point-blank cursor test still 768/768.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-588
- usage: included in the executor run of task-588
- runs: 1
- milestone: M2
- started: 2026-11-22T04:37:57Z
- waiting_for: none
- result: A1: the owner video (frames 0:43-0:47) shows the laser ending on robots near the cursor; mechanism found in code: ARRMiner::ApplyMouseAimRay (task-576 option A) set AimDirection to the centre of the robot under the cursor each tick, and the laser reads AimDirection, so it snapped to robots and followed them as they moved; the aim assist never touched the laser. Fix (cc298586): AimDirection is always the raw floor point; the miner keeps the robot under the cursor and the ray point nearest its axis (GetMouseAimRobotPoint); ARRWeapon::GetShotAimYaw turns the bullets to it (flight from the miner axis when the robot hugs him); RRAimAssist::EdgeAimPoint applies the owner Q2 rule (nearest outline point, AimEdgeInset 10 uu inside, UPROPERTY on ARRWeapon) to assist and cursor targets; shotgun volley centred the same way. Tests: RogueRigs.Weapons 19/19 green; new RogueRigs.Weapons.AimEdge (close and far, left and right: line 14 uu inside the 24 uu chaser edge on the shot side, bullet hits); point-blank cursor 768/768 chaser and heavy, assist cases 720/720; cursor sweep across a robot: aim stays on the floor point, largest step 1.91 deg per 10 uu. A4: laser stop code unchanged (no laser test exists), checked at capture.

## Relations
- [[task-588-aim-laser-raw-aim]] — parent global task.
