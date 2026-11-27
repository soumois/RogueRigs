---
id: task-616-04-doc
description: "Doc: Doc of the ground aim marker"
parent: task-616-lob-ground-aim-marker
kind: task
status: done
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles: doc

- goal: Doc of the ground aim marker
- agent: doc
- depends_on: task-616-03-capture
- inputs: sys-ground-aim-zone (vault/reference/tech/systems/combat/sys-ground-aim-zone.md), bp-ground-aim-zone-material (vault/reference/tech/blueprints/fx/bp-ground-aim-zone-material.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-player (vault/reference/tech/systems/core/sys-player.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md)
- expected_output: see done_when
- done_when: sys-ground-aim-zone and bp-ground-aim-zone-material describe the marker (geometry, gamepad, range state, look values, test, captures) with no strip or landing circle left; sys-player documents the gamepad virtual cursor (stick deflection to distance) and sys-weapons the gamepad throw at it; sys-aim-indicator and sys-weapons mentions of the zone match the marker (the landing query is documented or noted as removed, as shipped); the aim-indicator Ground aim marker line gets a short Shipped note if the shipped values differ; ids kept; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-616
- usage: included in the executor run of task-616
- runs: 1
- milestone: M2
- started: 2026-11-27T18:37:27Z
- waiting_for: none
- result: Done. sys-ground-aim-zone rewritten for the marker (geometry, gamepad, range state, look values, test, captures; no strip or circle left), bp-ground-aim-zone-material (reused unchanged, Shape 0 strip branch unused, pushed values), sys-player-input-aim (gamepad virtual cursor) with its sys-player gloss, sys-weapons (opt-in, GetGroundAimLanding noted removed, gamepad throw at the virtual cursor), sys-aim-indicator relation gloss. aim-indicator gdd unchanged: shipped values match its Ground aim marker line. Ids kept; lint clean. Budget ALERT at task-616-03: over the standard budget (1.52 M units at 69 turns) mainly from 4 extra capture launches lost to a screenshot quirk (with-UI rr.Debug.Shots files with prefixes c* never written).

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
