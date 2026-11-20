---
id: task-563-elite-health-half
description: "Global task: Halve the health of both elites (heavy and shooter), owner play-test 2026-11-20."
parent: tasks-done-index
kind: task
status: done
---
# Elites: health -50 %

- request: Owner 2026-11-20, verbatim: "Le boss a trop de PV : réduis-les de 50 %." ("boss" = the elites of levels 2 and 4; there is no boss entity.). Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1 accepted.
- goal: Both elites have half their current health.
- acceptance: A1 the elite heavy and the elite shooter each spawn with half the health they have before this task (about 20 s of focused fire at the owner level-2 DPS instead of 40 s); A2 the red elite health bar still starts full and empties to 0 at death; A3 nothing else of the elites changes.
- gdd_check: Read objective-variants: the "boss" of the request is the elite (an elite is not the boss; the boss entity stays undefined). No conflict. Edit by default: health half of the 40 s value, both elites.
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
- started: 2026-11-20T11:26:21Z
- waiting_for: none
- executor_tokens: input 50, cache write 70646, cache read 1355274, output 8048
- executor_usage: runs 1, turns 25, context start 17k peak 71k, resumes 0, 4 min, units 0.26 M, USD 0.79
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. sys-objectives-elite data line: MaxHealth 3000 for heavy and shooter, about 20 s at the 2026-11-13 level-2 DPS, was 6000 (40 s), link to task-563. No other sys/bp node of the elite (sys-enemies-heavy, -shooter, -shooter-elite, sys-cheats, sys-hud-events, bp-heavy, bp-shooter, wbp-elite-health-bar) states the value. Lint clean. Commit fd133279.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Les deux élites (heavy et tireur) perdent 50 % de PV ? Défaut : oui, les deux.

## Subtasks
1. task-563-01-cpp-health (vault/reference/tasks/task-563-elite-health-half/task-563-01-cpp-health.md) — cpp: halve the health of both elites
2. task-563-02-doc (vault/reference/tasks/task-563-elite-health-half/task-563-02-doc.md) — doc: update the sys/bp nodes that state the elite health

## Relations
- [[tasks-done-index]] — parent index.
- [[task-563-01-cpp-health]] — step 1, cpp.
- [[task-563-02-doc]] — step 2, doc.
