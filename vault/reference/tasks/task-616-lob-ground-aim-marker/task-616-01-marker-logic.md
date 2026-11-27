---
id: task-616-01-marker-logic
description: "Cpp: Single marker replaces the strip and per-weapon circles: cursor distance on the aim line, throw stop rule, range flag, gamepad placement"
parent: task-616-lob-ground-aim-marker
kind: task
status: todo
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles: cpp

- goal: Single marker replaces the strip and per-weapon circles: cursor distance on the aim line, throw stop rule, range flag, gamepad placement
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-ground-aim-zone (vault/reference/tech/systems/combat/sys-ground-aim-zone.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), task-614-lob-ground-aim-zone (vault/reference/tasks/task-614-lob-ground-aim-zone.md)
- expected_output: see done_when
- done_when: Build passes. The component computes one marker (no strip, no per-weapon circle): mouse = cursor world point projected on the aim line, capped at the throw clear distance (rock, ore, walls and cliffs, barrels; robots ignored), no Range cap; gamepad = longest owned Range ahead capped the same way; an in-range or beyond-range state from the longest owned opted-in Range; hidden when dead or no opted-in weapon. Test RogueRigs.Weapons.GroundAimZone updated to these cases and passing (rifle alone hidden; one marker with both weapons; marker at the cursor distance; stopped at the rock face with a robot on the line; beyond-range state past the longest Range; gamepad at Range ahead); RogueRigs.Weapons.Grenade* pass. Red laser code untouched.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
