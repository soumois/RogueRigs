---
id: task-570-03-doc
description: "Doc: sys-grid-deposits vein shape"
parent: task-570-duskite-vein-chaotic-shape
kind: task
status: done
---
# Duskite veins: chaotic grouping, not a straight line: doc

- goal: sys-grid-deposits vein shape
- agent: doc
- depends_on: task-570-02-capture
- inputs: sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md)
- expected_output: see done_when
- done_when: sys-grid-deposits describes the chaotic vein shape; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-570
- usage: included in the executor run of task-570
- runs: 1
- milestone: M2
- started: 2026-11-20T15:12:10Z
- waiting_for: none
- result: f5d5ea6a: sys-grid-deposits veins bullet rewritten for the chaotic clump (growth rule, slide, span rule, before/after figures on 4 layouts, capture, tests) and the logged sample line updated; lint clean.

## Relations
- [[task-570-duskite-vein-chaotic-shape]] — parent global task.
