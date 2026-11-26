---
id: task-600-05-capture
description: "Capture: -game capture of the homing SMG in play."
parent: task-600-homing-smg
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: capture

- goal: -game capture of the homing SMG in play.
- agent: capture
- depends_on: task-600-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 lock markers on up to 5 robots during the lock; C2 the staggered salvo with bullets curving to their targets; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-600
- usage: included in the executor run of task-600
- runs: 1
- milestone: M2
- started: 2026-11-26T12:42:52Z
- waiting_for: none
- result: -game captures (L_ArenaM1, BP_HomingSmg added by rr.Debug.AddWeapon, a heavy at 850 uu then 5 chasers at 820 uu just before the lock end, aim fixed): C1 seen: teal lock rings under the locked robots during the lock (Saved/Captures/task600-05-smg/hs_00.png; also task600-02-curve). C2 seen for the staggered salvo: green bullets leaving one after another toward robots in different directions and 12 on each (salvo.png from hs_01/hs_02); a visible curve of a bullet is ambiguous on these frames (the bullets leave already aimed at their robot), homing itself is proven by RogueRigs.Weapons.HomingSmg (hits on every locked robot, retarget turn) - reported to the owner. C3 seen: the homing SMG icon in HUD slot 2 (hud.png). 3 launches over subtasks 02 and 05. ALERT cause: see 03.

## Relations
- [[task-600-homing-smg]] — parent global task.
