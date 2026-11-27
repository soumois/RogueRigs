---
id: task-609-06-doc
description: "Agent-doc: update bp-arc-turret, sys-turret, the arc-turret gdd node and the vault node listing the kept arc turret mesh files"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-609
- usage: included in the executor run of task-609
- runs: 1
- milestone: M2
- started: 2026-11-27T17:00:28Z
- waiting_for: none
- result: Doc (commit in task-609-06): bp-arc-turret (new mesh, body and orb materials with values, flash defaults, Muzzle at the orb centre, setup scripts, verified frames), sys-turret (C++ orb flash, arc origin = Muzzle, test .OrbFlash), owner-meshy-meshes arc turret section appended after the grenade (kept FBX and PNG, scripts, outputs, Unreal assets). The arc-turret gdd vfx_sfx written at confirmation already matches what shipped; not edited. Lint clean (0 problems). Budget ALERT carried from task-609-04/05 (cause in their results).

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
