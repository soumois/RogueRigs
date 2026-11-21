---
id: task-579-rare-ore-dig-objective
description: "Global task: Fourth secondary objective, something dug and picked up: rare ore veins the drone digs, shards the miner picks up, counted on the HUD; proposals and owner Meshy meshes."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# New secondary objective: rare ore veins dug and picked up

- request: Owner words 2026-11-20, first message: "Genre je n'ai vu pratiquement aucun objectives secondaire et quand j'ai trouvé une boxe noire à détruire, il m'a fallu du temps pour comprendre qu'il fallait que j'améne un kamikaze pour la détruire, je n'ai pas aimé ). Le tonneau ok, mais il faudrait autre chose qu'un tonneau, meme avec quelques modifications dessus la shape est là même ça ne va pas ( et j'en ai croisé qu'un ) Il faudrait plutôt quelque chose qui se ramasse ou se creuse. La boxe, pour l'instant il faudrait juste pouvoir la détruire. ( lorsqu'elle prend des tirs, il faut qu'on comprenne qu'elle prends des dégats et puis elle se détruit ( environ 150 pv et il faut plus d'espace autour )". Second message: "ok pour les trois, tu peux laisser un équivalent tonneau explosif à détruire, mais il faut revoir le mesh. Tu peux utiliser l'api chatgpt que tu as accés pour faire des propositions visuels pour le tout et je passerais par Meshy pour les génerer pour ces tâches". Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (his Rogue Rigs run), C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor run, comparison). Relay observation: level 1 BLACK BOXES went 0/3 to 1/3 near 1:15 and never moved again; level 2 SPECIAL BARRELS stayed 0/6. This global covers the new point "Il faudrait plutôt quelque chose qui se ramasse ou se creuse". Art pipeline (owner 2026-11-20): the crew makes the visual proposals with GPT Image 2 (the ChatGPT image API, agent-art); the owner picks one and generates the 3D mesh himself in Meshy; integration waits for his files. Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q5, Q6 accepted.
- goal: A level can draw a secondary objective where the player finds rare veins, has the drone dig them, and picks up what they drop, with a look chosen by the owner.
- acceptance: A1 the secondary-objective draw includes rare ore alongside armored crates, black boxes and special barrels; A2 when drawn, 10 rare veins are placed in walls along paths, each with the blinking white beacon; A3 the drone digs a vein in about 2 s like an ore deposit and it pops one shard; A4 the miner picks the shard up on contact and the HUD counter RARE ORE rises, 5 to collect; finished before extraction gives +3 luck with the banner like the other secondary objectives; A5 shards do not add Duskite; A6 four look proposals (vein and shard) were shown and the owner picked one; A7 the owner's Meshy meshes are in game; A8 captures show C1..C4.
- gdd_check: Read objective-variants, level-flow, run-index. Overlap: objective-variants already holds "special ore: find X special ore in a rare vein" (X and look open, milestone M2); by default this new objective is that variant brought forward to now as a secondary objective (scope ahead of its M2 milestone, asked in Q5). Open values set by the defaults (Q6): 10 veins, 5 to collect, 2 s dig, pickup on contact, HUD RARE ORE, +3 luck. Main colour: one not yet used in color-code, chosen at the proposals. No code read.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-21, "ok")
- milestone: M2
- next_step: task-579-02-rare-ore-look-proposals
- started: 2026-11-21T14:23:41Z
- waiting_for: owner go on the rare ore turnarounds (Art/Source/rare-ore/20261121-152748-rare-ore-1.png vein, 20261121-152854-rare-ore-1.png shard; sheet Saved/Scratch/rare-ore/task-579-02-turnarounds-sheet.png), then his Meshy vein and shard exports in Art/Source/rare-ore/
- executor_tokens: input 140, cache write 235479, cache read 11596968, output 56466
- executor_usage: runs 1, turns 70, context start 17k peak 248k, resumes 0, 15 min, units 1.74 M, USD 4.63
- planning_tokens: input 7, cache write 18874, cache read 155568, output 7714
- planning_usage: ab66ba74 "Plan secondary objectives rework" 1/3 (tasks 577, 578, 579), units 0.08 M, USD 0.28
- result: open

## Questions
Decided 2026-11-21 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-21.
- Q5 L'objet "qui se ramasse ou se creuse". Défaut : c'est le minerai spécial déjà prévu dans le GDD (prévu M2), avancé maintenant comme 4e objectif secondaire tiré au sort avec caisses, boîtes noires et barils.
- Q6 Valeurs du minerai rare. Défaut : 10 filons par niveau dans les murs le long des chemins, balise blanche clignotante ; le drone creuse un filon en 2 s comme un gisement ; il lâche un éclat que le mineur ramasse en passant dessus ; 5 à ramasser, compteur HUD RARE ORE 0/5 ; récompense +3 chance comme les autres ; l'éclat ne compte pas comme Duskite ; couleur principale libre dans le code couleur, choisie avec les propositions ; deux meshes Meshy (filon et éclat).

## Subtasks
1. task-579-01-rare-ore-objective-logic (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-01-rare-ore-objective-logic.md) — cpp: rare ore secondary objective: draw, vein placement, drone dig, shard pickup, HUD counter, luck reward
2. task-579-02-rare-ore-look-proposals (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-02-rare-ore-look-proposals.md) — art: four rare vein and shard look proposals, owner pick, turnaround sheets for his Meshy generation
3. task-579-03-rare-ore-mesh-import (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-03-rare-ore-mesh-import.md) — 3d: owner Meshy meshes of the vein and the shard cleaned and imported
4. task-579-04-rare-ore-mesh-wire (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-04-rare-ore-mesh-wire.md) — bp: vein and shard actors use the new meshes with beacon and pickup working
5. task-579-05-rare-ore-capture (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-05-rare-ore-capture.md) — capture: game captures of the rare ore objective from vein to pickup
6. task-579-06-rare-ore-doc (vault/reference/tasks/task-579-rare-ore-dig-objective/task-579-06-rare-ore-doc.md) — doc: sys and bp nodes of the rare ore objective created

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-579-01-rare-ore-objective-logic]] — step 1, cpp.
- [[task-579-02-rare-ore-look-proposals]] — step 2, art.
- [[task-579-03-rare-ore-mesh-import]] — step 3, 3d.
- [[task-579-04-rare-ore-mesh-wire]] — step 4, bp.
- [[task-579-05-rare-ore-capture]] — step 5, capture.
- [[task-579-06-rare-ore-doc]] — step 6, doc.
