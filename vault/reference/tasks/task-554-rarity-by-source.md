---
id: task-554-rarity-by-source
description: "Global task: Own rarity weights per source: level-ups mostly grey and green, chest and shop blue and higher."
parent: tasks-done-index
kind: task
status: done
---
# Card rarity weights by source: level-up low, chest and shop high

- request: applique le 1,2,3. Owner answer 2026-11-14 (relayed by the main session, verbatim): "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste" = the plan and the defaults of Q1, Q2, Q3 accepted.

Le 7 est clairement quelque chose que je veux implémenter, mais plus tard. ( tout comme le fait, que je voudrais rajouter des armes, des éléments et des catégories d'arme ( ex : laser, projectile, tour, explosive , ect ...))

pour le 2, je n'avais pas encore d'amélioration de chance dans DRGS, prends en compte qu'avec de la chance en plus lorsqu'on implémentera l'amélioration de caractéristique entre les niveau, on pourrait avoir parfois de meilleur carte plus souvent. ( mais pour le niveau 0 de luck, tu peux te baser sur DRGS )

Lead 3 as shown to the owner: "Haute rareté par source : level-up surtout gris et vert, bleu et plus via le coffre bonus et la boutique." DRGS counts in the relay brief of 2026-11-14 (33 level-up cards: 15 common, 14 uncommon, 1 rare, 1 epic, 1 legendary; loot crate 3 epic; shops 7 rare, 1 uncommon, 1 epic, 1 legendary).
- goal: High-rarity cards come mostly from the bonus chest and the shop; level-up offers are mostly grey and green at luck 0, and luck still makes better cards more frequent on every source.
- acceptance: A1 Level-up, run shop and bonus chest each draw from their own base weights (Q1). A2 Measured on 10 000 draws at luck 0: level-up at least 85 % grey or green; shop no grey and at least 75 % blue or higher; chest only blue or higher and at least 70 % purple or higher. A3 At luck 5 each source gives a higher share of blue or higher than at luck 0. A4 A reroll draws from the table of its own screen; the chest no longer adds +3 luck (Q2). A5 Unchanged: new-weapon cards on levels 5, 10, 15, effects always yellow, piercing blue and higher, shop prices. A6 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read rarities, run-shop, objective-bonus-chest, xp-level-up, upgrades. Conflicts: rarities has one weight table for every source and the chest adds a temporary +3 luck; run-shop draws like a level-up: all three replaced (edits). Owner: luck 0 based on DRGS, luck formula weight x (1 + k luck)^rank kept (k 0.1) so more luck gives better cards more often; the stat improvement between levels that raises luck goes to the wishlist. Side effect to know: piercing (blue and higher, M2) becomes rare on level-ups. No code read; no capture since no layout or look changes.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste")
- milestone: M2
- next_step: none
- started: 2026-11-14T14:52:37Z
- waiting_for: none
- executor_tokens: input 86, cache write 134906, cache read 4370821, output 37635
- executor_usage: runs 1, turns 43, context start 16k peak 148k, resumes 0, 7 min, units 0.79 M, USD 2.30
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: Done. Each card source draws its own rarity weights (UpgradeRarities.csv LevelUpWeight/ShopWeight/ChestWeight, k 0.1 kept); reroll keeps its screen's table; chest +3 luck removed. 10 000 draws, luck 0: level-up 87.78 % grey or green; shop 0 grey, 90.10 % blue+; chest 100 % blue+, 79.93 % purple+. Luck 5: blue+ level-up 12.22 to 25.35 %, shop 90.10 to 94.60 %; chest blue+ saturated at 100 % (A3 as written cannot hold for the chest), its purple+ rises 79.93 to 87.26 %. A5 unchanged (weapon-card, pierce, shop price tests pass). Build ok, 33 targeted tests pass. Commits 3141a705, 10ddfb2e.

## Questions
Decided 2026-11-14 (owner "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Poids de base gris / vert / bleu / violet / jaune à chance 0 : level-up 46/42/6/4/2 ; boutique 0/10/65/15/10 ; coffre bonus 0/0/20/60/20. La formule de chance actuelle reste appliquée partout. Défaut : ces poids.
- Q2 Coffre bonus : son bonus temporaire de +3 chance est retiré, remplacé par sa propre table. Défaut : retiré.
- Q3 Un reroll tire dans la table de son écran (level-up, boutique ou coffre). Défaut : oui.

## Subtasks
1. task-554-01-weights (vault/reference/tasks/task-554-rarity-by-source/task-554-01-weights.md) — cpp: Draw each card source from its own rarity weights, values in the rarity table
2. task-554-02-doc (vault/reference/tasks/task-554-rarity-by-source/task-554-02-doc.md) — doc: Update the upgrade system doc for the per-source draw

## Relations
- [[tasks-done-index]] — parent index.
- [[task-554-01-weights]] — step 1, cpp.
- [[task-554-02-doc]] — step 2, doc.
