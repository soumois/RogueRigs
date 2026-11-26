---
id: task-597-05-capture
description: "Capture: -game capture of the arc turret in play."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: capture

- goal: -game capture of the arc turret in play.
- agent: capture
- depends_on: task-597-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a placed arc turret with its placeholder body; C2 arcs from the turret to robots in range during a pulse; C3 the ring at Radius; C4 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-597
- usage: included in the executor run of task-597
- runs: 1
- milestone: M2
- started: 2026-11-26T08:24:22Z
- waiting_for: none
- result: 1 launch (-game, L_ArenaM1, 1600x900, rr.Stress.Peace, rr.Debug.AddWeapon BP_ArcTurretLauncher 1, 4 chasers), frames Saved/Captures/ArcTurret05 (sheet check.png). C1 seen: grey cylinder with blue orb on the placed turret (all frames). C2 seen: blue-white jagged arcs from the orb to the two robots in range (f1, f3), 8 damage numbers per robot per pulse. C3 seen: blue-white ring at Radius each pulse (all frames, overlapping waves at 2 pulses/s). C4 seen: arc icon in HUD slot 2 with its 2 charge blocks, one recharging. No defect.

## Relations
- [[task-597-arc-turret]] — parent global task.
