---
id: task-590-black-box-double-size
description: "Global task: black box secondary objective shown and colliding at twice its size, placement reserving the larger footprint."
parent: tasks-done-index
kind: task
status: done
---
# Black box twice as big

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)." = the plan and the defaults of Q4 accepted.
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the fourth point (black box size doubled). The relay saw it as a réglage; planned here because the footprint is a choice (Q4).
- goal: The black box reads twice as big in game, and its collision and placement follow its new size.
- acceptance: A1 the black box is shown at twice its task-577 size, collision with it (shots and miner hit what is seen), per Q4; A2 placement keeps the free floor rings around its new edge on generated levels and layouts, 8 per level, 3 to destroy, none in rock; A3 health 150, hit flash, health bar above its new top, break-apart, magenta chip and white beacon still work; black box tests pass; A4 one -game launch and one sheet beside the task-577 capture.
- gdd_check: Read objective-variants (black box 2 × 2, FreeCells, look), task-577, task-578 (special barrel x2 precedent: drawn x2 with collision, grid property). No conflict. Footprint is a choice, asked in Q4, edit on objective-variants. Family written comportement because only task-reglage.js writes reglage. No code read.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults).")
- milestone: M2
- next_step: none
- started: 2026-11-22T05:14:18Z
- waiting_for: none
- executor_tokens: input 82, cache write 121946, cache read 4039148, output 27331
- executor_usage: runs 1, turns 41, context start 17k peak 135k, resumes 0, 9 min, units 0.69 M, USD 1.96
- planning_tokens: input 8, cache write 36377, cache read 229172, output 5998
- planning_usage: a9b9c13b "Plan aim assist and run feedback" 1/5 (tasks 587, 588, 589, 590, 591), units 0.10 M, USD 0.35
- result: Black box 4 x 4 cells (grid BlackBoxCells 4), pod drawn x2 (ARRBlackBox BodyScale 2), collision top 180, health bar 175 and damage numbers 200 above the new top; placement keeps 3 free rings from the new edge, 8 per level on fine, l2, l3, l4; aim assist outline read from the real footprint. Tests: BlackBox 3/3, Weapons 20/20, SecondaryObjective 1/1. Capture Saved/Captures/t590_02/compare.png. Over the light budget (about 41 turns, 0.69 M): AimAssistObjects test spot finder and rr.BlackBox.Goto had to follow the bigger square. Commits 36786505, c31752f0, 309f1deb.

## Questions
Decided 2026-11-22 (owner "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)."): every default below is accepted; values provisional, owner 2026-11-22.
- Q4 Boîte noire x2. Défaut : affichée deux fois plus grande, collision aussi, elle occupe donc 4 × 4 cases au lieu de 2 × 2 ; les 3 anneaux de sol libre sont comptés depuis son nouveau bord ; 150 PV et le reste inchangés. (Autre choix, comme le baril spécial : seul le dessin double, elle déborde de ses 2 × 2 cases sur le sol libre.)

## Subtasks
1. task-590-01-black-box-double-size-scale (vault/reference/tasks/task-590-black-box-double-size/task-590-01-black-box-double-size-scale.md) — cpp: Black box at twice its size with collision and placement per Q4
2. task-590-02-black-box-double-size-capture (vault/reference/tasks/task-590-black-box-double-size/task-590-02-black-box-double-size-capture.md) — capture: One -game launch, one sheet of the bigger black box beside the task-577 look
3. task-590-03-black-box-double-size-doc (vault/reference/tasks/task-590-black-box-double-size/task-590-03-black-box-double-size-doc.md) — doc: Black box and arena grid docs state the new size

## Relations
- [[tasks-done-index]] — parent index.
- [[task-590-01-black-box-double-size-scale]] — step 1, cpp.
- [[task-590-02-black-box-double-size-capture]] — step 2, capture.
- [[task-590-03-black-box-double-size-doc]] — step 3, doc.
