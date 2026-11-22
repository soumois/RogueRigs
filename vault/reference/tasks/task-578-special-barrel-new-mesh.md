---
id: task-578-special-barrel-new-mesh
description: "Global task: Special barrels secondary objective keeps its rules but gets a new silhouette that does not read as the normal barrel: proposals, owner Meshy mesh, integration."
parent: tasks-done-index
kind: task
status: done
---
# Special barrel: new explosive object mesh, rules unchanged

- request: Owner words 2026-11-20, first message: "Genre je n'ai vu pratiquement aucun objectives secondaire et quand j'ai trouvé une boxe noire à détruire, il m'a fallu du temps pour comprendre qu'il fallait que j'améne un kamikaze pour la détruire, je n'ai pas aimé ). Le tonneau ok, mais il faudrait autre chose qu'un tonneau, meme avec quelques modifications dessus la shape est là même ça ne va pas ( et j'en ai croisé qu'un ) Il faudrait plutôt quelque chose qui se ramasse ou se creuse. La boxe, pour l'instant il faudrait juste pouvoir la détruire. ( lorsqu'elle prend des tirs, il faut qu'on comprenne qu'elle prends des dégats et puis elle se détruit ( environ 150 pv et il faut plus d'espace autour )". Second message: "ok pour les trois, tu peux laisser un équivalent tonneau explosif à détruire, mais il faut revoir le mesh. Tu peux utiliser l'api chatgpt que tu as accés pour faire des propositions visuels pour le tout et je passerais par Meshy pour les génerer pour ces tâches". Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (his Rogue Rigs run), C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor run, comparison). Relay observation: level 1 BLACK BOXES went 0/3 to 1/3 near 1:15 and never moved again; level 2 SPECIAL BARRELS stayed 0/6. This global covers the special barrel point ("tu peux laisser un équivalent tonneau explosif à détruire, mais il faut revoir le mesh"). Art pipeline (owner 2026-11-20): the crew makes the visual proposals with GPT Image 2 (the ChatGPT image API, agent-art); the owner picks one and generates the 3D mesh himself in Meshy; integration waits for his files. Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q4 accepted.
- goal: The special-barrel objective stays an explosive thing to destroy but looks clearly different from the normal barrel, using the owner's Meshy mesh.
- acceptance: A1 four proposals of an explosive objective object whose silhouette is not a barrel were shown and the owner picked one; A2 the owner's Meshy mesh replaces the special barrel in game; A3 next to a normal barrel in one frame the two are told apart at the game camera; A4 rules unchanged: health 20, explodes 1.5 s after 0, danger circle, shake and blink fuse feedback work on the new mesh, 16 per level, 6 to destroy, the HUD counter rises on each destruction; A5 captures show C1..C3.
- gdd_check: Read objective-variants, barrel, art-prompts. No conflict: look only, rules kept (owner rule: rules versus rendering). Main colour orange kept by default because orange means explodes (readability-rules); the HUD label SPECIAL BARRELS is kept unless the owner renames it (Q4). No open value. No code read.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-21, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-21T17:13:47Z
- waiting_for: none
- executor_tokens: input 436, cache write 868527, cache read 44584506, output 153851
- executor_usage: runs 1, turns 205, context start 17k peak 384k, resumes 8, 887 min, units 6.31 M, USD 16.34
- planning_tokens: input 7, cache write 18874, cache read 155568, output 7714
- planning_usage: ab66ba74 "Plan secondary objectives rework" 1/3 (tasks 577, 578, 579), units 0.08 M, USD 0.28
- result: A1 four non-barrel proposals, owner picked C (cell pack); A2 his Meshy mesh, corrected per his four points, replaces the special barrel in game; A3 seen next to a normal barrel at the game camera, x2 since 06 (Saved/Captures/t578_06scan/c1_compare.png); A4 rules unchanged (one barrel cell, health 20, 1.5 s fuse, danger circle, blink, 16 per level, 6 to destroy, counter; tests and captures); A5 C1..C3 seen (Saved/Captures/t578_04/, t578_06/). Owner follow-ups, provisional: lamp on its own slot blinking orange; crate x2 with collision and shadow; since 07 every special barrel on walkable open floor with its overhang and FreeCells 2 rings of floor, none in or against rock (0 on 4 layouts and 24 generated levels; Saved/Captures/t578_07scan/contact_sheet.png). GDD objective-variants not updated (white beacon, size, open-floor placement replacing walls and rock masses): to the planner. Budget overrun: about 200 turns / 6 M units against 90 / 1.5 M (standard): proposals with two provider refusals, four resumes (pick, Meshy mesh, x2, placement), mesh corrections, C++ mesh swap, scale and placement rewrite, 10 -game runs.

## Questions
Decided 2026-11-21 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-21.
- Q4 Nouvel objet explosif. Défaut : mêmes règles (20 PV, explose 1,5 s après, 16 par niveau, 6 à détruire) ; couleur principale orange gardée (orange = explose) ; silhouette qui n'est pas un tonneau, 4 pistes proposées par exemple grappe de bonbonnes de gaz sous pression, cellule de carburant instable, pack de charges de minage, réservoir sphérique ; le nom HUD reste SPECIAL BARRELS sauf si tu veux le changer d'après l'objet choisi.

## Subtasks
1. task-578-01-special-barrel-look-proposals (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-01-special-barrel-look-proposals.md) — art: four non-barrel explosive object proposals, owner pick, turnaround for his Meshy generation
2. task-578-02-special-barrel-mesh-import (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-02-special-barrel-mesh-import.md) — 3d: owner Meshy mesh of the explosive object cleaned and imported
3. task-578-03-special-barrel-mesh-wire (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-03-special-barrel-mesh-wire.md) — bp: special barrel uses the new mesh with fuse shake, blink, explosion and beacon working
4. task-578-04-special-barrel-capture (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-04-special-barrel-capture.md) — capture: game captures of the new explosive object beside a normal barrel and during its fuse
5. task-578-05-special-barrel-doc (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-05-special-barrel-doc.md) — doc: bp and asset nodes of the special barrel updated
6. task-578-06-special-barrel-scale-up (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-06-special-barrel-scale-up.md) — cpp: follow-up after the owner saw the captures (2026-11-21, "Tu peux le faire 2 fois plus gros, il faut qu'il ressorte"): crate x2, collision and free space with it
7. task-578-07-special-barrel-open-floor (vault/reference/tasks/task-578-special-barrel-new-mesh/task-578-07-special-barrel-open-floor.md) — cpp: follow-up after the owner played (2026-11-21, "Il y a encore, des cas ou c'est dans le mur"): special barrels on open floor, none in or against a wall

## Relations
- [[tasks-done-index]] — parent index.
- [[task-578-01-special-barrel-look-proposals]] — step 1, art.
- [[task-578-02-special-barrel-mesh-import]] — step 2, 3d.
- [[task-578-03-special-barrel-mesh-wire]] — step 3, bp.
- [[task-578-04-special-barrel-capture]] — step 4, capture.
- [[task-578-05-special-barrel-doc]] — step 5, doc.
- [[task-578-06-special-barrel-scale-up]] — step 6, cpp follow-up: crate twice as big.
- [[task-578-07-special-barrel-open-floor]] — step 7, cpp follow-up: open floor placement.
