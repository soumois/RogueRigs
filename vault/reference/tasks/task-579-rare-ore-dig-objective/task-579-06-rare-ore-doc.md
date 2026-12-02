---
id: task-579-06-rare-ore-doc
description: "Doc: sys and bp nodes of the rare ore objective created"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
---
# New secondary objective: rare ore veins dug and picked up: doc

- goal: sys and bp nodes of the rare ore objective created
- agent: doc
- depends_on: task-579-05-rare-ore-capture
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: sys-* and bp-* nodes describe the rare ore objective, its placement, pickup and meshes as built (including how the crew-built meshes are made and can be regenerated; art-prompts-rare-ore no longer says the meshes come from Meshy) and are linked from their indexes; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-579
- usage: included in the executor run of task-579
- runs: 1
- milestone: M2
- started: 2026-12-02T11:55:30Z
- waiting_for: none
- result: Commit 1e84c064a: new sys-objectives-rare-ore and bp-pickup-rare-ore-shard, linked from sys-objectives and blueprints-fx-index; sys-objectives-secondary draw restored; art-prompts-rare-ore crew-built meshes (443/118 tris, materials) and regeneration (rare_ore.py then import_rare_ore_mesh.py), no Meshy; color-code beacon row without rare ore, rare ore row crystals out of the rock; objective-variants likewise; global A2 without beacon. Lint clean.

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
