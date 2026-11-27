---
id: task-605-03-capture
description: "Capture: One -game frame of the HUD weapon slot holding the turret launcher, compared with the old icon"
parent: task-605-turret-launcher-icon-redo
kind: task
status: done
---
# Redo the turret launcher icon: capture

- goal: One -game frame of the HUD weapon slot holding the turret launcher, compared with the old icon
- agent: capture
- depends_on: task-605-02-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md)
- expected_output: see done_when
- done_when: One -game run with the turret launcher owned; C1 the new icon is in its HUD weapon slot, not stretched or cropped; C2 its size in the slot reads like the other weapon icons; the frame is shown to the owner with the old icon for comparison. No other capture.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-605
- usage: included in the executor run of task-605
- runs: 1
- milestone: M2
- started: 2026-11-27T14:14:17Z
- waiting_for: none
- result: One -game run (L_ArenaM1, 1920x1080, rr.Debug.AddWeapon BP_TurretLauncher then BP_FlameTurretLauncher), 1 launch: C1 seen, new icon in HUD slot 2, not stretched or cropped (Saved/Captures/task-605-launcher-icon/hud_00.png, crop slot-crop-hud.png); C2 seen, same scale as the flame turret icon in slot 3, slightly taller. Comparison with old icon: Saved/Captures/task-605-launcher-icon/compare.png.

## Relations
- [[task-605-turret-launcher-icon-redo]] — parent global task.
