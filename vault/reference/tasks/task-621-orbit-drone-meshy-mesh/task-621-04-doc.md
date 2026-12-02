---
id: task-621-04-doc
description: "Agent-doc: update bp-orbit-drones, sys-weapons if the C++ changed, the orbit-drones gdd node, and append the escort drone section to owner-meshy-meshes"
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: done
---
# Escort drones: owner Meshy robot mesh replaces the white placeholder discs: agent-doc

- goal: update bp-orbit-drones, sys-weapons if the C++ changed, the orbit-drones gdd node, and append the escort drone section to owner-meshy-meshes
- agent: agent-doc
- depends_on: task-621-03-capture
- inputs: bp-orbit-drones (vault/reference/tech/blueprints/player/bp-orbit-drones.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), orbit-drones (vault/reference/gdd/weapons/orbit-drones.md), owner-meshy-meshes (vault/reference/tech/pipelines/owner-meshy-meshes.md)
- expected_output: see done_when
- done_when: bp-orbit-drones lists the new mesh, material, scale and setup script; sys-weapons is updated only if the C++ changed; orbit-drones vfx_sfx describes the in-game robot and no longer calls it a placeholder disc; owner-meshy-meshes has a new appended section for the escort drone (source, scripts, outputs, Unreal assets) and earlier sections are untouched; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-621
- usage: included in the executor run of task-621
- runs: 1
- milestone: M2
- started: 2026-12-02T14:06:43Z
- waiting_for: none
- result: bp-orbit-drones rewritten (SM_OrbitDrone, M_OrbitDrone, DroneScale 1, setup and import scripts, white disc unused, task-621 captures and owner go); orbit-drones: vfx_sfx already written at confirmation, mesh_reference now points to the imported mesh (task-621), relation gloss updated; owner-meshy-meshes: new appended Escort drone section (source, script, output, Unreal assets), earlier sections untouched, description and relations extended; sys-weapons unchanged (no C++ change). Integration test RogueRigs.Integration.StartLoadoutRifleOnly passes. Lint clean.

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
