---
id: task-565-02-bp-arm
description: "Bp: elite shooter arm raised to the launch angle at the shot"
parent: task-565-elite-shooter-lob-shot
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle: bp

- goal: elite shooter arm raised to the launch angle at the shot
- agent: bp
- depends_on: task-565-01-cpp-trajectory
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), enemy-shooter (vault/reference/gdd/enemies/enemy-shooter.md)
- expected_output: see done_when
- done_when: At each shot the elite shooter arm points along the launch angle, higher for a higher arc, then returns; regular shooter unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-565
- usage: included in the executor run of task-565
- runs: 1
- milestone: M2
- started: 2026-11-20T12:04:46Z
- waiting_for: none
- result: Commit 2c2cc63c. MF_RobotAnimWPO (script Tools/unreal/robot_arm_pitch.py, headless, idempotent): scalar ArmPitch = Custom Primitive Data 2 (radians), vector ArmPivot (2, 36, 125) = shooter UpperArm_R rest shoulder (parts report, Y mirrored); after the baked pose, parts 3 and 5 (cannon arm) turn by ArmPitch about the animated shoulder, forward toward up; 0 = every robot unchanged. M_RobotMeshy and M_RobotEye recompiled. C++: SetArmPitch also turns MuzzlePoint (and ChargeFX on it) about the shoulder and restores it at 0; pitch iterated 4 passes so the launch origin matches the angle (speed 533.0 exact); BP_Shooter and C++ default GroundShotArmPivot (2, 36, 125). Pitch set at the commit, back to 0 at the end of the fire clip (test: arm back down). Regular shooter writes 0. RogueRigs.Shooter 9/9. Frames: Saved/Captures/t565_02_arm/arm_crop.png (rest vs aim: arm up above the head, top-down camera foreshortens it), Saved/Captures/t565_02_arm2/arm_side.png (shell leaving above the shoulder). Arm look judged in the capture subtask.

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
