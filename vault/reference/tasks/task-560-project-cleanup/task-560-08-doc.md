---
id: task-560-08-doc
description: "Doc: update the vault for every removed or merged item"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: doc

- goal: update the vault for every removed or merged item
- agent: doc
- depends_on: task-560-07-capture-after
- inputs: agent-doc (vault/reference/agents/agent-doc.md), code-review-m1 (vault/reference/tech/conventions/code-review-m1/code-review-m1.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), code-review-m1-hooks (vault/reference/tech/conventions/code-review-m1/code-review-m1-hooks.md), systems-index (vault/reference/tech/systems/systems-index.md), blueprints-index (vault/reference/tech/blueprints/blueprints-index.md), pipelines-index (vault/reference/tech/pipelines/pipelines-index.md), sys-automation-tests (vault/reference/tech/systems/tools/sys-automation-tests.md)
- expected_output: see done_when
- done_when: Every sys-*, bp-*, pipeline and asset node that named a removed or merged class, Blueprint, asset or file is updated; new shared classes are documented in the sys node of their system; code-review-m1 items fixed here are marked done with the task id; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T06:40:13Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
