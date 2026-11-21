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
- started: 2026-11-21T17:04:43Z
- waiting_for: none
- executor_tokens: input 376, cache write 816156, cache read 34179236, output 125022
- executor_usage: runs 1, turns 176, context start 17k peak 331k, resumes 7, 876 min, units 5.06 M, USD 13.42
- planning_tokens: input 7, cache write 18874, cache read 155568, output 7714
- planning_usage: ab66ba74 "Plan secondary objectives rework" 1/3 (tasks 577, 578, 579), units 0.08 M, USD 0.28
- result: Done. 4e72d010. Owner 2026-11-21 'Tu peux le faire 2 fois plus gros, il faut qu'il ressorte'; defaults relayed while he is away, provisional: grid SpecialBarrelScale 2 (crate about 134 x 128 x 174 uu, centred on its one grid cell, overhanging half a cell into each neighbour), collision instance and blob shadow scaled with it, FreeCells 2 for wall barrels (one free ring beyond the overhang). The logical grid cell stays one barrel cell (a real 2 x 2 footprint would split health, fuse and explosion over 4 barrel cells). Buried rock-mass barrels: the crate top rises just above the rim of their rock pit; a height cap was tried and reverted (it shrank them back below x2). Seen: x1 against x2 next to a normal barrel Saved/Captures/t578_06scan/c1_compare.png; fuse, danger circle, white blink, explosion Saved/Captures/t578_06/zoom.png; counter 0/6 -> 1/6 Saved/Captures/t578_06/c3_counter.png; pit Saved/Captures/t578_06b/pit.png. Build OK; SpecialBarrel 2/2, LayoutLoader 3/3. 4 launches: one froze on the game pause menu (window focus) and was rerun; Windows kept the old lowercase name cr_00.png, copied in by hand. Risk not checked: robots path through the overhang cells (grid floor) and may push against the larger collision.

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

## Relations
- [[tasks-done-index]] — parent index.
- [[task-578-01-special-barrel-look-proposals]] — step 1, art.
- [[task-578-02-special-barrel-mesh-import]] — step 2, 3d.
- [[task-578-03-special-barrel-mesh-wire]] — step 3, bp.
- [[task-578-04-special-barrel-capture]] — step 4, capture.
- [[task-578-05-special-barrel-doc]] — step 5, doc.
- [[task-578-06-special-barrel-scale-up]] — step 6, cpp follow-up: crate twice as big.
