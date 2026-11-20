---
id: task-568-piercing-drgs-study
description: "Global task: Explain to the owner how DRG Survivor computes piercing; ours stays a fixed whole number per tier."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Piercing: how DRGS computes it, ours stays fixed

- request: Owner 2026-11-20, verbatim: "Upgrades (https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades) : comprendre comment le piercing est calculé, mais je préfère une valeur fixe (ça scale moins)."
- goal: The owner gets a short, sourced explanation of DRGS piercing; our piercing stays fixed.
- acceptance: A1 a short note in the upgrades node explains how DRGS computes piercing (per the wiki page given, source cited) and how it differs from ours; A2 our piercing cards keep fixed whole values blue / purple / yellow 1 / 2 / 3 (or the owner values of Q1); A3 the explanation is reported to the owner in French.
- gdd_check: Read upgrades: piercing already a fixed whole number, blue / purple / yellow; targeted read of UpgradeValues.csv: 1 / 2 / 3, same targeted and global. No conflict: the request matches the GDD. DRGS formula unknown here (no code or web read at planning).
- verification_level: light
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-568-01-doc-study
- started: open
- waiting_for: owner answer on Q1
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Le piercing est déjà fixe chez nous : bleu +1, violet +2, jaune +3 (même valeur ciblée et globale). Défaut : on garde ces valeurs, la tâche explique seulement le calcul DRGS.

## Subtasks
1. task-568-01-doc-study (vault/reference/tasks/task-568-piercing-drgs-study/task-568-01-doc-study.md) — doc: read the DRGS wiki page and write the piercing explanation

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-568-01-doc-study]] — step 1, doc.
