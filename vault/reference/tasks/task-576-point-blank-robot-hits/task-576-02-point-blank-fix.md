---
id: task-576-02-point-blank-fix
description: "Cpp: mouse aim at the robot under the cursor (option A) and aim assist raised, with a point-blank cursor test"
parent: task-576-point-blank-robot-hits
kind: task
status: wait-answers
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T19:46:33Z
- waiting_for: Owner answers to Q5-Q8 (aim assist value for "un peu" and option A details; defaults accepted with "ok").
- result: open

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
