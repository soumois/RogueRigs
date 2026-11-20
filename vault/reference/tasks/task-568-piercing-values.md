---
id: task-568-piercing-values
description: "Global task: fixed piercing, global purple +1 yellow +2, targeted blue +1 purple +2 yellow +3; DRGS formula explained."
parent: tasks-done-index
kind: task
status: done
---
# Piercing: fixed values global -/-/-/+1/+2, targeted -/-/+1/+2/+3

- request: Owner 2026-11-20, verbatim: "Upgrades (https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades) : comprendre comment le piercing est calculé, mais je préfère une valeur fixe (ça scale moins)." Owner answers 2026-11-20, verbatim: "568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )". Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1 accepted.
- goal: Piercing cards give the new fixed values, and the owner gets a short sourced explanation of DRGS piercing.
- acceptance: A1 global piercing cards exist only purple (+1) and yellow (+2); A2 targeted piercing cards exist only blue (+1), purple (+2), yellow (+3); A3 no grey or green piercing card, and no blue global piercing card, is ever offered; A4 a short note in upgrades explains how DRGS computes piercing (source: the wiki page given) and how ours differs; the explanation is reported to the owner in French.
- gdd_check: Read upgrades (piercing blue / purple / yellow, same value targeted and global: conflict with the answer, replaced by edit) and UpgradeValues.csv (Pierce rows 1 / 2 / 3, same in both columns). Values decided by the owner.
- verification_level: light
- family: gros
- confirmed_by_owner: yes (2026-11-20, "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste")
- milestone: M2
- next_step: none
- started: 2026-11-20T14:37:25Z
- waiting_for: none
- executor_tokens: input 62, cache write 88052, cache read 2075667, output 17538
- executor_usage: runs 1, turns 30, context start 16k peak 101k, resumes 0, 5 min, units 0.41 M, USD 1.21
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. 4be16222: sys-upgrades states Pierce rows global 0/1/2, targeted 1/2/3, GetUpgradeValue false on 0, measured sample; upgrades holds the dated DRGS piercing note with the wiki source (Add Punch rare 25 % / epic 50 %, High Caliber Rounds epic 50 % / legendary 100 %; the page gives no formula). Lint clean. French explanation in the Executor report.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Piercing global -/-/-/+1/+2, ciblé -/-/+1/+2/+3 (réponse du propriétaire). Décidé.

## Subtasks
1. task-568-01-cpp-values (vault/reference/tasks/task-568-piercing-values/task-568-01-cpp-values.md) — cpp: new piercing values per target and tier
2. task-568-02-doc (vault/reference/tasks/task-568-piercing-values/task-568-02-doc.md) — doc: sys-upgrades piercing rows and the DRGS explanation

## Relations
- [[tasks-done-index]] — parent index.
- [[task-568-01-cpp-values]] — step 1, cpp.
- [[task-568-02-doc]] — step 2, doc.
