---
id: task-552-duskite-veins
description: "Global task: Duskite as a few long veins crossing rock, placed at random, about 300 per level instead of 1400 scattered."
parent: tasks-done-index
kind: task
status: done
---
# Duskite in long veins, placed at random

- request: applique le 1,2,3. Owner answer 2026-11-14 (relayed by the main session, verbatim): "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste" = the plan and the defaults of Q1, Q2, Q4, Q5 accepted; Q3 refused and replaced by fully random placement (see gdd_check).

Le 7 est clairement quelque chose que je veux implémenter, mais plus tard. ( tout comme le fait, que je voudrais rajouter des armes, des éléments et des catégories d'arme ( ex : laser, projectile, tour, explosive , ect ...))

pour le 2, je n'avais pas encore d'amélioration de chance dans DRGS, prends en compte qu'avec de la chance en plus lorsqu'on implémentera l'amélioration de caractéristique entre les niveau, on pourrait avoir parfois de meilleur carte plus souvent. ( mais pour le niveau 0 de luck, tu peux te baser sur DRGS )

Lead 1 as shown to the owner: "Filons de Duskite : moins de gisements, plus gros, en bandes qui traversent les murs, plus riches loin du départ." Measured basis: relay brief of 2026-11-14 (359 single deposits = 1 436 Duskite on level 1, 60 mined per level in the owner's run 20261113-112823; DRGS: 3 or 4 veins of about 20 nuggets mined per dive).
- goal: Each level layout holds a few long Duskite veins that read as strips across the rock from far away, instead of hundreds of isolated 2x2 deposits; placement and length fully random, with no rule tied to the spawn (owner Q3 answer).
- acceptance: A1 On each of the 4 level layouts, Duskite forms veins: strips 2 cells wide of 2x2 deposits in a row (straight or one bend), each starting at a floor face and running across the rock mass, through to the other side when it is thin enough; no isolated single deposit remains. A2 Per layout about 14 veins (12 to 16) and about 300 Duskite (250 to 350). A3 Placement is fully random: no rule uses the spawn position (no exclusion zone, no length or count by distance); vein length drawn at random from 3 to 8 deposits (12 to 32 Duskite); veins may sit next to the spawn, and a deposit broken by the arrival capsule pops its chunks as today. A4 Unchanged: one touch mines a whole 2x2 deposit in 2 s and pops its 4 chunks, explosions break the whole deposit, ChunkValue 1, no overlap with heal veins or barrels, console-marked rocks may include ore, deposit look and pulse. A5 The figures of A1 to A3 (veins, deposits, Duskite, length distribution, nearest vein to spawn for information) are reported per layout against the baseline of the brief (359 / 375 / 387 / 381 deposits). A6 In a -game capture of level 1 the veins read as long violet strips on the wall tops (capture checklist).
- gdd_check: Read ore-blocks, ore-economy, run-shop, wishlist, ore-in-rock-proposal. Conflict: ore-blocks places deposits as a share of rock (RockShare 0.08) spread uniformly; this replaces it with veins (edit to ore-blocks, superseding the RockShare placement rule). The 2x2 deposit mined as one entity is kept by default (Q1). Not a conflict: wishlist 'ore scattered through the rock' (nuggets in every rock block) stays a separate deferred idea. Open values needed: vein count, total, length, shape: defaults Q2 and Q4. Owner refused Q3 (richer far from the spawn): placement fully random, nothing computed from the start position, because in DRGS the extractor sometimes broke deposits and they only had to be collected. Lead text "plus riches loin du départ" is therefore dropped. Vein length becomes random 3 to 8 deposits (planner reading of "totalement aléatoire", keeps the Q2 total of about 300; provisional, reported to the owner). Economy: less ore on the map, shop prices and reroll unchanged unless the owner says otherwise (Q5). No code read; acceptance figures come from the brief's measurements. Capture planned because the map look changes (orchestrator-lessons 2026-10-16).
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste")
- milestone: M2
- next_step: none
- started: 2026-11-14T14:29:46Z
- waiting_for: none
- executor_tokens: input 138, cache write 177787, cache read 7742460, output 62129
- executor_usage: runs 1, turns 68, context start 17k peak 178k, resumes 1, 16 min, units 1.31 M, USD 3.68
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: Done. Duskite placed as veins (ARRArenaGrid::PlaceOreVeins, 6a6a2c5b): OreTypes.csv RockShare replaced by VeinBlockTarget 300, VeinCountMax 16, VeinLengthMin 3, VeinLengthMax 8; placement fully random (hash of start square, OreSeed, ore id, layout name; no spawn term). Per layout (veins / deposits / Duskite vs baseline deposits / Duskite): arena_m1_fine 16 / 75 / 300 vs 359 / 1436; arena_l2 15 / 78 / 312 vs 375 / 1500; arena_l3 16 / 75 / 300 vs 387 / 1548; arena_l4 15 / 75 / 300 vs 381 / 1524; nearest vein to spawn 1776, 1583, 3024, 900 uu. A1-A5 checked by RogueRigs.Ore.Placement on the 4 layouts; Ore, Dig, BarrelFuse, PulseDesync 28/28 pass. A6 seen in -game (Saved/Captures/task552_veins/a_overview_00.png, b_mid_00.png, Saved/Captures/task552_veins_c2/c2_vein1_00.png). Docs 22f4c89c. Implementation choices to report: vein count capped at 16 with a block target of 300 (veins that cross a thin mass end shorter, so 15-16 veins carry about 300); lengths drawn from a shuffled bag; placement stays seeded per layout (same veins every run of that layout, as before).

## Questions
Decided 2026-11-14 (owner "task-552
Q3 - Non, dans la vidéo il arrivait que l'extractor détruise des gisements ( et on avait plus qu'à les récolter ), je préfére garder totalement aléatoire dans le positionnement ( sans aucun calcule par rapport à la position de départ )

ok pour tout le reste"): every default below is accepted except Q3, refused; values provisional, owner 2026-11-14.
- Q1 Unité du filon : une bande de 2 cases de large faite de gisements 2x2 alignés, chacun miné d'un coup comme aujourd'hui (2 s, 4 Duskite) ; l'alternative est un bloc miné à la fois (pépite par bloc comme DRGS, change le minage). Défaut : gisements 2x2 alignés.
- Q2 Quantité par niveau : environ 14 filons et environ 300 Duskite (aujourd'hui ~1 400 sur la carte, tu en as miné ~60 par niveau ; DRGS 3-4 filons de ~20 minés par plongée). Défaut : 14 filons, ~300 Duskite.
- Q3 Plus riche loin du départ : aucun filon à moins de 1 000 uu du point d'arrivée ; longueur de 3 gisements (12 Duskite) près du départ jusqu'à 8 gisements (32) au plus loin. Défaut : oui, ces valeurs. Refused by the owner: placement fully random, nothing computed from the start position; vein length random 3 to 8 deposits (planner reading, provisional).
- Q4 Tracé : le filon part d'une face de sol et traverse la masse de roche, jusqu'à ressortir de l'autre côté quand elle est assez fine, droit ou avec un seul coude. Défaut : oui.
- Q5 Prix de la boutique (25/40/60/80/100, reroll 15 puis +5) : inchangés pour l'instant, à régler après avoir joué avec les filons (DRGS ~14/29/40/63, reroll 5). Défaut : inchangés.

## Subtasks
1. task-552-01-vein-placement (vault/reference/tasks/task-552-duskite-veins/task-552-01-vein-placement.md) — cpp: Place Duskite as veins per the decided values instead of the uniform deposit scatter, values in the ore table
2. task-552-02-capture (vault/reference/tasks/task-552-duskite-veins/task-552-02-capture.md) — capture: Level 1 -game capture of the veins
3. task-552-03-doc (vault/reference/tasks/task-552-duskite-veins/task-552-03-doc.md) — doc: Update the deposit placement doc

## Relations
- [[tasks-done-index]] — parent index.
- [[task-552-01-vein-placement]] — step 1, cpp.
- [[task-552-02-capture]] — step 2, capture.
- [[task-552-03-doc]] — step 3, doc.
