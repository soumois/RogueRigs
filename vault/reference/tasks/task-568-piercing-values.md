---
id: task-568-piercing-values
description: "Global task: fixed piercing, global purple +1 yellow +2, targeted blue +1 purple +2 yellow +3; DRGS formula explained."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Piercing: fixed values global -/-/-/+1/+2, targeted -/-/+1/+2/+3

- request: Owner 2026-11-20, verbatim: "Upgrades (https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades) : comprendre comment le piercing est calculé, mais je préfère une valeur fixe (ça scale moins)." Owner answers 2026-11-20, verbatim: "568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )".
- goal: Piercing cards give the new fixed values, and the owner gets a short sourced explanation of DRGS piercing.
- acceptance: A1 global piercing cards exist only purple (+1) and yellow (+2); A2 targeted piercing cards exist only blue (+1), purple (+2), yellow (+3); A3 no grey or green piercing card, and no blue global piercing card, is ever offered; A4 a short note in upgrades explains how DRGS computes piercing (source: the wiki page given) and how ours differs; the explanation is reported to the owner in French.
- gdd_check: Read upgrades (piercing blue / purple / yellow, same value targeted and global: conflict with the answer, replaced by edit) and UpgradeValues.csv (Pierce rows 1 / 2 / 3, same in both columns). Values decided by the owner.
- verification_level: light
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-568-01-cpp-values
- started: open
- waiting_for: owner confirmation
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Piercing global -/-/-/+1/+2, ciblé -/-/+1/+2/+3 (réponse du propriétaire). Décidé.

## Subtasks
1. task-568-01-cpp-values (vault/reference/tasks/task-568-piercing-values/task-568-01-cpp-values.md) — cpp: new piercing values per target and tier
2. task-568-02-doc (vault/reference/tasks/task-568-piercing-values/task-568-02-doc.md) — doc: sys-upgrades piercing rows and the DRGS explanation

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-568-01-cpp-values]] — step 1, cpp.
- [[task-568-02-doc]] — step 2, doc.
