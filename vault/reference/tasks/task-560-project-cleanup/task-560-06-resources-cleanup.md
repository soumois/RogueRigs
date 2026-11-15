---
id: task-560-06-resources-cleanup
description: "Bp: delete the unused resources and merge the duplicate groups of the inventory"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: bp

- goal: delete the unused resources and merge the duplicate groups of the inventory
- agent: bp
- depends_on: task-560-05-resources-audit
- inputs: blueprints-index (vault/reference/tech/blueprints/blueprints-index.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), editor-workflow (vault/reference/tech/conventions/editor-workflow.md)
- expected_output: see done_when
- done_when: Every unused item of the inventory removed (untracked art files only after the vault check); every duplicate group merged with users repointed and redirectors fixed up; no new missing-reference warning when opening every map in use and cooking or launching -game; editor and game build; all automation tests pass; the unrelated working-tree changes are untouched.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T06:29:43Z
- waiting_for: none
- result: Commit de88f848. Merges first (headless editor Python): SM_ConsoleBase slot OtherOrange MI_ConsoleLampOther -> MI_ConsoleLampAntenna; SM_HealChunk_01..03 slot crystal_bright MI_HealChunk_Bright -> MI_HealCrystal_Bright (read back after save); BP_ArenaGrid compiled and resaved (drops the removed OreMaterial/HealOreMaterial values, so MI_GB_Ore and MI_GB_HealOre lost their last referencer). Asset registry dumped again and reachability recomputed: 245 packages unused (the 241 of the inventory plus MI_ConsoleLampOther, MI_HealChunk_Bright, MI_GB_Ore, MI_GB_HealOre), deleted with git rm while the editor was closed (no referencer outside the deleted set, so no reference to fix and no redirector created; none existed before). /Game/Characters and /Game/LevelPrototyping are gone. Art: the 25 duplicate copies of the inventory removed (md5 re-checked equal to the kept file before removal); vault references repointed by the doc subtask. Checks: headless load of L_MainMenu, L_ArenaM1, L_GenTest (MapCheck 0 errors 0 warnings each) and of BP_ArenaGrid, BP_ObjectiveConsole, BP_ArmoredCrate, BP_BlackBox, WBP_Intermission, WBP_HUD (compiled): no missing-reference or load warning, only the pre-existing BP_ShotgunPellet ShotMesh/CollisionSphere fixup warning; no code change since 04 (editor and game builds of 04 stand); full suite 314/315 (pre-existing LightHalo only). Unrelated owner changes (CLAUDE.md, L_ArenaM1 external actor FH81JKL9, usage-snapshot.json, HOW_TO_PLAY.md) untouched and not committed.

## Relations
- [[task-560-project-cleanup]] — parent global task.
