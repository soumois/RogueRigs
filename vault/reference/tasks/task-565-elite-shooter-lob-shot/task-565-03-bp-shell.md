---
id: task-565-03-bp-shell
description: "Bp: elite shell 1.5 x size and trail twice as long"
parent: task-565-elite-shooter-lob-shot
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle: bp

- goal: elite shell 1.5 x size and trail twice as long
- agent: bp
- depends_on: task-565-02-bp-arm
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: The elite shell is 1.5 x its earlier size and its trail twice as long, enemy colours kept; regular shooter shot unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-565
- usage: included in the executor run of task-565
- runs: 1
- milestone: M2
- started: 2026-11-20T12:12:21Z
- waiting_for: none
- result: Commit 261f1398. BP_EliteShell ShellMesh scale 0.525 (1.5 x 0.35). The shell had no trail before (BP held only Root, GroundTelegraph, ShellMesh; the streak the owner saw was motion blur), so 'twice as long' is taken against the project's robot-pickup ribbon (NS_OreTrail lifetime 0.35 s): new NS_EliteShellTrail (duplicate of NS_OreTrail, ribbon world space, lifetime 0.7 s, colour linear (1, 0.05, 0.05) = robot shot red, width 30, spawn rate 60), TrailFX NiagaraComponent under ShellMesh (auto activate off, absolute scale 1), OnLaunch -> Activate(TrailFX, reset). C++: ShellMesh moved to the muzzle before OnLaunch so the ribbon starts at the muzzle. Script Tools/unreal/elite_shell_trail.py (headless part). Regular shooter shot untouched (BP_ShooterProjectile). Seen in -game: Saved/Captures/t565_03_shell/shell_crop.png (big red shell, long red trail, landing on the miner as the circle fills). Editor closed with --kill after both assets were saved (a save prompt for an unrelated dirty asset). Budget: over the standard budget since subtask 02 (cause: no arm pose existed, a material-level arm rig and a muzzle fix were needed; the trail had no baseline asset).

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
