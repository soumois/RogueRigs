---
id: task-584-01-relay-rule-context-command
description: "Executor: write the fresh-executor-after-owner-wait rule in the rule nodes and Claude files, with the relay's one-command context reading"
parent: task-584-fresh-executor-after-owner-wait
kind: task
status: in-progress
---
# Exécuteur neuf après une attente de l'owner (tâche complexe ou contexte trop lourd): executor

- goal: write the fresh-executor-after-owner-wait rule in the rule nodes and Claude files, with the relay's one-command context reading
- agent: executor
- depends_on: none
- inputs: agent-executor (vault/reference/agents/agent-executor.md), execution-protocol (vault/reference/agents/execution-protocol.md), orchestrator-runbook (vault/reference/agents/orchestrator-runbook.md), .claude/commands/task.md, CLAUDE.md, .claude/agents/executor.md, task-508-workflow-back-to-old (vault/reference/tasks/task-508-workflow-back-to-old.md)
- expected_output: see done_when
- done_when: Global A1 to A5 pass; the context command was run on executor ae0fcb25 and its output quoted in result.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-22T03:48:39Z
- waiting_for: none
- result: open

## Relations
- [[task-584-fresh-executor-after-owner-wait]] — parent global task.
