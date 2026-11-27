---
id: task-605-03-capture
description: "Capture: One -game frame of the HUD weapon slot holding the turret launcher, compared with the old icon"
parent: task-605-turret-launcher-icon-redo
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T14:14:17Z
- waiting_for: none
- result: open

## Relations
- [[task-605-turret-launcher-icon-redo]] — parent global task.
