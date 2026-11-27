---
id: task-606-01-import-mesh
description: "Agent-3d: extract the owner zip safely, check and clean the mesh, import mesh, texture and material into Unreal, keep the sources"
parent: task-606-grenade-meshy-mesh
kind: task
status: done
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight: agent-3d

- goal: extract the owner zip safely, check and clean the mesh, import mesh, texture and material into Unreal, keep the sources
- agent: agent-3d
- depends_on: none
- inputs: C:/Users/soumo/Downloads/Meshy_AI_Rusty_Teal_Grenade_20261127_texture_fbx.zip, asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), agent-3d (vault/reference/agents/agent-3d.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), color-code (vault/reference/gdd/art-audio/color-code.md), grenade (vault/reference/gdd/weapons/grenade.md)
- expected_output: see done_when
- done_when: The zip was extracted in a new empty directory and nothing from it was run; the static mesh, its texture and a material from the texture exist in Unreal under the project conventions; triangle count, bounds and pivot read in the editor and written in the subtask result, triangle count within the project asset rules; source FBX and PNG (and any cleaned FBX) kept in Art/Source/<asset>/ and labelled keep; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-606
- usage: included in the executor run of task-606
- runs: 1
- milestone: M2
- started: 2026-11-27T16:30:21Z
- waiting_for: none
- result: Zip extracted in a new empty scratchpad directory, nothing run from it. Sources kept (keep) in Art/Source/grenade-meshy/ (FBX 3096 tris, PNG 2048x2048). Tools/art/blender/grenade_meshy.py: uniform scale to 32 cm longest side, pivot at bounds centre, no decimation (3096 tris, under the 4000 ceiling chosen for this small one-at-a-time prop; no grenade budget in asset-pipeline), FBX written with scene scale 0.01 (factory metre scene gave 3200 uu). Tools/unreal/import_grenade_mesh.py (headless, rerunnable): /Game/RogueRigs/Art/Grenade/SM_Grenade read back tris 3096, verts 2442, bounds (-15.0,-10.4,-16.0)..(15.0,10.4,16.0) i.e. 30.0 x 20.9 x 32.0 uu, pivot centre, no collision built, one slot M_Grenade (BaseColorTex = T_Grenade_BaseColor 2048x2048, Roughness 0.7, Metallic 0). Commits dc9615b8, d4c5aa31.

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
