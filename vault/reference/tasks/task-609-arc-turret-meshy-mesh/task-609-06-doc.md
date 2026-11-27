---
id: task-609-06-doc
description: "Agent-doc: update bp-arc-turret, sys-turret, the arc-turret gdd node and the vault node listing the kept arc turret mesh files"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: in-progress
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-doc

- goal: update bp-arc-turret, sys-turret, the arc-turret gdd node and the vault node listing the kept arc turret mesh files
- agent: agent-doc
- depends_on: task-609-05-capture
- inputs: bp-arc-turret (vault/reference/tech/blueprints/player/bp-arc-turret.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), arc-turret (vault/reference/gdd/weapons/arc-turret.md)
- expected_output: see done_when
- done_when: bp-arc-turret describes the new mesh, the two materials, the flash and the orb origin and the setup script; sys-turret describes the C++ flash and origin; arc-turret matches what shipped; the kept FBX and PNG paths are listed in a vault node (appended, not rewritten if task-606 also wrote there); lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:00:28Z
- waiting_for: none
- result: open

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
