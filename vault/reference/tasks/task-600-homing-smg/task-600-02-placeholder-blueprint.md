---
id: task-600-02-placeholder-blueprint
description: "Bp: Homing SMG weapon Blueprint, its bullet look and the simple lock marker."
parent: task-600-homing-smg
kind: task
status: in-progress
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: bp

- goal: Homing SMG weapon Blueprint, its bullet look and the simple lock marker.
- agent: bp
- depends_on: task-600-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE lock markers show on the locked robots and bullets curve to them.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T12:27:42Z
- waiting_for: none
- result: open

## Relations
- [[task-600-homing-smg]] — parent global task.
