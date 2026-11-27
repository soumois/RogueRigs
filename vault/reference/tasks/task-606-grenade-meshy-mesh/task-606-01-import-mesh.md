---
id: task-606-01-import-mesh
description: "Agent-3d: extract the owner zip safely, check and clean the mesh, import mesh, texture and material into Unreal, keep the sources"
parent: task-606-grenade-meshy-mesh
kind: task
status: todo
---
# Grenade: owner Meshy mesh replaces the teal sphere: agent-3d

- goal: extract the owner zip safely, check and clean the mesh (scale, pivot, orientation, triangle count), import mesh, texture and material into Unreal, keep the sources in Art/Source
- agent: agent-3d
- depends_on: none
- inputs: C:/Users/soumo/Downloads/Meshy_AI_Rusty_Teal_Grenade_20261127_texture_fbx.zip, asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), agent-3d (vault/reference/agents/agent-3d.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), grenade (vault/reference/gdd/weapons/grenade.md)
- expected_output: see done_when
- done_when: The zip was extracted in a new empty directory and nothing from it was run; the static mesh, its texture and a material from the texture exist in Unreal under the project conventions; triangle count, bounds and pivot read in the editor and written in the subtask result, triangle count within the project asset rules; source FBX and PNG (and any cleaned FBX) kept in Art/Source/<asset>/ and labelled keep; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
