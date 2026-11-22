---
id: task-584-fresh-executor-after-owner-wait
description: "Global task: after an owner wait, a new executor resumes the same global from the vault when the task is complex or its context heavy."
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Exécuteur neuf après une attente de l'owner (tâche complexe ou contexte trop lourd)

- request: Owner decisions 2026-11-22 (relayed by the main session, verbatim), answering three proposals after the cost analysis of tasks 576/577/578 (USD 6.96 / 21.70 / 16.04; executor resumed after every owner wait, context grown to 380-450k, 30 and 33 images read into the executor context, visual and behaviour parts mixed in one global): "* Après une attente de l'owner, lancer un exécuteur neuf - Seulement en cas de tâche complexe ou de contexte trop lourd * Séparer la partie visuelle de la partie comportemen * Envoyer aux critiques les planches d'images, si c'est cliquable oui." Then: "Oui, lance le planner". This global covers point 1 only. Meaning as presented to the owner: after an owner wait, the main session relaunches a fresh executor on the same global task (state read from the vault nodes) instead of resuming the old one, ONLY when the task is complex or the executor context is too heavy; the threshold of "too heavy" was not fixed by the owner (the main session suggested about 200k context). Owner answer 2026-11-22 (relayed by the main session, verbatim): "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)" = the plan and the defaults of Q1, Q2 accepted.
- goal: After any executor stop on an owner wait, the relay decides by a written rule whether to resume the same executor or launch a fresh one on the same global, and a fresh one resumes the work from the vault nodes alone.
- acceptance: A1 the rule nodes (agent-executor, execution-protocol step 5.8), .claude/commands/task.md, the CLAUDE.md Claude-specific section and .claude/agents/executor.md all state the same rule: after an owner wait, fresh executor on the same global when the task is complex or the executor context is over 120k tokens at its last turn (complex = family gros or level exploratory; both provisional, owner 2026-11-22, Q1), otherwise resume the same executor; the old executor is never resumed once a fresh one is launched; A2 the relay gets the current context size of an executor run with one documented command after each stop; run on the trace of executor ae0fcb25 (task-577) it shows a context above 120k; A3 at every owner wait the executor writes in the waiting subtask the state a fresh executor needs (Q2), and a fresh executor resumes from task-brief.js and the nodes without the old conversation; A4 this is stated as distinct from the automatic 120k handover removed by task-508: the same 120k figure is checked only by the relay at an owner wait, never during a run (no HANDOVER line, no mid-run handover returns); "one Executor runs the whole global" in execution-protocol 5.9 and agent-executor is reworded to match; A5 lint clean, committed by path, task-576/577/578 untouched.
- gdd_check: No gdd node touched (crew rules only). Read: agent-executor, execution-protocol, request-families, agent-style-guide, agent-planner, orchestration-protocol, orchestrator-lessons, task-spec, .claude/commands/task.md, task-508-workflow-back-to-old. Owner intent explicit, so kind: rule edits are authorised for this point. Constraint: task-576, task-577 and task-578 carry uncommitted executor_tokens/executor_usage lines the owner has not decided on: do not touch, stage or commit them; commit by explicit path only. No unrequested tests, bot runs or screenshots. Conflict: task-508 (owner 2026-11-12) removed the context handover and execution-protocol 5.9 says one Executor runs the whole global; the owner decision of 2026-11-22 changes this for owner waits only, no mid-run handover. Open values: "tâche complexe" and "contexte trop lourd" (Q1), state left for a fresh executor (Q2).
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)")
- milestone: M2
- next_step: task-584-01-relay-rule-context-command
- started: 2026-11-22T03:48:39Z
- waiting_for: none
- result: open

## Questions
Decided 2026-11-22 (owner "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)"): Q1 decided as its owner answer says (too heavy = over 120k tokens, not the 200k default; complex = default), Q2 default accepted; values provisional, owner 2026-11-22. Owner words verbatim: "Q1 120k, le reste par défaut"; the parenthesis is the relay's reading.
- Q1 Seuils : "tâche complexe" et "contexte trop lourd". Défaut : complexe = famille gros ou niveau exploratoire ; trop lourd = contexte du dernier tour de l'exécuteur au-dessus de 200k tokens, lu par le relais avec une commande après chaque arrêt. Sinon le relais reprend le même exécuteur. Valeurs provisoires, owner 2026-11-22. Owner answer 2026-11-22: "Q1 120k" = trop lourd au-dessus de 120k tokens (contexte du dernier tour, lu par le relais après chaque arrêt; environ la médiane des pics de 167 exécuteurs depuis 2026-11-01 : p25 89k, médiane 129k, p75 198k, p90 287k, max 624k) ; complexe reste au défaut (famille gros ou niveau exploratoire). Provisional, owner 2026-11-22.
- Q2 État laissé pour l'exécuteur neuf : à chaque attente de l'owner, l'exécuteur écrit dans le `result` de la sous-tâche en attente 2 ou 3 lignes (fichiers produits, choix attendu, ce qui reste). Pas d'autre note de passation, rien d'automatique en cours de run (le handover 120k retiré par task-508 ne revient pas). Défaut : oui.

## Subtasks
1. task-584-01-relay-rule-context-command (vault/reference/tasks/task-584-fresh-executor-after-owner-wait/task-584-01-relay-rule-context-command.md) — executor: write the fresh-executor-after-owner-wait rule in the rule nodes and Claude files, with the relay's one-command context reading

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-584-01-relay-rule-context-command]] — step 1, executor.
