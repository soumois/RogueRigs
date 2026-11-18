---
id: task-561-02-doc
description: "Doc: Update sys-aim-indicator to the red laser sight and its end dot."
parent: task-561-aim-laser-red-sight
kind: task
status: done
---
# Aim laser becomes a thin red laser sight with an end dot: doc

- goal: Update sys-aim-indicator to the red laser sight and its end dot.
- agent: doc
- depends_on: task-561-01-preview
- inputs: sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md)
- expected_output: see done_when
- done_when: sys-aim-indicator describes the red colour, widths, opacity and the end dot as built, matching aim-indicator; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-561
- usage: included in the executor run of task-561
- runs: 1
- milestone: M2
- started: 2026-11-18T07:19:12Z
- waiting_for: none
- result: sys-aim-indicator rewritten to the red laser sight as built (glow and core planes, values, end dot, barrel body stop, rr.Debug.AimAtBlock, verified captures), matching aim-indicator; bp-aim-laser-material colour line updated (was lime), bp-blob-shadow-material notes the dot reuse; lint clean; commit 7be73602.

## Relations
- [[task-561-aim-laser-red-sight]] — parent global task.
