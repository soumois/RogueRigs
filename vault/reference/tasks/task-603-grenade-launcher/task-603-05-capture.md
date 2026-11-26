---
id: task-603-05-capture
description: "Capture: -game capture of the grenade launcher in play."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: capture

- goal: -game capture of the grenade launcher in play.
- agent: capture
- depends_on: task-603-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a launched grenade in flight; C2 its explosion, smaller than the grenade one; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-603
- usage: included in the executor run of task-603
- runs: 1
- milestone: M2
- started: 2026-11-26T13:47:24Z
- waiting_for: none
- result: 4 -game launches at 1600x900 (task603-02-gl2 counted in 02; task603-05-gl, gl2, gl3), aim fixed by rr.Debug.AimCursor 0.5 0.31, spawner off. C1 seen: white launched grenade in flight on the aim line (Saved/Captures/task603-05-gl3/cmp-gl_00.png). C2 seen: launcher explosion about 180 px wide (task603-05-gl2/cmp-gl_01.png) against the grenade one about 250 px at the same spot (cmp-gr_03.png); log radius 150 vs 200; 40 damage number on a heavy in task603-05-gl. C3 seen: HUD slot 2 shows the grenade launcher icon with its magazine bar (task603-05-gl2/hud.png).

## Relations
- [[task-603-grenade-launcher]] — parent global task.
