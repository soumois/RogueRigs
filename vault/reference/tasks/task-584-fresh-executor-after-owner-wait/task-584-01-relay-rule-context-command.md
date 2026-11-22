---
id: task-584-01-relay-rule-context-command
description: "Executor: write the fresh-executor-after-owner-wait rule in the rule nodes and Claude files, with the relay's one-command context reading"
parent: task-584-fresh-executor-after-owner-wait
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-584
- usage: included in the executor run of task-584
- runs: 1
- milestone: M2
- started: 2026-11-22T03:48:39Z
- waiting_for: none
- result: Done, commit 0a0f68ec. A1 rule written alike in execution-protocol 5.8, agent-executor (invoked_by, owner_wait), .claude/commands/task.md new step 6, CLAUDE.md Claude-specific, .claude/agents/executor.md step 9: after an owner wait, fresh executor on the same global when complex (family gros or level exploratory) or last-turn context over 120k, else resume; old executor never resumed once a fresh one is launched (provisional, owner 2026-11-22). A2 new vault/scripts/agent-context.js <agent-id> [<global-id>] (transcript, snapshot fallback; thresholds in cost-rates.json freshExecutor). Run on ae0fcb25 with task-577: 'ae0fcb25724a9e808 executor "task-577 black box executor": last turn 447k tokens, peak 447k, 207 turns (transcript) / task-577-black-box-shootable: family gros, level standard / fresh executor (context 447k > 120k; complex: gros/standard)'. A3 owner_wait writes 2-3 sentences of state in the waiting subtask result (task-status.js result=); task-start.js resets a wait-answers global and the brief carries that result. A4 execution-protocol 5.9 and agent-executor budget reworded: no mid-run handover, 120k read only by the relay at an owner wait, not the task-508 handover (no HANDOVER line, task-next.js unchanged). A5 lint clean (pre-existing warnings only), committed by path, task-576/577/578 untouched.

## Relations
- [[task-584-fresh-executor-after-owner-wait]] — parent global task.
