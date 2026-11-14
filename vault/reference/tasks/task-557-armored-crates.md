---
id: task-557-armored-crates
description: "Global task: Optional counted objective drawn per level with a +3 luck reward; first type: armored crates only an explosion opens, dropping Duskite."
parent: tasks-done-index
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions

- request: Owner framing (DRGS comparison, lead 5, verbatim): "Pour le 5, j'aime bien l'idée mais je ne veux pas non plus être un clone de DRGS, qu'est-ce que tu proposerais comme idée ?" (DRGS original: a counted collection objective on the HUD, "Collectez fleur d'apoca 0/6"). Owner answer 2026-11-14 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5 accepted.
Main session proposal shown to him: "1. Coffres blindés (ma préférence). Des blocs que le drone ne peut pas creuser et que seule une explosion ouvre. Il faut y attirer un kamikaze ou y amener un baril. Ils lâchent un gros paquet de Duskite. DRGS n'a rien de tel, et ça réutilise la grille, les explosions et l'éjection des morceaux. 2. Boîtes noires enfouies. Des épaves de Rigs prises dans la roche, à dégager en creusant pour récupérer leur puce de données (ta puce magenta existe déjà). Par exemple 3 par niveau, avec une récompense de chance ou un reroll gratuit à la boutique. 3. Relais de la compagnie. Des antennes à détruire au tir, qui ralentissent la montée de l'alerte ou affaiblissent la prochaine horde. Ce n'est plus de la collecte, mais un choix de risque."
Owner answer (verbatim): "Piste 5 : 
Ok pour la 1
La 2 est bien aussi.

Peut être que la destructions de barils spéciaux aussi ( il faut donc les trouver ) et il y en a X à détruire

Pour le 3, il faudrait inventer des ennemis tourelles afin de defendre les lieux, sinon on se retrouve ( s'il n'y a pas d'ennemi ) à juste tirer sur un sac à pv."
The main session then said it would keep the relays (idea 3) for later; the owner did not answer that point.
Owner, 2026-11-14 (verbatim): "Tu peux déjà poser les questions pour les pistes 4 et 5" — execution after task-552 to task-554.
- goal: Each level offers one optional counted secondary objective with a run reward; its first type is the armored crate, which the player must open by luring a kamikaze or blowing a barrel next to it.
- acceptance: A1 Each level draws one secondary objective among the types built (only armored crates until tasks 558 and 559); a HUD counter shows it (ARMORED CRATES 0/3) and updates on each item; it never pauses the alert bar. A2 Finished before extraction: +3 luck for the rest of the run, announced by a banner; unfinished: nothing. A3 4 armored crates per level, 3 to open: 2 x 2 grid objects the drone cannot dig and shots do not damage; any explosion reaching them opens them; each has at least one barrel within 350 uu; each opened crate pops 15 Duskite. A4 Look as approved at the preview, with the blinking white beacon common to secondary objective items. A5 Console, elite, ore veins and heal veins unchanged. A6 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read objective-variants, level-flow, barrel, ore-economy, wishlist. Not a conflict: armored crates are a new grid object type besides rock, ore, heal ore and barrel. Open: how secondary objectives fit the level, reward, counts, crate rules and look: defaults Q1 to Q4. Relays (lead 5 idea 3) need a new turret enemy: asked, default later (Q5, wishlist). Look to find: preview gate with owner go before building. Same scope note as task-555 Q9. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-14T17:15:46Z
- waiting_for: none
- executor_tokens: input 468, cache write 579139, cache read 68021218, output 162259
- executor_usage: runs 1, turns 228, context start 16k peak 516k, resumes 3, 99 min, units 8.34 M, USD 19.75
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: A1-A6 pass. Secondary objective per level (drawn, only armored crates built), HUD counter ARMORED CRATES n/3 and banner, +3 luck card kept for the run; 4 crates per level (2x2 grid cells, no dig, no shot damage, explosion or extractor opens, barrel within 350 uu, 15 Duskite); look approved at the preview (owner Go), seen in -game with the blinking white beacon at 4 resolutions. Console, elite, veins unchanged (their tests pass); Dig expectation updated for collision-only crate cells. Budget overrun (standard 90 turns / 1.5 M; about 228 turns / 8.3 M): new grid cell type with placement, objective subsystem, HUD class, reward path, materials and Blueprints in one task, two long headless test runs and one correction each on the preview, HUD plate and crate tones.

## Questions
Decided 2026-11-14 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Place : chaque niveau tire un objectif secondaire parmi les types (coffres blindés, boîtes noires, barils spéciaux), facultatif, sans pause de la barre d'alerte, affiché en compteur sur le HUD (ex. ARMORED CRATES 0/3). Défaut : oui.
- Q2 Récompense de fin : +3 de chance pour le reste de la partie (environ une carte chance bleue), annoncée par un bandeau ; non fini à l'extraction = rien. Défaut : oui.
- Q3 Coffres blindés : 4 par niveau, 3 à ouvrir ; objet de 2x2 cases que le drone ne peut pas creuser et que les tirs n'abîment pas ; seule une explosion (baril, kamikaze) l'ouvre ; au moins un baril à moins de 350 uu de chacun ; il lâche 15 Duskite. Défaut : oui.
- Q4 Look : caisse d'acier sombre renforcée, rivets, lueur violette Duskite aux jointures, et un feu blanc clignotant commun à tous les objets d'objectif secondaire ; une maquette t'est montrée avant de construire. Défaut : oui.
- Q5 Relais de la compagnie (idée 3) : plus tard, avec un nouvel ennemi tourelle pour les défendre ; noté dans la wishlist. Défaut : plus tard.

## Subtasks
1. task-557-01-preview (vault/reference/tasks/task-557-armored-crates/task-557-01-preview.md) — art: Armored crate look mockup with the white beacon, owner go
2. task-557-02-model (vault/reference/tasks/task-557-armored-crates/task-557-02-model.md) — 3d: Armored crate model from the approved mockup
3. task-557-03-objective-core (vault/reference/tasks/task-557-armored-crates/task-557-03-objective-core.md) — cpp: Secondary objective draw, counter data and luck reward; armored crate grid object, placement, explosion-only opening and Duskite drop
4. task-557-04-hud-counter (vault/reference/tasks/task-557-armored-crates/task-557-04-hud-counter.md) — bp: Secondary objective HUD counter and completion banner
5. task-557-05-crate-bp (vault/reference/tasks/task-557-armored-crates/task-557-05-crate-bp.md) — bp: Armored crate Blueprint with the model and blinking beacon
6. task-557-06-capture (vault/reference/tasks/task-557-armored-crates/task-557-06-capture.md) — capture: Armored crate objective -game capture
7. task-557-07-doc (vault/reference/tasks/task-557-armored-crates/task-557-07-doc.md) — doc: Document the secondary objective and the armored crate

## Relations
- [[tasks-done-index]] — parent index.
- [[task-557-01-preview]] — step 1, art.
- [[task-557-02-model]] — step 2, 3d.
- [[task-557-03-objective-core]] — step 3, cpp.
- [[task-557-04-hud-counter]] — step 4, bp.
- [[task-557-05-crate-bp]] — step 5, bp.
- [[task-557-06-capture]] — step 6, capture.
- [[task-557-07-doc]] — step 7, doc.
