---
id: task-578-02-special-barrel-mesh-import
description: "3d: owner Meshy mesh of the explosive object cleaned and imported"
parent: task-578-special-barrel-new-mesh
kind: task
status: in-progress
---
# Special barrel: new explosive object mesh, rules unchanged: 3d

- goal: owner Meshy mesh of the explosive object cleaned and imported
- agent: 3d
- depends_on: task-578-01-special-barrel-look-proposals
- inputs: asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), barrel-asset (vault/reference/tech/pipelines/barrel-asset.md), Art/Source/special-barrel/
- expected_output: see done_when
- done_when: Starts only once the owner's Meshy export is in Art/Source/special-barrel/ (otherwise stop and report waiting for it). The mesh is cleaned, scaled to one grid cell like the barrel and imported in Unreal; files and counts recorded in a vault node.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T16:36:18Z
- waiting_for: none
- result: open

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
