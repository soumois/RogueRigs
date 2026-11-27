---
id: task-613-03-doc
description: "Doc: Doc of the grenade as an auto weapon"
parent: task-613-grenade-auto-weapon
kind: task
status: in-progress
---
# Grenade becomes an auto weapon: 50 damage, 1 grenade, reload 2.5 s: doc

- goal: Doc of the grenade as an auto weapon
- agent: doc
- depends_on: task-613-02-capture
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md), grenade (vault/reference/gdd/weapons/grenade.md)
- expected_output: see done_when
- done_when: The sys and bp nodes describe the grenade as an auto weapon and the click-weapon set without it; the grenade gdd node matches what shipped; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:47:12Z
- waiting_for: none
- result: open

## Relations
- [[task-613-grenade-auto-weapon]] — parent global task.
