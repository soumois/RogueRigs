---
id: task-552-duskite-veins
description: "Global task: Duskite as a few long veins crossing rock, longer far from the spawn, about 300 per level instead of 1400 scattered."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Duskite in long veins, richer far from the spawn

- request: applique le 1,2,3

Le 7 est clairement quelque chose que je veux implémenter, mais plus tard. ( tout comme le fait, que je voudrais rajouter des armes, des éléments et des catégories d'arme ( ex : laser, projectile, tour, explosive , ect ...))

pour le 2, je n'avais pas encore d'amélioration de chance dans DRGS, prends en compte qu'avec de la chance en plus lorsqu'on implémentera l'amélioration de caractéristique entre les niveau, on pourrait avoir parfois de meilleur carte plus souvent. ( mais pour le niveau 0 de luck, tu peux te baser sur DRGS )

Lead 1 as shown to the owner: "Filons de Duskite : moins de gisements, plus gros, en bandes qui traversent les murs, plus riches loin du départ." Measured basis: relay brief of 2026-11-14 (359 single deposits = 1 436 Duskite on level 1, 60 mined per level in the owner's run 20261113-112823; DRGS: 3 or 4 veins of about 20 nuggets mined per dive).
- goal: Each level layout holds a few long Duskite veins that read as strips across the rock from far away, fewer near the spawn and longer far from it, instead of hundreds of isolated 2x2 deposits.
- acceptance: A1 On each of the 4 level layouts, Duskite forms veins: strips 2 cells wide of 2x2 deposits in a row (straight or one bend), each starting at a floor face and running across the rock mass, through to the other side when it is thin enough; no isolated single deposit remains. A2 Per layout about 14 veins (12 to 16) and about 300 Duskite (250 to 350). A3 No Duskite block within 1 000 uu of the miner's spawn; vein length grows with distance: 3 deposits for the nearest veins up to 8 for the farthest, mean length of the farthest third at least twice that of the nearest third. A4 Unchanged: one touch mines a whole 2x2 deposit in 2 s and pops its 4 chunks, explosions break the whole deposit, ChunkValue 1, no overlap with heal veins or barrels, console-marked rocks may include ore, deposit look and pulse. A5 The figures A1 to A3 are reported per layout against the baseline of the brief (359 / 375 / 387 / 381 deposits). A6 In a -game capture of level 1 the veins read as long violet strips on the wall tops (capture checklist).
- gdd_check: Read ore-blocks, ore-economy, run-shop, wishlist, ore-in-rock-proposal. Conflict: ore-blocks places deposits as a share of rock (RockShare 0.08) spread uniformly; this replaces it with veins (edit to ore-blocks, superseding the RockShare placement rule). The 2x2 deposit mined as one entity is kept by default (Q1). Not a conflict: wishlist 'ore scattered through the rock' (nuggets in every rock block) stays a separate deferred idea. Open values needed: vein count, total, length by distance, shape: defaults Q2 to Q4. Economy: less ore on the map, shop prices and reroll unchanged unless the owner says otherwise (Q5). No code read; acceptance figures come from the brief's measurements. Capture planned because the map look changes (orchestrator-lessons 2026-10-16).
- verification_level: standard
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-14)
- milestone: M2
- next_step: task-552-01-vein-placement
- started: open
- waiting_for: Owner answers Q1 to Q5 (vein unit, count and total, length by distance, shape, shop prices).
- result: open

## Questions
Asked 2026-11-14, each with a default; open until the owner answers.
- Q1 Unité du filon : une bande de 2 cases de large faite de gisements 2x2 alignés, chacun miné d'un coup comme aujourd'hui (2 s, 4 Duskite) ; l'alternative est un bloc miné à la fois (pépite par bloc comme DRGS, change le minage). Défaut : gisements 2x2 alignés.
- Q2 Quantité par niveau : environ 14 filons et environ 300 Duskite (aujourd'hui ~1 400 sur la carte, tu en as miné ~60 par niveau ; DRGS 3-4 filons de ~20 minés par plongée). Défaut : 14 filons, ~300 Duskite.
- Q3 Plus riche loin du départ : aucun filon à moins de 1 000 uu du point d'arrivée ; longueur de 3 gisements (12 Duskite) près du départ jusqu'à 8 gisements (32) au plus loin. Défaut : oui, ces valeurs.
- Q4 Tracé : le filon part d'une face de sol et traverse la masse de roche, jusqu'à ressortir de l'autre côté quand elle est assez fine, droit ou avec un seul coude. Défaut : oui.
- Q5 Prix de la boutique (25/40/60/80/100, reroll 15 puis +5) : inchangés pour l'instant, à régler après avoir joué avec les filons (DRGS ~14/29/40/63, reroll 5). Défaut : inchangés.

## Subtasks
1. task-552-01-vein-placement (vault/reference/tasks/task-552-duskite-veins/task-552-01-vein-placement.md) — cpp: Place Duskite as veins per the decided values instead of the uniform deposit scatter, values in the ore table
2. task-552-02-capture (vault/reference/tasks/task-552-duskite-veins/task-552-02-capture.md) — capture: Level 1 -game capture of the veins
3. task-552-03-doc (vault/reference/tasks/task-552-duskite-veins/task-552-03-doc.md) — doc: Update the deposit placement doc

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-552-01-vein-placement]] — step 1, cpp.
- [[task-552-02-capture]] — step 2, capture.
- [[task-552-03-doc]] — step 3, doc.
