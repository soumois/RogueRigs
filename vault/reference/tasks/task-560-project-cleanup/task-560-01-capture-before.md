---
id: task-560-01-capture-before
description: "Capture: reference -game capture of L_ArenaM1 before any change"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: capture

- goal: reference -game capture of L_ArenaM1 before any change
- agent: capture
- depends_on: none
- inputs: tool-capture (vault/reference/tech/pipelines/tool-capture.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: One -game run of L_ArenaM1 on the current master, captures saved with their paths in the subtask result: R1 miner with its weapons firing; R2 several robot types on screen; R3 terrain, rocks and barrels; R4 an objective item; R5 the full HUD.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T05:25:08Z
- waiting_for: none
- result: Before capture, 2 launches (first lacked the console and the plain chaser). Frames in Saved/Captures/t560_before/ (cA_00-01, cB_00, cC_00, cD_00, contact_sheet.png), forced -RRSecondaryObjective=3. R1 miner firing (cA, cB; damage numbers pushed 3) seen; R2 heavy, shooter, chaser, shield chaser V2, kamikaze seen (cA_00); R3 terrain, rocks, special barrels seen (cB_00, cD_00); R4 objective console with hack zone seen (cC_00); R5 full HUD seen (all frames). Baseline load warning present: USimpleConstructionScript FixupRootNodeParentReferences CollisionSphere/ShotMesh.

## Relations
- [[task-560-project-cleanup]] — parent global task.
