---
id: task-621-04-doc
description: "Agent-doc: update bp-orbit-drones, sys-weapons if the C++ changed, the orbit-drones gdd node, and append the escort drone section to owner-meshy-meshes"
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T14:06:43Z
- waiting_for: none
- result: open

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
