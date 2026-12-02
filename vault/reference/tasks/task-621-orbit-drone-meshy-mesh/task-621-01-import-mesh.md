---
id: task-621-01-import-mesh
description: "Agent-3d: close task-619, extract the owner zip safely, scale and pivot the robot mesh headless (Q2), import mesh, texture and material, keep sources."
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: in-progress
---
# Escort drones: owner Meshy robot mesh replaces the white placeholder discs: agent-3d

- goal: close task-619 on the owner go (this mesh), extract the owner zip safely, read the mesh, scale and pivot it (Q2) with the front on the forward axis through a rerunnable headless Blender script, import the mesh, texture and material into Unreal headless, keep the sources
- agent: agent-3d
- depends_on: none
- inputs: task-619-orbit-drone-mesh-reference (vault/reference/tasks/task-619-orbit-drone-mesh-reference.md), orbit-drones (vault/reference/gdd/weapons/orbit-drones.md), bp-orbit-drones (vault/reference/tech/blueprints/player/bp-orbit-drones.md), owner-meshy-meshes (vault/reference/tech/pipelines/owner-meshy-meshes.md), asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), C:/Users/soumo/Downloads/Meshy_AI_Rusty_Space_Hopper_20261202_texture.zip, Art/Source/orbit-drones-icon/mesh-reference/
- expected_output: see done_when
- done_when: first, task-619-01-mesh-reference-image then task-619-orbit-drone-mesh-reference are closed as done with task-next.js (owner go = this mesh, 2026-12-02); the zip is extracted into its own new empty directory and nothing from it was executed; triangle count, bounds, UVs and material slots are written in the subtask result and the count fits the asset rules for a unit shown three or more times at once (reduced if not); one static mesh is imported under the project conventions with its largest width seen from above 60 uu, height to scale, pivot at the robot centre, upright, front of the robot (face or visor) on +X (Q2), the 0.01 scene unit fix of task-606 kept; it uses a material built from the Meshy texture as delivered (Q3); the source FBX and PNG are kept under Art/Source as "keep"; both scripts rerun headless without a manual step.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-12-02T13:27:28Z
- waiting_for: none
- result: open

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
