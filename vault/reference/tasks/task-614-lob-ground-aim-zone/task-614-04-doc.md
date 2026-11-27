---
id: task-614-04-doc
description: "Doc: Doc of the ground aim zone"
parent: task-614-lob-ground-aim-zone
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:59:11Z
- waiting_for: none
- result: open

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
