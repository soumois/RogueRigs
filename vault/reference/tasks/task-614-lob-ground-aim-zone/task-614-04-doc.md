---
id: task-614-04-doc
description: "Doc: Doc of the ground aim zone"
parent: task-614-lob-ground-aim-zone
kind: task
status: done
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: doc

- goal: Doc of the ground aim zone
- agent: doc
- depends_on: task-614-03-capture
- inputs: sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: The sys and bp nodes describe the zone and the per-weapon opt-in; the aim-indicator and color-code gdd nodes match what shipped; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-614
- usage: included in the executor run of task-614
- runs: 1
- milestone: M2
- started: 2026-11-27T17:59:11Z
- waiting_for: none
- result: New sys-ground-aim-zone and bp-ground-aim-zone-material (indexed); sys-weapons gets the opt-in flag and GetGroundAimLanding; sys-aim-indicator links the zone; aim-indicator Ground aim zone gets the shipped notes (strip 40 uu off the miner, emissive at a third, circle may spill past an edge); color-code gets the Ground aim zone row; lint clean (one older description warning on aim-indicator).

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
