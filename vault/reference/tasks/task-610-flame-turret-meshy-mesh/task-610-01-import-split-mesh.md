---
id: task-610-01-import-split-mesh
description: "Agent-3d: extract the owner zip safely, read the mesh, split it into a fixed base and a turning top with their pivots (Q2), import both meshes, the texture and the body material into Unreal, keep the sources"
parent: task-610-flame-turret-meshy-mesh
kind: task
status: in-progress
---
# Flame turret: owner Meshy mesh replaces the placeholder, top turns toward the target: agent-3d

- goal: extract the owner zip safely, read the mesh, split it into a fixed base and a turning top with their pivots (Q2), import both meshes, the texture and the body material into Unreal, keep the sources
- agent: agent-3d
- depends_on: none
- inputs: flame-turret (vault/reference/gdd/weapons/flame-turret.md), art-style-guide (vault/reference/gdd/art-audio/art-style-guide.md), bp-flame-turret (vault/reference/tech/blueprints/player/bp-flame-turret.md), C:/Users/soumo/Downloads/Meshy_AI_Rusty_Paint_Cannon_20261127_texture_fbx.zip, Art/Source/flame-turret-icon/mesh-reference/
- expected_output: see done_when
- done_when: the zip is extracted into its own new empty directory and nothing from it was executed; triangle count, bounds, UVs and material slots are written in the subtask result and the count fits the asset rules; two static meshes are imported under the project conventions: the base with its pivot at the floor centre and the top with its pivot on the vertical axis at the tripod/top junction (Q2), the top turning in place around Z without leaving the tripod; both use a material built from the Meshy texture; the nozzle tip position relative to the top pivot and the junction height are written in the result; forward axis = nozzle direction; the source FBX and PNG (and the split sources if any) are kept under Art/Source as "keep".
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T17:02:14Z
- waiting_for: none
- result: open

## Relations
- [[task-610-flame-turret-meshy-mesh]] — parent global task.
