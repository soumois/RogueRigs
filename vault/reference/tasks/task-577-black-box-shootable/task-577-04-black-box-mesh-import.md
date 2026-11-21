---
id: task-577-04-black-box-mesh-import
description: "3d: owner Meshy mesh of the black box cleaned and imported"
parent: task-577-black-box-shootable
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T16:50:51Z
- waiting_for: none
- result: Done (c563616d). Owner zip kept in Art/Source/black-box/. Tools/art/blender/black_box_meshy.py: lamp head +Y half (all white, owner image 1) replaced by the mirror of the nozzle-side half (dark housing and lens, image 2), 49 verts welded; pink faces to slot chip (38: both data slots, image 3, and the side eye) and head lenses to slot lamp (30); uniform scale 1.359 to 130 x 120.6 x 71.1 cm, bottom-centre pivot. 15,071 tris (14,473 in), 737 open edges (719 in the input). Imported headless (Tools/unreal/import_black_box_pod.py): /Game/RogueRigs/Art/BlackBox/SM_BlackBoxPod, M_BlackBoxPod (texture, EmissiveColor x EmissiveStrength for the hit flash), lamp = MI_ObjectiveBeacon (white blink, default), MI_BlackBoxPod_Chip (magenta blink x 6, default, provisional). Renders (temporary) Saved/Scratch/black-box/renders/sheet.png. Node black-box-mesh. Budget ALERT carried.

## Relations
- [[task-577-black-box-shootable]] — parent global task.
