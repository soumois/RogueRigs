---
id: task-560-06-resources-cleanup
description: "Bp: delete the unused resources and merge the duplicate groups of the inventory"
parent: task-560-project-cleanup
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T06:29:43Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
