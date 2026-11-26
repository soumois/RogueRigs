---
id: task-600-04-icon-in-game
description: "Bp: Import the homing SMG icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-600-homing-smg
kind: task
status: in-progress
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: bp

- goal: Import the homing SMG icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-600-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the homing SMG owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T12:35:04Z
- waiting_for: none
- result: open

## Relations
- [[task-600-homing-smg]] — parent global task.
