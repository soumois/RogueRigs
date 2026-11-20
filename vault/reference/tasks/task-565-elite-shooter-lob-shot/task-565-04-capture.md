---
id: task-565-04-capture
description: "Capture: check the lob in game"
parent: task-565-elite-shooter-lob-shot
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle: capture

- goal: check the lob in game
- agent: capture
- depends_on: task-565-03-bp-shell
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 arm raised along the arc at the shot, near and far target; C2 shell visible in flight with a long trail, bigger than before; C3 shell lands as the circle fills; C4 a close shot still shows a visible arc.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-565
- usage: included in the executor run of task-565
- runs: 1
- milestone: M2
- started: 2026-11-20T12:20:43Z
- waiting_for: none
- result: 3 launches of this task's captures used (t565_02_arm, t565_03_shell, t565_04_near; elite placed by rr.Elite.Place at about 430, 830 and 340 uu, miner invulnerable). Sheet Saved/Captures/t565_04_sheet.png. C1 seen: far shot arm up above the head while aiming, down at rest (t565_02_arm/arm_crop.png); near shot cannon raised over the chest with the charge glow at its tip (t565_04_near/arm_near.png); the near-vertical arm (60-83 deg) is foreshortened by the high camera, so it reads more as 'arm up' than as a clear angle. C2 seen: bigger red shell with a long red ribbon trail in flight (t565_03_shell/shell_crop.png). C3 seen: shell reaches the miner on the frame the circle is full, impact ring next frame (shell_crop-f05, nr_06/nr_07); exact timing proven by the tests (one frame). C4 seen: close shot draws an up-and-down arc of the trail (t565_04_near/nr_05.png). Unverified: in uncooked -game the first shell can draw grey for one frame while shaders compile (nr_03, 'Compiling shaders' shown).

## Relations
- [[task-565-elite-shooter-lob-shot]] — parent global task.
