---
id: task-558-black-boxes
description: "Global task: Second secondary objective type: Rig wrecks buried in rock, dug out by the drone, each popping a magenta data chip; runs after task-557."
parent: tasks-done-index
kind: task
status: done
---
# Secondary objective type: buried black boxes to dig out

- request: Owner framing (DRGS comparison, lead 5, verbatim): "Pour le 5, j'aime bien l'idée mais je ne veux pas non plus être un clone de DRGS, qu'est-ce que tu proposerais comme idée ?" (DRGS original: a counted collection objective on the HUD, "Collectez fleur d'apoca 0/6"). Owner answer 2026-11-14 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2 accepted.
Main session proposal shown to him: "1. Coffres blindés (ma préférence). Des blocs que le drone ne peut pas creuser et que seule une explosion ouvre. Il faut y attirer un kamikaze ou y amener un baril. Ils lâchent un gros paquet de Duskite. DRGS n'a rien de tel, et ça réutilise la grille, les explosions et l'éjection des morceaux. 2. Boîtes noires enfouies. Des épaves de Rigs prises dans la roche, à dégager en creusant pour récupérer leur puce de données (ta puce magenta existe déjà). Par exemple 3 par niveau, avec une récompense de chance ou un reroll gratuit à la boutique. 3. Relais de la compagnie. Des antennes à détruire au tir, qui ralentissent la montée de l'alerte ou affaiblissent la prochaine horde. Ce n'est plus de la collecte, mais un choix de risque."
Owner answer (verbatim): "Piste 5 : 
Ok pour la 1
La 2 est bien aussi.

Peut être que la destructions de barils spéciaux aussi ( il faut donc les trouver ) et il y en a X à détruire

Pour le 3, il faudrait inventer des ennemis tourelles afin de defendre les lieux, sinon on se retrouve ( s'il n'y a pas d'ennemi ) à juste tirer sur un sac à pv."
The main session then said it would keep the relays (idea 3) for later; the owner did not answer that point.
Owner, 2026-11-14 (verbatim): "Tu peux déjà poser les questions pour les pistes 4 et 5" — execution after task-552 to task-554.
- goal: The secondary objective can be recovering black boxes: Rig wrecks buried in the rock the player digs toward and opens to collect their data chip. Runs after task-557, whose objective system it uses.
- acceptance: A1 The secondary objective draw includes black boxes; counter BLACK BOXES 0/3. A2 4 per level, 3 to recover: 2 x 2 wrecks buried at least 3 cells inside a rock mass, their top visible on the wall with the white beacon. A3 The drone digs a reached wreck like an ore deposit (2 s), or an explosion frees it; it pops one magenta data chip (big XP chip, 8 XP) whose pickup counts. A4 Look as approved at the preview. A5 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read objective-variants, ore-blocks, xp-level-up. The data chip reuses the big XP chip (no new pickup). Open: counts, burial, opening, look: defaults Q1 and Q2. Depends on task-557. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-14T17:55:41Z
- waiting_for: none
- executor_tokens: input 304, cache write 746838, cache read 30765795, output 112478
- executor_usage: runs 1, turns 148, context start 16k peak 380k, resumes 3, 174 min, units 4.57 M, USD 12.14
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: A1-A5 pass. Secondary objective draw includes black boxes (counter BLACK BOXES 0/3 -> 1/3 seen in -game); 4 per level, 3 to recover: 2x2 Rig wrecks buried at least 3 cells inside a rock mass (measured depths 3 to 7 on the 4 layouts), top visible in the rock top with the blinking white beacon; the drone digs a reached wreck as one (2 s, 120 frames) or an explosion frees it; one magenta data chip (big XP chip, 8 XP) pops and its pickup counts. Look as approved at the preview (owner Go), seen in -game (Saved/Captures/t558_04c, t558_05). Build passes; BlackBox 3, ArmoredCrate 3, Dig 19, Ore 5 tests pass; expectations updated only for the 2-type draw (crate tests force crates) and the collision-only BlackBox cells. Budget overrun (standard 90 turns / 1.5 M; about 150 turns / 4.6 M): new grid cell type, objective type, pickup tag, mesh, materials, Blueprint, capture tooling switch and tests in one task, plus a capture switch fix (-dpcvars too late for the first build).

## Questions
Decided 2026-11-14 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Boîtes noires : 4 par niveau, 3 à récupérer ; épave de Rig de 2x2 cases enfouie à au moins 3 cases dans une masse de roche ; une fois atteinte, le drone la creuse comme un gisement (2 s), ou une explosion la libère ; elle lâche une puce de données magenta (la grosse puce d'XP, 8 XP) dont le ramassage compte. Défaut : oui.
- Q2 Look : morceau d'épave de Rig qui dépasse du haut du mur, avec le feu blanc clignotant commun ; une maquette t'est montrée avant de construire. Défaut : oui.

## Subtasks
1. task-558-01-preview (vault/reference/tasks/task-558-black-boxes/task-558-01-preview.md) — art: Black box wreck look mockup, owner go
2. task-558-02-model (vault/reference/tasks/task-558-black-boxes/task-558-02-model.md) — 3d: Wreck model from the approved mockup
3. task-558-03-boxes-core (vault/reference/tasks/task-558-black-boxes/task-558-03-boxes-core.md) — cpp: Black box placement, digging, explosion freeing and data chip count
4. task-558-04-wreck-bp (vault/reference/tasks/task-558-black-boxes/task-558-04-wreck-bp.md) — bp: Wreck Blueprint with the model and beacon
5. task-558-05-capture (vault/reference/tasks/task-558-black-boxes/task-558-05-capture.md) — capture: Black box objective -game capture
6. task-558-06-doc (vault/reference/tasks/task-558-black-boxes/task-558-06-doc.md) — doc: Document the black boxes

## Relations
- [[tasks-done-index]] — parent index.
- [[task-558-01-preview]] — step 1, art.
- [[task-558-02-model]] — step 2, 3d.
- [[task-558-03-boxes-core]] — step 3, cpp.
- [[task-558-04-wreck-bp]] — step 4, bp.
- [[task-558-05-capture]] — step 5, capture.
- [[task-558-06-doc]] — step 6, doc.
