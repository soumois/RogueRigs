---
id: task-586-image-sheets-by-path
description: "Global task: images travel as clickable file paths; the relay shows them, style-guide reads them, the executor no longer reads them only to hand over."
parent: tasks-done-index
kind: task
status: done
---
# Planches d'images passées par chemin cliquable, critiques qui lisent les fichiers

- request: Owner decisions 2026-11-22 (relayed by the main session, verbatim), answering three proposals after the cost analysis of tasks 576/577/578 (USD 6.96 / 21.70 / 16.04; executor resumed after every owner wait, context grown to 380-450k, 30 and 33 images read into the executor context, visual and behaviour parts mixed in one global): "* Après une attente de l'owner, lancer un exécuteur neuf - Seulement en cas de tâche complexe ou de contexte trop lourd * Séparer la partie visuelle de la partie comportemen * Envoyer aux critiques les planches d'images, si c'est cliquable oui." Then: "Oui, lance le planner". This global covers point 3 only. Meaning as presented to the owner: image sheets for the owner are passed by clickable file path (markdown link to the file, which the desktop app opens in its file pane) and shown by the main session with SendUserFile display render; the executor does not re-read an image only to hand it over; it still looks at its own captures to check its result; style-guide critics read the image files themselves from paths. Also established: a Claude Code mod cannot render bitmap images in the desktop app, so no mod. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)" = the plan and the defaults of Q4 accepted.
- goal: Images meant for the owner or the critic travel as file paths: the executor reads only the images it must judge itself, and the image count in its context drops.
- acceptance: A1 agent-executor (output_format, critic), execution-protocol (steps 5.3 and 5.7) and .claude/agents/executor.md say: images for the owner are reported as markdown links to absolute paths, never read only to hand them over; the executor still reads its own game captures for self_check; A2 .claude/commands/task.md step 5 and CLAUDE.md say the relay shows each reported image with SendUserFile and gives the clickable link; A3 agent-style-guide and .claude/agents/style-guide.md say the critic gets image paths and reads the files itself, with what it reads decided in Q4; the executor's brief to it holds paths, no image content; A4 the art and capture role nodes that tell the executor to look at proposals or sheets for the owner agree with A1; A5 no mod or tool is added; lint clean, committed by path, task-576/577/578 untouched.
- gdd_check: No gdd node touched (crew rules only). Read: agent-executor, execution-protocol, request-families, agent-style-guide, agent-planner, orchestration-protocol, orchestrator-lessons, task-spec, .claude/commands/task.md, task-508-workflow-back-to-old. Owner intent explicit, so kind: rule edits are authorised for this point. Constraint: task-576, task-577 and task-578 carry uncommitted executor_tokens/executor_usage lines the owner has not decided on: do not touch, stage or commit them; commit by explicit path only. No unrequested tests, bot runs or screenshots. No conflict with a rule node found; agent-art and agent-capture to be aligned. Open value: whether the critic reads the sheet or each candidate file (Q4).
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)")
- milestone: M2
- next_step: none
- started: 2026-11-22T03:52:29Z
- waiting_for: none
- executor_tokens: input 18, cache write 38530, cache read 311460, output 5694
- executor_usage: runs 1, turns 9, context start 16k peak 51k, resumes 0, 1 min, units 0.11 M, USD 0.37
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. A1-A5 pass: image-by-path rule written in agent-executor (output_format, critic), execution-protocol 5.3 and 5.7, executor.md, task.md step 5, CLAUDE.md, agent-style-guide (image_input, Q4 sheet once, per-label verdict) and style-guide.md, agent-art (image_handover) and agent-capture (visual_check); no tool or mod added; lint clean; commit 94291a5c; task-576/577/578 untouched.

## Questions
Decided 2026-11-22 (owner "Q1 120k, le reste par défaut (Q1: trop lourd = contexte du dernier tour au-dessus de 120k tokens, complexe = défaut; Q2, Q3, Q4: défauts)"): every default below is accepted; values provisional, owner 2026-11-22.
- Q4 Ce que lit le critique : la planche quand l'outil en fait une (une seule lecture), avec un verdict par candidat repéré par son étiquette sur la planche ; les fichiers un par un seulement s'il n'y a pas de planche ou si un détail est illisible. Défaut : oui.

## Subtasks
1. task-586-01-image-paths-rules (vault/reference/tasks/task-586-image-sheets-by-path/task-586-01-image-paths-rules.md) — executor: write the image-by-path rule for executor, relay and critic in the rule nodes and Claude files

## Relations
- [[tasks-done-index]] — parent index.
- [[task-586-01-image-paths-rules]] — step 1, executor.
