---
id: task-597-04-icon-in-game
description: "Bp: Import the arc turret icon and map it wherever weapon icons are mapped (HUD slot and cards)."
parent: task-597-arc-turret
kind: task
status: in-progress
---
# Arc turret: placed turret dealing area damage, electric look: bp

- goal: Import the arc turret icon and map it wherever weapon icons are mapped (HUD slot and cards).
- agent: bp
- depends_on: task-597-03-icon-image
- inputs: wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: With the arc turret owned, its HUD slot shows the icon, not the name fallback; its new-weapon card shows the same icon; widgets compile with no error.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T08:17:58Z
- waiting_for: none
- result: open

## Relations
- [[task-597-arc-turret]] — parent global task.
