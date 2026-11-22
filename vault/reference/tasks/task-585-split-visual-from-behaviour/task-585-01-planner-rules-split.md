---
id: task-585-01-planner-rules-split
description: "Executor: write the visual/behaviour split in the planning rule nodes and Claude files"
parent: task-585-split-visual-from-behaviour
kind: task
status: done
---
# Séparer la partie visuelle de la partie comportement en tâches globales distinctes: executor

- goal: write the visual/behaviour split in the planning rule nodes and Claude files
- agent: executor
- depends_on: none
- inputs: orchestration-protocol (vault/reference/agents/orchestration-protocol.md), agent-planner (vault/reference/agents/agent-planner.md), orchestrator-lessons (vault/reference/agents/orchestrator-lessons.md), request-families (vault/reference/agents/request-families.md), task-spec (vault/reference/agents/task-spec.md), .claude/commands/task.md, CLAUDE.md, .claude/agents/planner.md, task-508-workflow-back-to-old (vault/reference/tasks/task-508-workflow-back-to-old.md)
- expected_output: see done_when
- done_when: Global A1 to A4 pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-585
- usage: included in the executor run of task-585
- runs: 1
- milestone: M2
- started: 2026-11-22T03:51:24Z
- waiting_for: none
- result: Done. Split written in request-families (new section Visual and behaviour split, gros morceau row: no split by size, visual part still split off; how both combine), orchestration-protocol step 1, agent-planner (visual_behaviour_split, family per global), orchestrator-lessons Splitting, task-spec family field; task.md step 0 and CLAUDE.md: relay states one family, planner writes the family per global (task.md 'steps 1 to 6' updated to 1 to 7 after task-584 renumbering). Q3 order: comportement first on current mesh or placeholder, visuel first only when behaviour depends on the new asset. task-508 untouched; lint clean (pre-existing warnings only); task-576/577/578 untouched.

## Relations
- [[task-585-split-visual-from-behaviour]] — parent global task.
