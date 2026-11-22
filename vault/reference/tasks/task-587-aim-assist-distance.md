---
id: task-587-aim-assist-distance
description: "Global task: burst rifle aim assist helps a little more far than near: angle set by target distance instead of a flat 8 degrees."
parent: tasks-done-index
kind: task
status: done
---
# Aim assist angle grows a little with distance

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)." = the plan and the defaults of Q1 accepted.
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the first point (aim assist by distance).
- goal: The burst rifle aim assist angle depends on the target distance: a little less help near, a little more far, still light.
- acceptance: A1 the deflection and search-cone angle follow the Q1 curve (near value up to the near distance, linear to the far value at the weapon range), both angles alike, values in data with 0 still meaning off; A2 automated tests show a near target taking at most the near angle and a far one up to the far angle, the existing aim assist tests pass with only the old flat-value expectations updated; A3 the task-576 point-blank rule (a robot crossed by the raw aim line within 100 uu wins over the assist) and stick, rock blocking and pierce tests are unchanged.
- gdd_check: Read miner (aim assist, provisional 8 degrees from task-576 Q5), burst-rifle, task-576. No conflict: the owner changes a provisional value into a distance curve. Values chosen by the Q1 default, edit on miner. No visual feedback (aim-indicator), so no capture. No code read.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults).")
- milestone: M2
- next_step: none
- started: 2026-11-22T04:28:34Z
- waiting_for: none
- executor_tokens: input 72, cache write 103935, cache read 2929376, output 40523
- executor_usage: runs 1, turns 36, context start 17k peak 117k, resumes 0, 9 min, units 0.63 M, USD 1.92
- planning_tokens: input 8, cache write 36377, cache read 229172, output 5998
- planning_usage: a9b9c13b "Plan aim assist and run feedback" 1/5 (tasks 587, 588, 589, 590, 591), units 0.10 M, USD 0.35
- result: Done. Burst rifle aim assist angle now follows the target distance (WeaponStats.csv BurstRifle: AimAssistDeg 7 up to AimAssistNearDistance 300 uu, linear to AimAssistFarDeg 10 at Range; same angle for cone and turn; 0 = off). A1-A3 pass: RogueRigs.Weapons 18/18 incl. new AimAssistDistance test, PointBlank and Pierce unchanged. Code 62c97760, doc c56f8099. Budget ALERT (0.63 M units vs 0.6 M light): cause the new distance test needed a runtime lane search and two build/test rounds (CRLF loss and a test path clash with the AimAssist test name).

## Questions
Decided 2026-11-22 (owner "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)."): every default below is accepted; values provisional, owner 2026-11-22.
- Q1 Courbe de l'aide selon la distance (léger). Défaut : 7 degrés pour une cible jusqu'à 300 uu du canon, puis monte en ligne droite jusqu'à 10 degrés à la portée du fusil ; même angle pour la déviation et pour le cône de recherche ; fusil à rafales, tir principal seulement, comme aujourd'hui. (Autres choix : 6 -> 10, ou 8 -> 12.)

## Subtasks
1. task-587-01-aim-assist-distance-curve (vault/reference/tasks/task-587-aim-assist-distance/task-587-01-aim-assist-distance-curve.md) — cpp: Aim assist angle from the target distance per Q1, with the tests of A2 and A3
2. task-587-02-aim-assist-distance-doc (vault/reference/tasks/task-587-aim-assist-distance/task-587-02-aim-assist-distance-doc.md) — doc: Weapon system doc states the distance angle of the aim assist

## Relations
- [[tasks-done-index]] — parent index.
- [[task-587-01-aim-assist-distance-curve]] — step 1, cpp.
- [[task-587-02-aim-assist-distance-doc]] — step 2, doc.
