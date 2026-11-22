---
id: task-591-miner-stuck-backing-dig
description: "Global task: a miner walking backward into rock while aiming away gets the drone to dig it and is never stuck."
parent: tasks-done-index
kind: task
status: done
---
# Miner backing into rock gets it dug, never stuck

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :. Owner answer 2026-11-22 (relayed by the main session, verbatim): "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)." = the plan and the defaults of Q5 accepted.
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the fifth point (2:21 to 2:24 of the video: he backs into the rock behind him to mine it and stays stuck).
- goal: Whatever the miner aims at, walking into rock makes the drone dig that rock, and the miner moves on as it breaks.
- acceptance: A1 the executor describes what the video shows at 2:21-2:24 (aim, movement, drone, blocks) before deciding a cause; A2 an automated test reproduces it: miner aiming one way and moving into rock on the other side (backward, and to the sides): the drone digs the touched rock and the miner advances as it breaks, never stuck longer than the dig time; A3 digging forward, the diagonal-corner rule and the existing drone dig tests are unchanged; A4 one -game run: miner backing into rock while aiming away, the rock behind is dug and he walks through; frames sent to the owner, unverified points said.
- gdd_check: Read drone (Dig: "an arc of blocks in front of the miner", diagonal contact rule), miner ("Standing against a block makes the drone dig it"). "In front" is ambiguous with backward movement: clarified by Q5, edit on drone. Defect not diagnosed by the planner. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-22, "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults).")
- milestone: M2
- next_step: none
- started: 2026-11-22T05:23:37Z
- waiting_for: none
- executor_tokens: input 124, cache write 141854, cache read 6169578, output 34138
- executor_usage: runs 1, turns 60, context start 17k peak 155k, resumes 3, 12 min, units 0.97 M, USD 2.63
- planning_tokens: input 8, cache write 36377, cache read 229172, output 5998
- planning_usage: a9b9c13b "Plan aim assist and run feedback" 1/5 (tasks 587, 588, 589, 590, 591), units 0.10 M, USD 0.35
- result: Done. Cause (video 2:21-2:24): the miner was in the console hack zone; the drone stayed on the hack (RequestArcDig refused in Hack) so backing into rock never dug it. Fix ae5b80c4: a push into rock (any aim) ends the hack and digs; contact without push keeps the hack. Test Dig.PushIntoRockAnyAim; Dig 20/20, Console 6/6; -game capture task591-backdig2 shows the miner backing through rock during a hack. Doc sys-drone-dig.

## Questions
Decided 2026-11-22 (owner "Owner answers 2026-11-22 (relayed, verbatim). On Q2: "Q2 : En vrai si je tire à droite du robot ça devrait toucher le coté droit du robot ( ex si c'est le coté droit, il faudrait détecter qu'on voulait viser ce robot et savoir quelle partie et la plus proche, une fois une que tu as le point, le point de visée = point trouver + 10*vector normalisé de la direction du centre par rapport au point, comme ça on touche le bord un peu enfoncé vers le centre )". Then: "le reste par défaut" (Q1, Q3, Q4, Q5 at their defaults)."): every default below is accepted; values provisional, owner 2026-11-22.
- Q5 Creuser en reculant. Défaut : le drone creuse toujours la roche que le mineur touche, du côté où il pousse, quelle que soit sa visée ou son orientation ; reculer ou se déplacer de côté dans la roche la creuse aussi, et le mineur ne reste jamais bloqué contre elle.

## Subtasks
1. task-591-01-miner-stuck-backing-dig-fix (vault/reference/tasks/task-591-miner-stuck-backing-dig/task-591-01-miner-stuck-backing-dig-fix.md) — cpp: Watch the video at 2:21-2:24, reproduce in a test, make backing into rock dig it per Q5
2. task-591-02-miner-stuck-backing-dig-capture (vault/reference/tasks/task-591-miner-stuck-backing-dig/task-591-02-miner-stuck-backing-dig-capture.md) — capture: One -game run of the miner backing into rock while aiming away
3. task-591-03-miner-stuck-backing-dig-doc (vault/reference/tasks/task-591-miner-stuck-backing-dig/task-591-03-miner-stuck-backing-dig-doc.md) — doc: Drone dig doc states the dig side rule

## Relations
- [[tasks-done-index]] — parent index.
- [[task-591-01-miner-stuck-backing-dig-fix]] — step 1, cpp.
- [[task-591-02-miner-stuck-backing-dig-capture]] — step 2, capture.
- [[task-591-03-miner-stuck-backing-dig-doc]] — step 3, doc.
