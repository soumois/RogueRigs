---
id: task-576-04-point-blank-doc
description: "Doc: Update the weapon system doc with the point-blank hit rule and the new test"
parent: task-576-point-blank-robot-hits
kind: task
status: done
---
# Burst rifle shots must hit robots very close to the miner: doc

- goal: Update the weapon system doc with the point-blank hit rule and the new test
- agent: doc
- depends_on: task-576-03-point-blank-game-check
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), burst-rifle (vault/reference/gdd/weapons/burst-rifle.md)
- expected_output: see done_when
- done_when: sys-weapons describes how a point-blank robot is hit and names the new test; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-576
- usage: included in the executor run of task-576
- runs: 1
- milestone: M2
- started: 2026-11-21T01:44:05Z
- waiting_for: none
- result: Commit 577507d7: sys-weapons gets the Point-blank hits bullet (sweep from the miner axis to the Muzzle catches robots in contact; mouse aim on the robot under the cursor via ARRMiner::ApplyMouseAimRay, visible body bounds, MouseAimRobotSearchRadius 200 uu technical provisional; floor point kept for turrets; stick unchanged; test RogueRigs.Weapons.PointBlank); sys-weapons-aim-assist: rifle value raised by task-576 Q5, one value for turn and cone, test bound at most 8. Lint clean. ALERT: executor run over the standard budget, cause as in 03 (subtask 01 run counted, in-game body defect and fix).

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
