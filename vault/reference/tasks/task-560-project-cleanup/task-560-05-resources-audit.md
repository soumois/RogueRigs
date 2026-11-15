---
id: task-560-05-resources-audit
description: "Bp: inventory of unused and duplicated resources in Content/, Art/Source/ and other asset folders, after the code cleanup"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: bp

- goal: inventory of unused and duplicated resources in Content/, Art/Source/ and other asset folders, after the code cleanup
- agent: bp
- depends_on: task-560-04-cpp-dedup-world-ui
- inputs: blueprints-index (vault/reference/tech/blueprints/blueprints-index.md), pipelines-index (vault/reference/tech/pipelines/pipelines-index.md), asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), editor-workflow (vault/reference/tech/conventions/editor-workflow.md)
- expected_output: see done_when
- done_when: The subtask result holds the inventory: each unused asset or file with how its absence of references was checked, each duplicate group with the asset kept as shared, and each doubtful item with why it is kept (Q1, Q2). Nothing deleted yet.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T06:23:19Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
