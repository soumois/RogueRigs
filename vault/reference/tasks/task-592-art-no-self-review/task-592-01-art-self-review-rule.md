---
id: task-592-01-art-self-review-rule
description: "Executor: align agent-art and any node still asking the executor to self-review generated images with executor.md step 5"
parent: task-592-art-no-self-review
kind: task
status: done
---
# Images générées : plus d'auto-relecture par l'exécuteur, le critique style-guide seul juge: executor

- goal: align agent-art and any node still asking the executor to self-review generated images with executor.md step 5
- agent: executor
- depends_on: none
- inputs: agent-art (vault/reference/agents/agent-art.md), agent-style-guide (vault/reference/agents/agent-style-guide.md), agent-executor (vault/reference/agents/agent-executor.md), .claude/agents/executor.md, task-586-image-sheets-by-path (vault/reference/tasks/task-586-image-sheets-by-path.md)
- expected_output: see done_when
- done_when: A1 to A4 of the global pass: agent-art and every agent or rule node that mentions a self-review of generated images agree that style-guide is the only style judge; executor.md step 5 unchanged in meaning; own game captures still read for functional checks; lint clean; one commit by explicit path; task-576/577/578 untouched.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-592
- usage: included in the executor run of task-592
- runs: 1
- milestone: M2
- started: 2026-11-22T04:23:43Z
- waiting_for: none
- result: agent-art: description, definition_of_done (style-guide review then owner validation, no self-review), new no_self_review field (no candidate opened to judge it; file check without reading allowed; game captures still read per agent-executor self_check), image_handover aligned. Checked agent-executor, execution-protocol, agent-style-guide, agent-text, agent-3d, art-3d-lessons, kie-image-workflow, .claude/agents/executor.md and style-guide.md: none asks the executor to judge its own images or texts; executor.md unchanged. Old self-review sections in gdd art-prompts-* nodes are history, left untouched. Lint clean; task-576/577/578 untouched.

## Relations
- [[task-592-art-no-self-review]] — parent global task.
