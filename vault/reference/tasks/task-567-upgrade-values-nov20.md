---
id: task-567-upgrade-values-nov20
description: "Global task: Targeted damage and reload purple 40 % yellow 60 %, move speed 3/5/8/12/16, luck -/2/5/10/15, level-up yellow about 2 % per offer."
parent: tasks-done-index
kind: task
status: done
---
# Upgrades: targeted damage and reload, move speed, luck, yellow level-up chance

- request: Owner 2026-11-20, verbatim: "Upgrades (https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades) : [...] Dégâts d'arme spécifique et rechargement : épique à 40 %, orange à 60 %. Vitesse de déplacement : 3/5/8/12/16. Chance : -/2/5/10/15. Les améliorations par mastery arriveront plus tard." Owner answers 2026-11-20, verbatim: "567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )" and "ok pour le reste". Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1, Q2 accepted.
- goal: The cards give the new values and a level-up offer holds a yellow card about 2 % of the time at luck 0.
- acceptance: A1 targeted damage and targeted reload speed cards give purple 40 %, yellow 60 % (lower tiers and global unchanged); A2 move speed cards give 3 / 5 / 8 / 12 / 16 %; A3 luck cards give green 2, blue 5, purple 10, yellow 15, and no grey luck card is ever offered; A4 level-up yellow base weight 0.66 (grey / green / blue / purple / yellow 46 / 42 / 6 / 4 / 0.66): about 0.67 % per card, so a 3-card level-up at luck 0 holds a yellow card about 2.0 % of the time (checked on a logged draw sample); shop and chest weights and LuckFactor 0.1 unchanged; A5 other stats unchanged; mastery upgrades not added.
- gdd_check: Read upgrades, rarities (luck weight = base x (1 + 0.1 x luck)^rank, read in UpgradeRarities.csv). Per card p = 1 - 0.98^(1/3) = 0.67 %; yellow weight 0.66 over 98.66 gives 1.99 % per offer. With LuckFactor 0.1 kept: luck 5 gives about 2.4 % per card (7 % per offer), luck 15 about 9.3 % per card (25 % per offer); reported to the owner, to re-evaluate in game. "épique" = purple, "orange" = yellow. Q1 default accepted (targeted damage and targeted reload). Edits: upgrades (in task-563 defaults and here), rarities here.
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
- started: 2026-11-20T14:34:14Z
- waiting_for: none
- executor_tokens: input 44, cache write 68829, cache read 1227227, output 11963
- executor_usage: runs 1, turns 22, context start 16k peak 81k, resumes 0, 3 min, units 0.27 M, USD 0.83
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: A1-A3 values in UpgradeValues.csv (71858338), Luck_Grey removed, Yellow LevelUpWeight 0.66; RogueRigs.Upgrades 15/15. Logged 10 000 level-up offers at luck 0: yellow in 2.42 % of offers (0.81 % per card), 0 grey luck cards; the excess over 2.0 % comes from the drop-and-redraw of piercing and luck below their lowest row, weight kept at the decided 0.66 (owner to re-evaluate). Shop, chest, elite weights and LuckFactor unchanged. Doc sys-upgrades (7b7fb8b4).

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Dégâts ciblés ET rechargement ciblé à violet 40 % / jaune 60 %, valeurs globales inchangées (défaut accepté, "ok pour le reste"). Décidé.
- Q2 Jaune au level-up : 2 % par tirage de 3 cartes, soit environ 0,67 % par carte (poids jaune 0,66) ; facteur de chance 0,1 gardé. Décidé.

## Subtasks
1. task-567-01-cpp-values (vault/reference/tasks/task-567-upgrade-values-nov20/task-567-01-cpp-values.md) — cpp: new card values, no grey luck card, level-up yellow weight
2. task-567-02-doc (vault/reference/tasks/task-567-upgrade-values-nov20/task-567-02-doc.md) — doc: sys-upgrades values and weights

## Relations
- [[tasks-done-index]] — parent index.
- [[task-567-01-cpp-values]] — step 1, cpp.
- [[task-567-02-doc]] — step 2, doc.
