---
id: task-578-02-special-barrel-mesh-import
description: "3d: owner Meshy mesh of the explosive object cleaned and imported"
parent: task-578-special-barrel-new-mesh
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-578
- usage: included in the executor run of task-578
- runs: 1
- milestone: M2
- started: 2026-11-21T16:36:18Z
- waiting_for: none
- result: Owner Meshy zip kept in Art/Source/special-barrel/; Tools/art/blender/special_barrel_meshy.py applies his four corrections (mirror of the face opposite the sign, mirror of the fading-strap face, orange of proposal C, lighter metal edges) and his lamp addition (own slot, 'la lumière blanc doit être sur un materiel à part, on va la faire clignoter d'une couleur orange'); SM_SpecialBarrel.fbx 21,784 tris (15,503 in, mirror cuts), 73.4 x 69.7 x 95.2 cm, bottom-centre pivot, sign face -X; imported with T_SpecialBarrel_BaseColor, M_SpecialBarrel, MI_SpecialBarrel_Lamp (Tools/unreal/import_special_barrel_mesh.py); node special-barrel-mesh. Triangle budget open (none set), kept without decimation. Budget ALERT at 01 closing: the run spans the proposals, a resume for the pick, the turnaround and its refused correction, then the mesh corrections.

## Relations
- [[task-578-special-barrel-new-mesh]] — parent global task.
