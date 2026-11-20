---
id: task-564-04-doc
description: "Doc: color-code elite row and bp nodes"
parent: task-564-elite-own-colours
kind: task
status: done
---
# Elites: own main colour each: doc

- goal: color-code elite row and bp nodes
- agent: doc
- depends_on: task-564-03-capture
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md), objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: color-code has one row per elite with the picked colour (owner 2026-11-20); bp-* nodes of the elite materials updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-564
- usage: included in the executor run of task-564
- runs: 1
- milestone: M2
- started: 2026-11-20T11:54:13Z
- waiting_for: none
- result: color-code: rows Elite heavy (bordeaux) and Elite shooter (copper), owner 2026-11-20; bp-heavy and bp-shooter elite_564_02, bp-robot-meshy-material elite_tint_564, sys-objectives-elite shooter VisualScale 1.75; lint clean. Not changed (gdd, not listed): objective-variants still says 'Shown 1.5 x' for both elites.

## Relations
- [[task-564-elite-own-colours]] — parent global task.
