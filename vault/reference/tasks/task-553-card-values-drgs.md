---
id: task-553-card-values-drgs
description: "Global task: Upgrade values per tier set from DRGS: global about a third of targeted, lower move speed, wider purple to yellow gap."
parent: tasks-done-index
kind: task
status: done
---
# Upgrade card values based on DRGS at luck 0

- request: applique le 1,2,3. Owner answer 2026-11-14 (relayed by the main session, verbatim): "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste" = the plan and the defaults of Q1, Q2 accepted.

Le 7 est clairement quelque chose que je veux implémenter, mais plus tard. ( tout comme le fait, que je voudrais rajouter des armes, des éléments et des catégories d'arme ( ex : laser, projectile, tour, explosive , ect ...))

pour le 2, je n'avais pas encore d'amélioration de chance dans DRGS, prends en compte qu'avec de la chance en plus lorsqu'on implémentera l'amélioration de caractéristique entre les niveau, on pourrait avoir parfois de meilleur carte plus souvent. ( mais pour le niveau 0 de luck, tu peux te baser sur DRGS )

Lead 2 as shown to the owner: "Valeurs des cartes : baisser les bonus globaux vers un tiers du ciblé, réduire la vitesse de déplacement, creuser l'écart violet/jaune." DRGS values read in the video are in the relay brief of 2026-11-14.
- goal: Every upgrade card gives the DRGS-based value of its stat, target and tier; global weapon bonuses are about a third of targeted ones.
- acceptance: A1 The upgrade value table gives exactly the values of Q1 for every stat, target and tier (global and targeted), luck and piercing unchanged. A2 At equal tier a targeted card stays stronger than the global one. A3 A card and the pause menu stats show the new values (whole numbers, no 3.3 %), checked on one launch with one sheet of a level-up screen. A4 Build and existing tests pass, only expectations broken by the new values updated.
- gdd_check: Read upgrades, rarities. rarities had 'Values: open' (now pointed to upgrades); upgrades held the 2026-10-05 global values with TargetedMultiplier 1.5 on every row: replaced (edit). Owner: luck 0 is based on DRGS, luck grows later through a stat improvement between levels (wishlist edit); luck changes the tier odds, which is task-554, not the values. DRGS gaps (epic and legendary of some stats) filled by extrapolation: proposed in Q1. No code read.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste")
- milestone: M2
- next_step: none
- started: 2026-11-14T14:46:29Z
- waiting_for: none
- executor_tokens: input 76, cache write 80762, cache read 2286944, output 16502
- executor_usage: runs 1, turns 38, context start 16k peak 93k, resumes 0, 5 min, units 0.41 M, USD 1.19
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: A1 UpgradeValues.csv gives the Q1 values for every stat, target and tier, luck and pierce unchanged; A2 targeted > global for every weapon stat at equal tier (RogueRigs.Upgrades.ValueLookup); A3 one launch: level-up cards and pause stats show the new whole values (Saved/Captures/task553-values2/contact_sheet.png); A4 build ok, RogueRigs.Upgrades, Weapons.Pierce, Shotgun, Text pass. Row field TargetedMultiplier replaced by TargetedValue. sys-upgrades updated.

## Questions
Decided 2026-11-14 (owner "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Valeurs gris / vert / bleu / violet / jaune : dégâts, cadence, rechargement global 3/5/8/12/17 %, ciblé 10/15/25/35/50 % ; chance de critique global 3/6/9/12/15, ciblé 5/9/14/18/23 ; dégâts critiques global 5/10/15/20/30 %, ciblé 8/15/23/30/45 % ; vitesse de déplacement 2/4/6/9/12 % ; vie max +12/+25/+35/+50/+65 (base 100) ; rayon de ramassage 15/25/35/45/60 % ; gain d'XP 4/7/10/14/20 % ; vitesse de minage 5/8/11/15/20 %. Défaut : cette table.
- Q2 Chance (luck) : cartes inchangées 1/2/3/4/5 (l'échelle de chance de Rogue Rigs n'est pas celle de DRGS) ; perforation inchangée. Défaut : inchangées.

## Subtasks
1. task-553-01-values (vault/reference/tasks/task-553-card-values-drgs/task-553-01-values.md) — cpp: Set the decided upgrade values per stat, target and tier
2. task-553-02-doc (vault/reference/tasks/task-553-card-values-drgs/task-553-02-doc.md) — doc: Update the upgrade system doc if it quotes values or the targeted rule

## Relations
- [[tasks-done-index]] — parent index.
- [[task-553-01-values]] — step 1, cpp.
- [[task-553-02-doc]] — step 2, doc.
