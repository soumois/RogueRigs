---
id: task-610-04-doc
description: "Agent-doc: update bp-flame-turret, sys-turret if the C++ changed, the flame-turret gdd node and the vault node listing the kept mesh files"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: done
---
# Flame turret: owner Meshy mesh replaces the placeholder, top turns toward the target: agent-doc

- goal: update bp-flame-turret, sys-turret if the C++ changed, the flame-turret gdd node and the vault node listing the kept mesh files
- agent: agent-doc
- depends_on: task-610-03-capture
- inputs: bp-flame-turret (vault/reference/tech/blueprints/player/bp-flame-turret.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), flame-turret (vault/reference/gdd/weapons/flame-turret.md)
- expected_output: see done_when
- done_when: bp-flame-turret describes the two meshes, their pivots, the material, the head and apex placement and the setup script; sys-turret describes any C++ change; flame-turret matches what shipped; the kept FBX, PNG and split source paths are listed in a vault node by appending (tasks 606 and 609 may also append to it, never rewrite their lines); lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-610
- usage: included in the executor run of task-610
- runs: 1
- milestone: M2
- started: 2026-11-27T17:13:56Z
- waiting_for: none
- result: bp-flame-turret rewritten for the swap (FlameBaseMesh / FlameTopMesh, pivots, M_FlameTurretBody, HeadPivot and Muzzle apex (44.79, 0.99, 50), setup and import scripts, tests and capture paths); owner-meshy-meshes: flame turret section appended after the grenade and arc turret ones, which are untouched (kept FBX, PNG, script, outputs, Unreal assets); flame-turret: vfx_sfx body line and mesh size phrase match what shipped (nozzle at the placeholder height 50, 74 cm tall), relation to owner-meshy-meshes. sys-turret unchanged: no C++ system change (only the StartLoadoutRifleOnly test expectations). Lint clean (warnings only on task description lengths). Commit of the doc nodes before this closing.

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
