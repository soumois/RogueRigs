---
id: task-577-black-box-shootable
description: "Global task: Black box secondary objective: 150 health destroyed by shots, clear hit feedback, free space around it, new look from proposals and the owner's Meshy mesh."
parent: tasks-done-index
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look

- request: Owner words 2026-11-20, first message: "Genre je n'ai vu pratiquement aucun objectives secondaire et quand j'ai trouvé une boxe noire à détruire, il m'a fallu du temps pour comprendre qu'il fallait que j'améne un kamikaze pour la détruire, je n'ai pas aimé ). Le tonneau ok, mais il faudrait autre chose qu'un tonneau, meme avec quelques modifications dessus la shape est là même ça ne va pas ( et j'en ai croisé qu'un ) Il faudrait plutôt quelque chose qui se ramasse ou se creuse. La boxe, pour l'instant il faudrait juste pouvoir la détruire. ( lorsqu'elle prend des tirs, il faut qu'on comprenne qu'elle prends des dégats et puis elle se détruit ( environ 150 pv et il faut plus d'espace autour )". Second message: "ok pour les trois, tu peux laisser un équivalent tonneau explosif à détruire, mais il faut revoir le mesh. Tu peux utiliser l'api chatgpt que tu as accés pour faire des propositions visuels pour le tout et je passerais par Meshy pour les génerer pour ces tâches". Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (his Rogue Rigs run), C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor run, comparison). Relay observation: level 1 BLACK BOXES went 0/3 to 1/3 near 1:15 and never moved again; level 2 SPECIAL BARRELS stayed 0/6. This global covers the black box point. Art pipeline (owner 2026-11-20): the crew makes the visual proposals with GPT Image 2 (the ChatGPT image API, agent-art); the owner picks one and generates the 3D mesh himself in Meshy; integration waits for his files. Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1, Q2, Q3, Q7, Q8, Q9 accepted.
- goal: The player finds a black box in the open, shoots it, sees it take damage, and destroys it in a few seconds of fire without needing a kamikaze; it gets a new look from the owner's Meshy mesh.
- acceptance: A1 a black box takes damage from the miner's shots and from explosions and is destroyed at 0 of its 150 health; no kamikaze or drone dig is needed; A2 every hit is visible on the box (white flash, sparks, damage numbers) and a small health bar shows above it once hit; A3 at 0 it breaks apart without exploding, the HUD counter BLACK BOXES rises by 1 and the magenta data chip drops as a reward; A4 every black box stands on open floor with at least 3 free cells all around it in generated layouts, 8 per level, 3 to destroy; A5 four look proposals were shown and the owner picked one; A6 the owner's Meshy mesh replaces the old one in game, at the 2 × 2 footprint, with the blinking white beacon kept; A7 captures show C1..C4 of the capture subtask.
- gdd_check: Read objective-variants, level-flow, barrel, art-prompts. Conflict: GDD says the box is buried at least 3 cells in rock and dug by the drone (or freed by an explosion); the owner needed a kamikaze and wants it destroyed by shots with space around it: the GDD rule is replaced (edit on objective-variants). Not diagnosed why the drone dig did not happen; the new rule removes the dig. Values set by the defaults: health 150 (owner), feedback, 3 free cells, drop kept. Counts 8 / 3 unchanged (owner 2026-11-20). No code read.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-21, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-21T16:44:14Z
- waiting_for: none
- executor_tokens: input 490, cache write 1225985, cache read 59285435, output 185506
- executor_usage: runs 2, turns 241, context start 16k peak 444k, resumes 3, 904 min, units 8.39 M, USD 21.70
- planning_tokens: input 7, cache write 18874, cache read 155568, output 7714
- planning_usage: ab66ba74 "Plan secondary objectives rework" 1/3 (tasks 577, 578, 579), units 0.08 M, USD 0.28
- result: A1-A7 pass. A1 150 health (SecondaryObjectives.csv Health), rifle shots and explosions (row Damage) lower it, destroyed at 0, no kamikaze or drone dig (tests BlackBox 3/3, -game). A2 white flash, green impact sparks, damage numbers, red health bar from the first hit (Saved/Captures/t577_06). A3 breaks into teal pieces without exploding, BLACK BOXES +1 at once, magenta chip (8 XP) as reward. A4 open floor with FreeCells 3 rings all around, 12+ cells from the spawn, 8 per level on 24 generated levels and 4 layouts, 3 to destroy; owner 'au moins 2 dalles' kept at 3 cells (decision recorded, provisional). A5 four proposals, owner picked A. A6 owner Meshy pod (SM_BlackBoxPod, 130 cm, 2 x 2) in game: top lamp front fixed from the nozzle side, lamp lens and cap blink white (MI_ObjectiveBeacon), data slots blink magenta (defaults while the owner was away, provisional). A7 C1-C4 seen (owner sheet Saved/Captures/t577_06/owner_sheet.png). Unverified in -game: a barrel or kamikaze blast on a box (tests only). Budget overrun: standard 90 turns / 1.5 M, run well over (about 280 turns): new damage path, world health bar widget, new placement, 6 image runs, Meshy cleanup with two fixes, import, 7 captures, docs, plus an earlier interrupted run.

## Questions
Decided 2026-11-21 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-21.
- Q1 Règles de la boîte noire. Défaut : 150 PV, les tirs et les explosions la blessent, le drone ne la creuse plus ; à 0 elle se détruit, ça compte pour le compteur, et elle lâche toujours la puce magenta (8 XP) en récompense.
- Q2 Retour visuel des dégâts. Défaut : chaque tir la fait flasher en blanc avec des étincelles et des chiffres de dégâts comme sur les robots, une petite barre de vie apparaît au-dessus dès le premier coup ; à 0 elle se brise en morceaux (sans explosion ni dégâts).
- Q3 Espace autour. Défaut : elle n'est plus enterrée dans la roche, elle est posée au sol avec au moins 3 cases libres tout autour ; toujours 8 par niveau, 3 à détruire.
- Q7 "Pratiquement aucun objectif secondaire" : les quantités ont été doublées aujourd'hui (8 boîtes, 16 barils, 8 caisses), peut-être après ta vidéo. Défaut : pas de tâche en plus, un objectif secondaire tiré par niveau ; si tu veux 2 objectifs par niveau, ou un panneau à droite listant les objectifs avec barre de progression comme Deep Rock, dis-le et ce sera une tâche séparée.
- Q8 Meshy. Défaut : 4 propositions d'image par objet, puis une planche face/profil/dos de celle que tu choisis ; tu déposes ton export Meshy dans Art/Source/<objet>/ (ex. Art/Source/black-box/) et tu préviens ; l'intégration attend tes fichiers.
- Q9 Niveau de vérification des trois tâches. Défaut : standard.

## Subtasks
1. task-577-01-black-box-shot-damage (vault/reference/tasks/task-577-black-box-shootable/task-577-01-black-box-shot-damage.md) — cpp: black box has 150 health, takes shot and explosion damage, shows hit feedback, breaks apart at 0 and counts
2. task-577-02-black-box-free-space (vault/reference/tasks/task-577-black-box-shootable/task-577-02-black-box-free-space.md) — cpp: layout generator places black boxes on open floor with 3 free cells around
3. task-577-03-black-box-look-proposals (vault/reference/tasks/task-577-black-box-shootable/task-577-03-black-box-look-proposals.md) — art: four black box look proposals, owner pick, turnaround sheet for his Meshy generation
4. task-577-04-black-box-mesh-import (vault/reference/tasks/task-577-black-box-shootable/task-577-04-black-box-mesh-import.md) — 3d: owner Meshy mesh of the black box cleaned and imported
5. task-577-05-black-box-mesh-wire (vault/reference/tasks/task-577-black-box-shootable/task-577-05-black-box-mesh-wire.md) — bp: black box actor uses the new mesh with hit flash, health bar, break-apart and beacon working on it
6. task-577-06-black-box-capture (vault/reference/tasks/task-577-black-box-shootable/task-577-06-black-box-capture.md) — capture: game captures of the new black box before, during and after shots
7. task-577-07-black-box-doc (vault/reference/tasks/task-577-black-box-shootable/task-577-07-black-box-doc.md) — doc: sys and bp nodes of the black box updated

## Relations
- [[tasks-done-index]] — parent index.
- [[task-577-01-black-box-shot-damage]] — step 1, cpp.
- [[task-577-02-black-box-free-space]] — step 2, cpp.
- [[task-577-03-black-box-look-proposals]] — step 3, art.
- [[task-577-04-black-box-mesh-import]] — step 4, 3d.
- [[task-577-05-black-box-mesh-wire]] — step 5, bp.
- [[task-577-06-black-box-capture]] — step 6, capture.
- [[task-577-07-black-box-doc]] — step 7, doc.
