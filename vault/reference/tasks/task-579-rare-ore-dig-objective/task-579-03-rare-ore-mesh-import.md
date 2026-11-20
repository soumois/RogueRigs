---
id: task-579-03-rare-ore-mesh-import
description: "3d: owner Meshy meshes of the vein and the shard cleaned and imported"
parent: task-579-rare-ore-dig-objective
kind: task
status: todo
---
# New secondary objective: rare ore veins dug and picked up: 3d

- goal: owner Meshy meshes of the vein and the shard cleaned and imported
- agent: 3d
- depends_on: task-579-02-rare-ore-look-proposals
- inputs: asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), art-3d-lessons (vault/reference/agents/art-3d-lessons.md), Art/Source/rare-ore/
- expected_output: see done_when
- done_when: Starts only once the owner's Meshy exports are in Art/Source/rare-ore/ (otherwise stop and report waiting for them). Both meshes are cleaned, scaled (vein to its wall cell, shard to pickup size) and imported in Unreal; files and counts recorded in a vault node.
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
- [[task-579-rare-ore-dig-objective]] — parent global task.
