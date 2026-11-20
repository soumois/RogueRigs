---
id: task-567-upgrade-values-nov20
description: "Global task: New card values: targeted damage and reload purple 40 % yellow 60 %, move speed 3/5/8/12/16, luck -/2/5/10/15 (no grey luck card)."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Upgrades: targeted damage and reload, move speed, luck values

- request: Owner 2026-11-20, verbatim: "Upgrades (https://deeprockgalactic.wiki.gg/wiki/Survivor:Mid-dive_Upgrades) : [...] Dégâts d'arme spécifique et rechargement : épique à 40 %, orange à 60 %. Vitesse de déplacement : 3/5/8/12/16. Chance : -/2/5/10/15. Les améliorations par mastery arriveront plus tard."
- goal: The level-up, shop and chest cards give the new values.
- acceptance: A1 targeted damage and targeted reload speed cards give purple 40 %, yellow 60 % (lower tiers and global unchanged); A2 move speed cards give 3 / 5 / 8 / 12 / 16 %; A3 luck cards give green 2, blue 5, purple 10, yellow 15, and no grey luck card is ever offered; A4 other stats unchanged; mastery upgrades not added.
- gdd_check: Read upgrades (values of task-553), rarities (luck weight = base x (1 + k x luck)^rank). Targeted read of UpgradeRarities.csv and UpgradeValues.csv because Q2 depends on it: k = LuckFactor 0.1 on every tier, luck rows 1/2/3/4/5, grey row exists. With k 0.1 one yellow luck card (+15) takes level-up yellow cards from about 2 % to about 24 % (before: +5 gave about 7 %). "épique" = purple, "orange" = yellow tier. Mastery: later, not planned.
- verification_level: light
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-567-01-cpp-values
- started: open
- waiting_for: owner answers on Q1 and Q2
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 « Dégâts d'arme spécifique et rechargement » : je lis dégâts ciblés ET rechargement ciblé à violet 40 % / jaune 60 % ; les valeurs globales ne bougent pas. Défaut : oui.
- Q2 Chance : avec la formule actuelle (k = 0,1), une seule carte chance jaune (+15) fait passer les cartes jaunes au level-up d'environ 2 % à environ 24 % (avec +5 avant : environ 7 %). Défaut : on garde k = 0,1 tel quel, à réévaluer en jeu.

## Subtasks
1. task-567-01-cpp-values (vault/reference/tasks/task-567-upgrade-values-nov20/task-567-01-cpp-values.md) — cpp: new card values and no grey luck card
2. task-567-02-doc (vault/reference/tasks/task-567-upgrade-values-nov20/task-567-02-doc.md) — doc: sys-upgrades values

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-567-01-cpp-values]] — step 1, cpp.
- [[task-567-02-doc]] — step 2, doc.
