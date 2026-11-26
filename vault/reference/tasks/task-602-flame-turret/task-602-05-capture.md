---
id: task-602-05-capture
description: "Capture: -game capture of the flame turret in play."
parent: task-602-flame-turret
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower: capture

- goal: -game capture of the flame turret in play.
- agent: capture
- depends_on: task-602-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a placed flame turret with its placeholder body; C2 its flame cone on a robot; C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-602
- usage: included in the executor run of task-602
- runs: 1
- milestone: M2
- started: 2026-11-26T13:26:21Z
- waiting_for: none
- result: 1 -game launch at 1920x1080 (Saved/Captures/task602-05-flameturret, 4 frames, crops turret.png and hud.png). C1 seen: placed turret, grey cube base with the orange nozzle (fturc_00, fturc_03). C2 seen: yellow-orange flame cone from the nozzle onto the robots, damage 4 numbers, nozzle turned to the target. C3 seen: HUD slot 2 shows the flame turret icon (not the name) with its charge bar.

## Relations
- [[task-602-flame-turret]] — parent global task.
