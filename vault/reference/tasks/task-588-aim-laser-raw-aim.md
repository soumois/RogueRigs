---
id: task-588-aim-laser-raw-aim
description: "Global task: the aim laser follows the cursor or stick only; aim assist and robot-under-cursor targeting change the bullet angle, never the laser."
parent: tasks-done-index
kind: task
status: done
---
# Aim laser never moved by the aim assist; only the bullets turn

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)." = the plan and the defaults of Q2 accepted.
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the second point (the aim laser must not move with the assist).
- goal: The aim laser always shows the player's raw aim and moves smoothly with the cursor or stick; whatever helps the shot (aim assist, robot under the cursor of task-576) only changes the bullets' angle.
- acceptance: A1 the owner's video shows where the laser moves without his input, and the executor records which mechanism moved it; A2 with the mouse, moving the cursor across a robot or near one, the laser direction changes continuously, passes under the cursor on screen and never jumps or snaps to a robot; with the stick it follows the stick only; A3 bullet aim point per the owner's Q2 rule: when the assist picks a target, the bullet goes to the point of its outline nearest to the raw aim, moved 10 uu toward its centre (a shot to the right of a robot hits its right side just inside the edge; tests at several offsets left and right, close and far, check the hit side); with the cursor over a robot the bullet aims at the point of the robot under the cursor (planner reading of Q2), and the task-576 point-blank cursor test still hits 768/768; A4 the laser still stops on the first robot, barrel or rock on its own line; A5 one -game run: frames with the cursor beside and over close and far robots show the laser on the cursor while the shots bend to the robot; frames sent to the owner with what is unverified said plainly.
- gdd_check: Read miner (aim assist, mouse aim on a robot), aim-indicator, task-576 (Q7: laser followed the robot under the cursor). Conflict: task-576 Q7 made the laser turn to the robot under the cursor; the owner now wants the laser untouched and the bullets turned. Q2 replaces Q7; edits on miner and aim-indicator. Owner Q2 answer 2026-11-22 (custom, not the default): the bullet no longer aims at the target centre but at the nearest outline point + 10 uu toward the centre; written by hand on miner (aim assist aim point, mouse aim on a robot). The cursor-over-robot case is a planner reading of his rule (point under the cursor), flagged to him. The rule is shared with task-589 (same aim point for barrels and objectives). The miner GDD already said the laser keeps the raw aim for the assist; what moved it in the video is not diagnosed here. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults).")
- milestone: M2
- next_step: none
- started: 2026-11-22T04:37:57Z
- waiting_for: none
- executor_tokens: input 142, cache write 212948, cache read 9413245, output 68055
- executor_usage: runs 1, turns 68, context start 17k peak 226k, resumes 4, 18 min, units 1.55 M, USD 4.31
- planning_tokens: input 8, cache write 36377, cache read 229172, output 5998
- planning_usage: a9b9c13b "Plan aim assist and run feedback" 1/5 (tasks 587, 588, 589, 590, 591), units 0.10 M, USD 0.35
- result: A1: the laser moved without input because task-576 aimed the miner at the centre of the robot under the cursor every tick (ARRMiner::ApplyMouseAimRay); the assist never moved it. A2-A4 pass: aim and laser now always the raw aim (cursor sweep test, captures laser2 s1-s5, no snap); bullets turn to the robot point under the cursor or, by the assist, to the outline point nearest the raw shot 10 uu inside (owner Q2; RogueRigs.Weapons 19/19, AimEdge new, PointBlank cursor 768/768 chaser and heavy); laser still stops on robots and rock. A5: frames sent; unverified: far-robot bend in game (no burst caught), exact 10 uu impact depth (tests only). Commits cc298586, f60b8e5f (rr.Debug.AimCursor), 64263279. ALERT: executor run 1.55 M units over the 1.5 M standard budget (68 turns): cause the 5 capture launches, the real cursor not reaching a background -game window and the slomo stretching the rifle reload.

## Questions
Decided 2026-11-22 (owner "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)."): Q2 was answered with the owner's own rule (see request), not the default: the laser part of the default stands, the bullets aim at the nearest outline point + 10 uu toward the centre instead of the centre; values provisional, owner 2026-11-22.
- Q2 Le laser ne bouge plus ni avec l'aide à la visée ni quand le curseur passe sur un robot (le choix Q7 de la tâche 576 est remplacé). Défaut : le laser suit le curseur en continu et passe sous lui à l'écran, sans jamais sauter vers un robot ; les balles, elles, gardent l'aide à la visée et visent toujours le centre du robot sous le curseur. (Autre choix : seule l'aide à la visée ne bouge plus le laser, et il continue de sauter vers le robot sous le curseur.)

## Subtasks
1. task-588-01-aim-laser-raw-aim-fix (vault/reference/tasks/task-588-aim-laser-raw-aim/task-588-01-aim-laser-raw-aim-fix.md) — cpp: Watch the owner video, then make the laser follow the raw aim only while bullets keep the assist and robot-under-cursor aim, with tests
2. task-588-02-aim-laser-raw-aim-capture (vault/reference/tasks/task-588-aim-laser-raw-aim/task-588-02-aim-laser-raw-aim-capture.md) — capture: One -game run: laser on the cursor, shots bending to robots, frames to the owner
3. task-588-03-aim-laser-raw-aim-doc (vault/reference/tasks/task-588-aim-laser-raw-aim/task-588-03-aim-laser-raw-aim-doc.md) — doc: Aim indicator and weapon docs state that the laser shows the raw aim only

## Relations
- [[tasks-done-index]] — parent index.
- [[task-588-01-aim-laser-raw-aim-fix]] — step 1, cpp.
- [[task-588-02-aim-laser-raw-aim-capture]] — step 2, capture.
- [[task-588-03-aim-laser-raw-aim-doc]] — step 3, doc.
