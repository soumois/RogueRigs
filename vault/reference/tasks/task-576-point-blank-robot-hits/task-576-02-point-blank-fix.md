---
id: task-576-02-point-blank-fix
description: "Cpp: Fix what the test points to so every point-blank case is hit, shot look unchanged"
parent: task-576-point-blank-robot-hits
kind: task
status: wait-answers
---
# Burst rifle shots must hit robots very close to the miner: cpp

- goal: Fix what the test points to so every point-blank case is hit, shot look unchanged
- agent: cpp
- depends_on: task-576-01-point-blank-test
- inputs: burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), miner (vault/reference/gdd/player/miner.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: A3 and A4 hold: every point-blank case hits on every shot; the new test and the existing weapon, aim assist and projectile tests pass; shots still leave from the Muzzle, flat and parallel to the aim; rock blocking, pierce and normal-range aim assist unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T19:46:33Z
- waiting_for: owner decision: the three suspects cause no miss (720/720 hits when the aim points at the robot); the misses come from the mouse aim: a cursor on a close robot body is projected on the floor beyond it (camera 50 deg), aim 10-98 deg off, up to 180 deg for a heavy below the miner on screen (131/192 chaser, 120/192 heavy hits). Fix options: (a) default, cursor over a robot = aim at that robot centre (trace under the cursor on the robot hit capsules), floor plane otherwise; (b) raise the mouse aim plane to the shot height (simple value, helps the heavy, the chaser error flips toward the camera); (c) change nothing and close the task. Shot look unchanged in (a) and (b).
- result: open

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
