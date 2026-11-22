---
id: task-589-aim-assist-objects
description: "Global task: barrels and the shootable secondary objectives join the aim assist candidates, same angles, no priority."
parent: tasks-done-index
kind: task
status: done
---
# Aim assist also targets barrels, special barrels and black boxes

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)." = the plan and the defaults of Q3 accepted.
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the third point (barrels and objectives to destroy as aim assist targets).
- goal: The burst rifle aim assist bends shots toward barrels, special barrels and black boxes as it does toward robots.
- acceptance: A1 a shot passing within the assist angle of a normal barrel, a special barrel or a black box, with no rock between, is deflected to it and hits it, at the aim point set by task-588 (nearest outline point + 10 uu toward its centre, owner 2026-11-22 Q2 of task-588); A2 targets per Q3: armored crates, rare ore veins, console and chests are never assist targets; A3 between a robot and an object the one needing the smallest correction is chosen (Q3); A4 a shot that would already hit any of these targets is not deflected; A5 the existing aim assist, point-blank and weapon tests pass, only expectations about barrels never being targets updated.
- gdd_check: Read miner (aim assist: "Barrels are never assist targets"), objective-variants (black box 150 health shootable, special barrel 20 health, armored crate not damaged by shots, rare ore dug), barrel, task-576 Q8. Conflict: the GDD excludes barrels; the owner asks to include them: rule replaced, edits on miner. Targets limited to what shots can destroy (Q3 default). The cursor-on-robot aim of task-576 stays robots only (not requested). Not seen in play (the assist has no visual feedback): tests only. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults).")
- milestone: M2
- next_step: none
- started: 2026-11-22T04:56:15Z
- waiting_for: none
- executor_tokens: input 140, cache write 209504, cache read 9948010, output 76771
- executor_usage: runs 1, turns 70, context start 17k peak 222k, resumes 0, 17 min, units 1.64 M, USD 4.57
- planning_tokens: input 8, cache write 36377, cache read 229172, output 5998
- planning_usage: a9b9c13b "Plan aim assist and run feedback" 1/5 (tasks 587, 588, 589, 590, 591), units 0.10 M, USD 0.35
- result: Done. Barrels, special barrels and black boxes are burst rifle aim assist targets like robots (commit 67b9b3b7): same distance cone, no priority (smallest turn whose turned shot meets it first), aim at the nearest outline point 10 uu inside (barrels round, black box square); a shot already on any target is not turned; armored crates, rare ore veins, console and chests never targeted. A1-A5 checked by RogueRigs.Weapons (20/20, new AimAssistObjects). Docs c60fb073. Not seen in play (no visual feedback, tests only). Budget ALERT: 70 turns, 1.64 M units over the standard 1.5 M; cause: five build and test rounds to find a test shooting spot whose edge line was clear of rock (special barrel case), plus diagnostics.

## Questions
Decided 2026-11-22 (owner "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)."): every default below is accepted; values provisional, owner 2026-11-22.
- Q3 Cibles et priorité. Défaut : barils rouges, barils spéciaux (caisses orange) et boîtes noires deviennent des cibles de l'aide comme les robots, mêmes angles ; pas de priorité, la cible qui demande la plus petite correction gagne ; les caisses blindées (les tirs ne les abîment pas), les filons de minerai rare, la console et les coffres ne sont jamais ciblés. (Autre choix : les robots passent toujours avant les objets.)

## Subtasks
1. task-589-01-aim-assist-objects-targets (vault/reference/tasks/task-589-aim-assist-objects/task-589-01-aim-assist-objects-targets.md) — cpp: Barrels, special barrels and black boxes become aim assist candidates per Q3, with tests
2. task-589-02-aim-assist-objects-doc (vault/reference/tasks/task-589-aim-assist-objects/task-589-02-aim-assist-objects-doc.md) — doc: Weapon system doc lists the aim assist targets

## Relations
- [[tasks-done-index]] — parent index.
- [[task-589-01-aim-assist-objects-targets]] — step 1, cpp.
- [[task-589-02-aim-assist-objects-doc]] — step 2, doc.
