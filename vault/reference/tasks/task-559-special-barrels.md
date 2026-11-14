---
id: task-559-special-barrels
description: "Global task: Third secondary objective type: marked company barrels hidden in walls and rock, X to destroy; runs after task-557."
parent: tasks-done-index
kind: task
status: done
---
# Secondary objective type: special barrels to find and destroy

- request: Owner framing (DRGS comparison, lead 5, verbatim): "Pour le 5, j'aime bien l'idée mais je ne veux pas non plus être un clone de DRGS, qu'est-ce que tu proposerais comme idée ?" (DRGS original: a counted collection objective on the HUD, "Collectez fleur d'apoca 0/6"). Owner answer 2026-11-14 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2 accepted.
Main session proposal shown to him: "1. Coffres blindés (ma préférence). Des blocs que le drone ne peut pas creuser et que seule une explosion ouvre. Il faut y attirer un kamikaze ou y amener un baril. Ils lâchent un gros paquet de Duskite. DRGS n'a rien de tel, et ça réutilise la grille, les explosions et l'éjection des morceaux. 2. Boîtes noires enfouies. Des épaves de Rigs prises dans la roche, à dégager en creusant pour récupérer leur puce de données (ta puce magenta existe déjà). Par exemple 3 par niveau, avec une récompense de chance ou un reroll gratuit à la boutique. 3. Relais de la compagnie. Des antennes à détruire au tir, qui ralentissent la montée de l'alerte ou affaiblissent la prochaine horde. Ce n'est plus de la collecte, mais un choix de risque."
Owner answer (verbatim): "Piste 5 : 
Ok pour la 1
La 2 est bien aussi.

Peut être que la destructions de barils spéciaux aussi ( il faut donc les trouver ) et il y en a X à détruire

Pour le 3, il faudrait inventer des ennemis tourelles afin de defendre les lieux, sinon on se retrouve ( s'il n'y a pas d'ennemi ) à juste tirer sur un sac à pv."
The main session then said it would keep the relays (idea 3) for later; the owner did not answer that point.
Owner, 2026-11-14 (verbatim): "Tu peux déjà poser les questions pour les pistes 4 et 5" — execution after task-552 to task-554.
- goal: The secondary objective can be finding and destroying special barrels. Runs after task-557, whose objective system it uses.
- acceptance: A1 The secondary objective draw includes special barrels; counter SPECIAL BARRELS 0/6. A2 8 per level, 6 to destroy, in walls along paths and inside rock masses. A3 Barrel rules unchanged (health 20, explodes 1.5 s later, danger zone); any destruction counts, explosions included. A4 Look as approved at the preview: orange barrel with a blue-white company band and the white beacon. A5 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read barrel, objective-variants. Orange stays the 'explodes' colour (readability-rules via barrel). Open: counts, placement, look: defaults Q1 and Q2. Depends on task-557. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-14T21:14:31Z
- waiting_for: none
- executor_tokens: input 258, cache write 310445, cache read 22971557, output 95073
- executor_usage: runs 1, turns 125, context start 16k peak 323k, resumes 2, 26 min, units 3.16 M, USD 8.05
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: A1-A5 pass. Secondary objective draw includes special barrels, counter SPECIAL BARRELS 0/6 -> 1/6 seen in -game; 8 per level, 6 to destroy: Barrel cells made from layout rock, 4 in walls along paths and 4 inside rock masses (2 rings of rock) on each of the 4 layouts; barrel rules unchanged (health 20, 1.5 s fuse, danger zone), every destruction counts (shots, dig, explosions), the extractor does not (implementation choice); look as approved (orange barrel, blue-white band, white beacon), with the beacon on a short mast after the owner choice 'B : mât' (2026-11-14) because the game camera hid buried and notched barrels (Saved/Captures/t559_02b -> t559_02c, t559_04). Build passes; SpecialBarrel 2, ArmoredCrate 3, BlackBox 3, Barrel/BarrelFuse 6, LayoutLoader 3 tests pass; only the crate draw expectation (2 -> 3 types) updated. Budget overrun (standard 90 turns / 1.5 M; about 125 turns / 3.2 M): mockup with one correction, marker mesh and materials, placement code, tests, debug commands, 5 -game runs and one owner visibility question with a mast rework.

## Questions
Decided 2026-11-14 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Barils spéciaux : 8 par niveau, 6 à détruire ; mêmes règles qu'un baril (PV 20, explose 1,5 s après), placés dans les murs le long des chemins et dans les masses de roche ; toute destruction compte, explosion comprise. Défaut : oui.
- Q2 Look : le baril orange actuel (orange = explose) avec une bande bleu-blanc de la compagnie et le feu blanc clignotant commun ; une maquette t'est montrée avant de construire. Défaut : oui.

## Subtasks
1. task-559-01-preview (vault/reference/tasks/task-559-special-barrels/task-559-01-preview.md) — art: Special barrel look mockup, owner go
2. task-559-02-barrel-bp (vault/reference/tasks/task-559-special-barrels/task-559-02-barrel-bp.md) — bp: Special barrel variant of the barrel asset with band and beacon
3. task-559-03-barrels-core (vault/reference/tasks/task-559-special-barrels/task-559-03-barrels-core.md) — cpp: Special barrel placement and destruction count
4. task-559-04-capture (vault/reference/tasks/task-559-special-barrels/task-559-04-capture.md) — capture: Special barrel objective -game capture
5. task-559-05-doc (vault/reference/tasks/task-559-special-barrels/task-559-05-doc.md) — doc: Document the special barrels

## Relations
- [[tasks-done-index]] — parent index.
- [[task-559-01-preview]] — step 1, art.
- [[task-559-02-barrel-bp]] — step 2, bp.
- [[task-559-03-barrels-core]] — step 3, cpp.
- [[task-559-04-capture]] — step 4, capture.
- [[task-559-05-doc]] — step 5, doc.
