---
id: task-586-01-image-paths-rules
description: "Executor: write the image-by-path rule for executor, relay and critic in the rule nodes and Claude files"
parent: task-586-image-sheets-by-path
kind: task
status: done
---
# Planches d'images passées par chemin cliquable, critiques qui lisent les fichiers: executor

- goal: write the image-by-path rule for executor, relay and critic in the rule nodes and Claude files
- agent: executor
- depends_on: none
- inputs: agent-executor (vault/reference/agents/agent-executor.md), execution-protocol (vault/reference/agents/execution-protocol.md), agent-style-guide (vault/reference/agents/agent-style-guide.md), agent-art (vault/reference/agents/agent-art.md), agent-capture (vault/reference/agents/agent-capture.md), .claude/commands/task.md, CLAUDE.md, .claude/agents/executor.md, .claude/agents/style-guide.md
- expected_output: see done_when
- done_when: Global A1 to A5 pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-586
- usage: included in the executor run of task-586
- runs: 1
- milestone: M2
- started: 2026-11-22T03:52:29Z
- waiting_for: none
- result: A1-A5 pass: image-by-path rule written in agent-executor (output_format, critic), execution-protocol 5.3 and 5.7, executor.md, task.md step 5, CLAUDE.md, agent-style-guide (image_input, Q4 sheet once, per-label verdict) and style-guide.md, agent-art (image_handover) and agent-capture (visual_check); no tool or mod added; lint clean; commit 94291a5c; task-576/577/578 untouched.

## Relations
- [[task-586-image-sheets-by-path]] — parent global task.
