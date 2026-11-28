---
id: task-617-03-doc
description: "Doc: Doc of the crosshair texture marker"
parent: task-617-ground-aim-crosshair-texture
kind: task
status: done
---
# Ground aim marker: the owner crosshair texture, black transparent, at least three times larger: doc

- goal: Doc of the crosshair texture marker
- agent: doc
- depends_on: task-617-02-capture
- inputs: sys-ground-aim-zone (vault/reference/tech/systems/combat/sys-ground-aim-zone.md), bp-ground-aim-zone-material (vault/reference/tech/blueprints/fx/bp-ground-aim-zone-material.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: sys-ground-aim-zone and bp-ground-aim-zone-material describe the texture, its import script, the size and the transparency as built (values provisional, owner 2026-11-27); the aim-indicator Ground aim marker line and the color-code row match what was built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-617
- usage: included in the executor run of task-617
- runs: 1
- milestone: M2
- started: 2026-11-28T11:52:04Z
- waiting_for: none
- result: sys-ground-aim-zone, bp-ground-aim-zone-material (texture T_GroundAimCrosshair and its import script, Shape 2, parameters) and the aim-indicator Look part (owner image listed, ring kept, crosshair in teal) written as built, values provisional owner 2026-11-27/28; color-code row checked (updated in da79eb0f5). Lint clean except the older aim-indicator description length warning.

## Relations
- [[task-617-ground-aim-crosshair-texture]] — parent global task.
