---
id: task-577-04-black-box-mesh-import
description: "3d: owner Meshy mesh of the black box cleaned and imported"
parent: task-577-black-box-shootable
kind: task
status: in-progress
---
# Black box destroyed by shots, readable damage, more space, new look: 3d

- goal: owner Meshy mesh of the black box cleaned and imported
- agent: 3d
- depends_on: task-577-03-black-box-look-proposals
- inputs: asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), Art/Source/black-box/
- expected_output: see done_when
- done_when: Starts only once the owner's Meshy export is in Art/Source/black-box/ (otherwise stop and report waiting for it). The mesh is cleaned, scaled to the 2 × 2 footprint and imported in Unreal; files and counts recorded in a vault node.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T16:50:51Z
- waiting_for: none
- result: open

## Relations
- [[task-577-black-box-shootable]] — parent global task.
