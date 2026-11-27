---
id: task-614-01-zone-logic
description: "Cpp: Per-weapon opt-in and the zone geometry: strip end, range split and landing points"
parent: task-614-lob-ground-aim-zone
kind: task
status: in-progress
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: cpp

- goal: Per-weapon opt-in and the zone geometry: strip end, range split and landing points
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), grenade (vault/reference/gdd/weapons/grenade.md), grenade-launcher (vault/reference/gdd/weapons/grenade-launcher.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md)
- expected_output: see done_when
- done_when: A1, A2 and A3 hold in code: the opt-in is set for the grenade and the grenade launcher only; the strip end uses the throw stop rule; each landing point equals the point the weapon's throw uses; build green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:48:21Z
- waiting_for: none
- result: open

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
