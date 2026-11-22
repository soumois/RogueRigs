---
id: task-592-01-art-self-review-rule
description: "Executor: align agent-art and any node still asking the executor to self-review generated images with executor.md step 5"
parent: task-592-art-no-self-review
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T04:23:43Z
- waiting_for: none
- result: open

## Relations
- [[task-592-art-no-self-review]] — parent global task.
