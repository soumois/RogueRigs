---
id: task-621-01-import-mesh
description: "Agent-3d: close task-619, extract the owner zip safely, scale and pivot the robot mesh headless (Q2), import mesh, texture and material, keep sources."
parent: task-621-orbit-drone-meshy-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-621
- usage: included in the executor run of task-621
- runs: 1
- milestone: M2
- started: 2026-12-02T13:27:28Z
- waiting_for: none
- result: task-619-01 and task-619 closed done (owner go = this mesh). Zip extracted with unzip -j into new empty Art/Source/orbit-drone-meshy/ (keep: FBX + PNG), nothing run from it. As delivered: 6113 triangles, 0.949 x 0.589 x 0.382 m, one object, 27 loose parts, one slot (Material.001), UV0 UVMap, texture 2048 x 2048, front (teal visor band with vents) on -Y. Tools/art/blender/orbit_drone_meshy.py (headless, defaults --yaw 90 --width 60 --max-tris 3000, 0.01 scene unit fix): front turned to +X, largest top width 60 cm, pivot bounds centre, decimated to 2939 triangles (3000 = budget of chaser/shooter/kamikaze, units shown many times; preview checked, shape kept). Art/Meshes/orbit-drone/SM_OrbitDrone.fbx (37.2 x 60.0 x 24.1 cm), T_OrbitDrone_BaseColor.png (unchanged), report. Tools/unreal/import_orbit_drone_mesh.py (headless, rerunnable): /Game/RogueRigs/Art/OrbitDrone/SM_OrbitDrone (bounds +-18.6/+-30/+-12.1, 2939 tris, no collision), T_OrbitDrone_BaseColor, M_OrbitDrone (BaseColorTex, Roughness 0.7, Metallic 0).

## Relations
- [[task-621-orbit-drone-meshy-mesh]] — parent global task.
