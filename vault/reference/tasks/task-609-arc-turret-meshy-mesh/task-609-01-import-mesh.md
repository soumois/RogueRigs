---
id: task-609-01-import-mesh
description: "Agent-3d: extract the owner zip safely, read and import the mesh, texture and body material, separate the orb per Q2, keep the sources."
parent: task-609-arc-turret-meshy-mesh
kind: task
status: in-progress
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-3d

- goal: extract the owner zip safely, read the mesh (sections, UVs, triangles, bounds), import mesh, texture and body material into Unreal, separate the orb per Q2, keep the sources
- agent: agent-3d
- depends_on: none
- inputs: arc-turret (vault/reference/gdd/weapons/arc-turret.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), C:/Users/soumo/Downloads/Meshy_AI_Rustbolt_Beacon_20261127_texture_fbx.zip, Art/Source/arc-turret-icon/mesh-reference/
- expected_output: see done_when
- done_when: the mesh and its texture are imported under the project conventions; triangle count, bounds, UVs and material slots are written in the subtask result and the count fits the asset rules; the body material uses the Meshy texture with the baked blue haze around the orb and its socket removed or dimmed; the orb is a separate material slot or a separate orb mesh, with its centre position relative to the pivot written in the result (Q2); pivot at the base centre; the source FBX and PNG are kept under Art/Source as "keep"; nothing from the zip was executed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:42:43Z
- waiting_for: none
- result: open

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
