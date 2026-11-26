---
id: task-603-02-placeholder-blueprint
description: "Bp: Grenade launcher weapon Blueprint with its tinted placeholder grenade."
parent: task-603-grenade-launcher
kind: task
status: in-progress
---
# Grenade launcher: automatic, a bit weaker than the grenade: bp

- goal: Grenade launcher weapon Blueprint with its tinted placeholder grenade.
- agent: bp
- depends_on: task-603-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE launched grenades fly and explode at the smaller Radius.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T13:35:14Z
- waiting_for: none
- result: open

## Relations
- [[task-603-grenade-launcher]] — parent global task.
