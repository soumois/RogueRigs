---
id: task-579-rare-ore-dig-objective
description: "Global task: Fourth secondary objective, something dug and picked up: rare ore veins the drone digs, shards the miner picks up, counted on the HUD; proposals and meshes built by the crew."
parent: tasks-done-index
kind: task
status: done
---
# New secondary objective: rare ore veins dug and picked up

- request: Owner words 2026-11-20, first message: "Genre je n'ai vu pratiquement aucun objectives secondaire et quand j'ai trouvé une boxe noire à détruire, il m'a fallu du temps pour comprendre qu'il fallait que j'améne un kamikaze pour la détruire, je n'ai pas aimé ). Le tonneau ok, mais il faudrait autre chose qu'un tonneau, meme avec quelques modifications dessus la shape est là même ça ne va pas ( et j'en ai croisé qu'un ) Il faudrait plutôt quelque chose qui se ramasse ou se creuse. La boxe, pour l'instant il faudrait juste pouvoir la détruire. ( lorsqu'elle prend des tirs, il faut qu'on comprenne qu'elle prends des dégats et puis elle se détruit ( environ 150 pv et il faut plus d'espace autour )". Second message: "ok pour les trois, tu peux laisser un équivalent tonneau explosif à détruire, mais il faut revoir le mesh. Tu peux utiliser l'api chatgpt que tu as accés pour faire des propositions visuels pour le tout et je passerais par Meshy pour les génerer pour ces tâches". Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (his Rogue Rigs run), C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor run, comparison). Relay observation: level 1 BLACK BOXES went 0/3 to 1/3 near 1:15 and never moved again; level 2 SPECIAL BARRELS stayed 0/6. This global covers the new point "Il faudrait plutôt quelque chose qui se ramasse ou se creuse". Art pipeline (owner 2026-11-20): the crew makes the visual proposals with GPT Image 2 (the ChatGPT image API, agent-art); the owner picks one and generates the 3D mesh himself in Meshy; integration waits for his files. Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q5, Q6 accepted. Owner words 2026-12-02 (relayed, family visuel): "La tâche 579 est sûrement la dernière gros que je devrais faire, l'intégration. Le souci, c'est qu'il faut faire des minerais incrustés, mais je ne peux pas faire un Meshy, car ça dénoterait avec ce que tu as fait. Donc il va falloir que tu crées le mesh toi-même." The Meshy path is dropped: the crew builds the vein and shard meshes itself (no Meshy, no image-to-3D generation), in the low-poly style of the rock and ore assets already made; proposal C (deep emerald) stays the look reference; remaining subtasks replanned 2026-12-02 (03 becomes the crew-built meshes with the preview gate; wiring, capture and doc kept). Owner answer 2026-12-01 (relayed by the main session, verbatim): "ok, défauts" = the plan and the defaults of Q7, Q8 accepted.
- goal: A level can draw a secondary objective where the player finds rare veins, has the drone dig them, and picks up what they drop, with a look chosen by the owner.
- acceptance: A1 the secondary-objective draw includes rare ore alongside armored crates, black boxes and special barrels; A2 when drawn, 10 rare veins are placed in walls along paths, emerald crystals growing out of the rock (no beacon: removed by the owner 2026-12-02); A3 the drone digs a vein in about 2 s like an ore deposit and it pops one shard; A4 the miner picks the shard up on contact and the HUD counter RARE ORE rises, 5 to collect; finished before extraction gives +3 luck with the banner like the other secondary objectives; A5 shards do not add Duskite; A6 four look proposals (vein and shard) were shown and the owner picked one; A7 the vein and shard meshes built by the crew (no Meshy), low-poly with visible facets like the existing rock wall and Duskite ore, ore set into the rock, deep emerald per color-code, are in game, and the owner gave his go at the preview; A8 captures show C1..C4.
- gdd_check: Read objective-variants, level-flow, run-index. Overlap: objective-variants already holds "special ore: find X special ore in a rare vein" (X and look open, milestone M2); by default this new objective is that variant brought forward to now as a secondary objective (scope ahead of its M2 milestone, asked in Q5). Open values set by the defaults (Q6): 10 veins, 5 to collect, 2 s dig, pickup on contact, HUD RARE ORE, +3 luck. Main colour: one not yet used in color-code, chosen at the proposals. No code read. Re-check 2026-12-02: read objective-variants, color-code, art-style-guide, wishlist. Conflict fixed now (owner decision): objective-variants said the vein and shard meshes come from the owner's Meshy; rewritten to crew-built meshes. Colour not open: deep emerald, proposal C (color-code rare ore row). Open and asked: shape of the inlaid ore (Q7) and number of vein variants (Q8). Making method (scripted, procedural or modelled) left to the Executor. Stale, not handled here (owner 2026-12-02: bosses exist now, the rest of the wishlist is out of the project): objective-variants description and Boss line ("deferred, entity undefined"), wishlist Game design "Boss objective, with a boss entity still to define", and the wishlist does not say its remaining items are out of the project.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-12-01, "ok, défauts")
- milestone: M2
- next_step: none
- started: 2026-12-02T11:33:04Z
- waiting_for: none
- executor_tokens: input 746, cache write 1192721, cache read 53985582, output 238447
- executor_usage: runs 4, turns 359, context start 17k peak 335k, resumes 6, 763 min, units 8.08 M, USD 21.53
- planning_tokens: input 7, cache write 18874, cache read 155568, output 7714
- planning_usage: ab66ba74 "Plan secondary objectives rework" 1/3 (tasks 577, 578, 579), units 0.08 M, USD 0.28
- result: Rare ore is the 4th drawn secondary objective again (task-583 reverted): 10 veins in walls along paths, crew-built emerald crystals growing out of the rock (no Meshy, no beacon per owner), random quarter turn per vein, drone dig ~2 s, one shard popped toward the path, pickup counts RARE ORE n/5, +3 luck. Owner go 2026-12-02 'Go + foncer' applied (darker bodies, half body glow). Captures C1-C4 Saved/Captures/t579_05_capture2/C1-C4.png; 6 natural digs, all shards on path floor. Docs sys-objectives-rare-ore, bp-pickup-rare-ore-shard. Budget overrun (8.08 M units, 359 turns across 3 executor runs): Meshy path dropped mid-task and the vein remodelled after two owner previews (plates refused, beacon removed, colour pass), each a fresh resume. Open: critic A1 note on a shard lying tips-up (tip facets merge in bloom), needs a slot split, not done; completion banner not re-seen in game (tests of 579-01).

## Questions
Decided 2026-12-01 (owner "ok, défauts"): the defaults of Q7, Q8 are accepted; values provisional, owner 2026-12-01.
- Q5 L'objet "qui se ramasse ou se creuse". Défaut : c'est le minerai spécial déjà prévu dans le GDD (prévu M2), avancé maintenant comme 4e objectif secondaire tiré au sort avec caisses, boîtes noires et barils.
- Q6 Valeurs du minerai rare. Défaut : 10 filons par niveau dans les murs le long des chemins, balise blanche clignotante ; le drone creuse un filon en 2 s comme un gisement ; il lâche un éclat que le mineur ramasse en passant dessus ; 5 à ramasser, compteur HUD RARE ORE 0/5 ; récompense +3 chance comme les autres ; l'éclat ne compte pas comme Duskite ; couleur principale libre dans le code couleur, choisie avec les propositions ; deux meshes Meshy (filon et éclat). Remplacé 2026-12-02 : meshes faits par l'équipe, voir Q7, Q8.

Asked 2026-12-02 (crew-built meshes, owner drops Meshy):
- Q7 Forme du minerai incrusté. Défaut : le filon est un bloc de mur qui garde le look de la roche cassable déjà faite (côtés violets à facettes, dessus lilas, liseré orange), traversé par une veine de plaques de cristal émeraude incrustées sur les côtés et sur le dessus, comme la proposition C et comme le bloc de Duskite porte ses cristaux violets ; l'éclat est une tablette d'émeraude à facettes avec le cœur menthe pâle lumineux, de la taille d'un éclat de Duskite. Low-poly, facettes visibles.
- Q8 Nombre de variantes. Défaut : un seul mesh de filon, tourné d'un quart de tour au hasard par filon pour varier, et un seul mesh d'éclat.

## Subtasks
1. task-579-01-rare-ore-objective-logic (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-01-rare-ore-objective-logic.md) — cpp: rare ore secondary objective: draw, vein placement, drone dig, shard pickup, HUD counter, luck reward
2. task-579-02-rare-ore-look-proposals (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-02-rare-ore-look-proposals.md) — art: four rare vein and shard look proposals, owner pick, turnaround sheets (now the look reference of the crew-built meshes)
3. task-579-03-rare-ore-mesh-import (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-03-rare-ore-mesh-import.md) — 3d: vein and shard meshes built by the crew, imported, shown in one in-game preview slice, owner go
4. task-579-04-rare-ore-mesh-wire (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-04-rare-ore-mesh-wire.md) — bp: vein and shard actors use the new meshes with beacon and pickup working
5. task-579-05-rare-ore-capture (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-05-rare-ore-capture.md) — capture: game captures of the rare ore objective from vein to pickup
6. task-579-06-rare-ore-doc (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-06-rare-ore-doc.md) — doc: sys and bp nodes of the rare ore objective created

## Relations
- [[tasks-done-index]] — parent index.
- [[task-579-01-rare-ore-objective-logic]] — step 1, cpp.
- [[task-579-02-rare-ore-look-proposals]] — step 2, art.
- [[task-579-03-rare-ore-mesh-import]] — step 3, 3d.
- [[task-579-04-rare-ore-mesh-wire]] — step 4, bp.
- [[task-579-05-rare-ore-capture]] — step 5, capture.
- [[task-579-06-rare-ore-doc]] — step 6, doc.
