---
id: task-599-05-capture
description: "Capture: -game capture of the carbine in play."
parent: task-599-carbine
kind: task
status: done
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10: capture

- goal: -game capture of the carbine in play.
- agent: capture
- depends_on: task-599-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a carbine bullet leaving the Muzzle with its tracer; C2 several robots in a line hit by one bullet; C3 the icon and its 5-round block row in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-599
- usage: included in the executor run of task-599
- runs: 1
- milestone: M2
- started: 2026-11-26T09:09:41Z
- waiting_for: none
- result: -game captures (L_ArenaM1, BP_Carbine added by rr.Debug.AddWeapon, aim fixed): C1 seen: bright wide green carbine tracer leaving the rifle Muzzle (Saved/Captures/task599-05-line/cl_00.png; also task599-05-carbine/zoom-f1.png; ShotFirstFrame logs BP_CarbineBullet_C swept to the Muzzle, dist 0, every 1.25 s). C2 seen: one carbine bullet through four heavies in a line, a 60 over each (cl_01.png). C3 seen: carbine icon in slot 2 with its 5-block round row (hud.png). 4 launches for this subtask. Over budget as recorded in 04.

## Relations
- [[task-599-carbine]] — parent global task.
