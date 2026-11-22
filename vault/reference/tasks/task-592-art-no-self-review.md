---
id: task-592-art-no-self-review
description: "Global task: the executor no longer self-reviews generated art against the A rules; style-guide is the only style judge; own captures still checked."
parent: tasks-done-index
kind: task
status: done
---
# Images générées : plus d'auto-relecture par l'exécuteur, le critique style-guide seul juge

- request: Owner 2026-11-22 (relayed by the main session, verbatim): "Oui, au planner", answering the main session question "Je fais trancher la contradiction sur l'auto-relecture des images ?". Contradiction reported by the executor of task-586-image-sheets-by-path (commits 94291a5c, ccaee221): agent-art definition_of_done still asks the executor to self-review each generated image against the A rules of art-style-guide, and the agent-art image_handover rule still lets it open an image for that self-review, while .claude/agents/executor.md step 5 says the executor never judges its own text or images against the style rules (the style-guide critic does). Context: cost work of 2026-11-22 (tasks 584, 585, 586): images read into the executor context drove the cost of tasks 577/578 (30 and 33 images). Owner answer 2026-11-22 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1 accepted.
- goal: One consistent rule: generated art is judged against the style rules by the style-guide critic only; the executor does not open its generated candidates to judge them, and still looks at its own game captures to check its result.
- acceptance: A1 agent-art (description, definition_of_done, image_handover) no longer asks or allows the executor to self-review generated images against the A rules: definition_of_done is the style-guide review with each fail corrected or kept by owner choice, then owner validation; A2 no other agent or rule node, nor .claude/agents/executor.md, tells the executor to judge its own generated images or texts against the style rules, and all of them agree with executor.md step 5; A3 the executor still reads its own game captures (capture, self_check) for functional checks, unchanged; A4 no tool, test, bot run or screenshot added; lint clean, committed by explicit path, the uncommitted lines of task-576/577/578 untouched.
- gdd_check: No gdd node touched (crew rules only). Read: agent-art, .claude/agents/executor.md, task-586-image-sheets-by-path (named by the request), plus the planner set. Conflict: agent-art definition_of_done and image_handover (self-review against the A rules) versus executor.md step 5 (executor never judges its own text or images against the style rules); executor.md is the later and stricter owner rule and matches the 2026-11-22 cost goal, so agent-art aligns to it (Q1). Owner intent explicit, kind: rule edits authorised for this point. No open value. Constraint: task-576/577/578 carry uncommitted executor_tokens/executor_usage lines: do not touch, stage or commit them.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-22T04:23:43Z
- waiting_for: none
- executor_tokens: input 16, cache write 44078, cache read 231784, output 2955
- executor_usage: runs 1, turns 8, context start 17k peak 44k, resumes 0, 1 min, units 0.09 M, USD 0.33
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. agent-art: description, definition_of_done (style-guide review then owner validation, no self-review), new no_self_review field (no candidate opened to judge it; file check without reading allowed; game captures still read per agent-executor self_check), image_handover aligned. Checked agent-executor, execution-protocol, agent-style-guide, agent-text, agent-3d, art-3d-lessons, kie-image-workflow, .claude/agents/executor.md and style-guide.md: none asks the executor to judge its own images or texts; executor.md unchanged. Old self-review sections in gdd art-prompts-* nodes are history, left untouched. Lint clean; task-576/577/578 untouched.

## Questions
Decided 2026-11-22 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-22.
- Q1 Règle retenue : l'exécuteur n'ouvre plus ses images générées (candidats Kie.ai) pour les juger selon les règles A ; le critique style-guide est le seul juge du style ; l'exécuteur continue de regarder ses propres captures du jeu pour vérifier son résultat (placement, lisibilité en jeu). Il peut encore vérifier sans lire l'image qu'une génération a bien produit un fichier (journal de run, taille, format). Défaut : oui.

## Subtasks
1. task-592-01-art-self-review-rule (vault/reference/tasks/task-592-art-no-self-review/task-592-01-art-self-review-rule.md) — executor: align agent-art and any node still asking the executor to self-review generated images with executor.md step 5

## Relations
- [[tasks-done-index]] — parent index.
- [[task-592-01-art-self-review-rule]] — step 1, executor.
