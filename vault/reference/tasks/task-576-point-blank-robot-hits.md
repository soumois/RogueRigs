---
id: task-576-point-blank-robot-hits
description: "Global task: close robots missed because the mouse aim lands on the floor beyond them; aim at the robot under the cursor, aim assist raised a little."
parent: tasks-done-index
kind: task
status: done
---
# Burst rifle shots must hit robots very close to the miner

- request: Owner 2026-11-20: "Regarde, mais j'ai l'impression de rater souvent les robots lorsqu'ils sont très proche de moi. ( est-ce possible que parceque la collision de la balle pop à l'intérieur d'eux, ils ne se detectent pas ?" Video: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4. After the main session listed three suspects (shot leaving from the hand Muzzle offset sideways and parallel to the aim so it passes beside a small robot hugging the miner; aim assist at very short range; robots overlapping the start of the miner-axis to Muzzle sweep not raising a hit), the owner answered: "ok pour les trois" (investigate all three). Owner answer 2026-11-20 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted. After subtask 01 (none of the three suspects misses, 720/720 hits when the shot is aimed at the robot; the misses come from the mouse aim projected on the floor beyond a close robot, 10 to 98 degrees off, 180 for a heavy below the miner on screen), the owner chose option A, verbatim: "La A et augmente un peu le AIM Assist aussi". Owner answer 2026-11-21 to Q5-Q8 (relayed, verbatim): "ok" = defaults of Q5, Q6, Q7, Q8 accepted.
- goal: A miner aiming the mouse at a robot in contact or very close hits it every time, for the chaser and the heavy, on every side of the miner including below it on screen: a cursor over a robot aims at that robot centre, the floor point stays elsewhere; the burst rifle aim assist is raised a little (Q5); the shot keeps its look (leaves from the Muzzle, flat, parallel to the aim).
- acceptance: A1 done in subtask 01 (video and per-suspect verdicts written); A2 done in subtask 01 (RogueRigs.Weapons.PointBlank, 720/720 when aimed at the robot); A3 an automated test puts the mouse cursor on the body of a chaser and of a heavy at contact and at gaps up to 100 uu, all around the miner including below it on screen, and every shot hits (the 131/192 and 120/192 cases of subtask 01 become all hits); a cursor on bare floor still aims at the floor point under it, unchanged; A4 the aim assist uses the Q5 value for both angles, the existing aim assist tests pass with only the expectations of the old value updated, and the Q4 rule (a robot crossed by the raw aim line within 100 uu wins over the assist) holds; A5 stick aim, shots at robots farther than 100 uu, rock blocking, pierce and the rest of the existing weapon, aim and projectile tests are unchanged; A6 one -game run with robots pushed against the miner, the cursor put on them on several sides including below the miner: hits seen (damage numbers or impact bursts), the shot still leaves from the Muzzle, and the aim laser shows what Q7 decides; frames sent to the owner with what is unverified said plainly.
- gdd_check: Read burst-rifle, miner (aim assist), verification-levels; after subtask 01, _authoring for the hand edit of miner. No conflict: option A changes only where the mouse aim points, not the shot origin or look of burst-rifle. Edited 2026-11-20: miner gets the "Mouse aim on a robot" line (owner decision) and the aim assist angles 5 -> 8 degrees (planner default for "un peu", accepted by the owner 2026-11-21, Q5). If the angle is a WeaponStats.csv value the CSV is the place to change it. Q5-Q8 decided 2026-11-21 at their defaults. In M1 scope. No code read by the planner.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-20, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-21T01:24:30Z
- waiting_for: none
- executor_tokens: input 262, cache write 385670, cache read 16649731, output 100648
- executor_usage: runs 2, turns 127, context start 16k peak 236k, resumes 3, 34 min, units 2.65 M, USD 7.27
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: A1-A2 in subtask 01. A3: RogueRigs.Weapons.PointBlank cursor cases on the chaser and the heavy, contact to 100 uu, 8 bearings including below the miner on screen, body centre, sides and legs: 768/768 hits each (were 131/192 and 120/192); cursor on bare floor aims at the floor point. A4: WeaponStats.csv BurstRifle AimAssistDeg 8 (turn and cone), AimAssist test bound updated only, Q4 kept. A5: RogueRigs.Weapons 17/17, Turret plus PlaceTurretInputKillsRobot 8/8. A6: -game frames Saved/Captures/task576-pointblank2/owner_sheet.png: hits on a chaser in contact and a heavy below the miner, flash at the rifle; the laser line is not visible while the cursor is on a robot in contact (cut at the robot, Q7). Commits f574afc2, 03750f47, 577507d7. Budget overrun: 121 turns, 2.52 M units over the standard 90 / 1.5 M, subtask 01 run counted plus the in-game heavy body defect and its fix.

## Questions
Decided 2026-11-20 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Si le test montre que la balle passe à côté d'un robot collé au mineur parce qu'elle part du canon décalé, comment corriger ? Défaut : la balle continue de partir du canon, à plat, parallèle à la visée, même rendu ; on élargit seulement la vérification déjà faite entre l'axe du mineur et le canon pour qu'un robot au contact devant le mineur, sur la ligne de visée, soit touché. (Autre option : la balle part du canon vers le point visé, en convergeant, ce qui change un peu sa trajectoire à l'écran.)
- Q2 Jusqu'où compte « très proche » pour le test et la règle ? Défaut : du contact jusqu'à 100 uu d'écart, robot pile sur la ligne de visée ou décalé de chaque côté jusqu'à sa demi-largeur, avec un chaser (petit) et un heavy (gros).
- Q3 Quelles armes ? Défaut : le fusil à rafales seulement (tir principal et les 3 tirs du tir 4 directions s'ils partent aussi du canon) ; le fusil à pompe et les tourelles ne sont pas touchés.
- Q4 Si l'aide à la visée dévie la balle vers un autre robot à bout portant et fait rater celui collé, que faire ? Défaut : à bout portant (jusqu'à 100 uu), un robot que la ligne de visée brute traverse passe avant l'aide à la visée, qui ne dévie alors pas ; les 5 degrés et le reste de la règle ne changent pas.
Asked 2026-11-20 after subtask 01; decided 2026-11-21 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-21.
- Q5 « Augmente un peu l'aide à la visée » : de combien ? Défaut : 5 -> 8 degrés, pour les deux angles (déviation maximale et cône de recherche des robots) ; toujours fusil à rafales seulement, tir principal seulement. (Autres choix : 7 ou 10.)
- Q6 La visée sur un robot sous le curseur (option A) vaut pour la souris seulement ; le stick garde sa direction actuelle. Défaut : oui, souris seulement ; l'aide à la visée augmentée vaut pour la souris et le stick.
- Q7 Le laser de visée au sol suit-il le nouveau point visé (le centre du robot sous le curseur) ? Défaut : oui, il montre la visée réelle hors aide, donc vers le robot sous le curseur ; toujours aucun retour visuel de l'aide à la visée.
- Q8 Quels objets sous le curseur attirent la visée, et le bouton tourelle change-t-il ? Défaut : tous les robots vivants (chaser, kamikaze, shooter, heavy), jamais les barils ni les blocs ; à toute distance ; la tourelle se pose toujours au point du sol sous le curseur, comme aujourd'hui.

## Subtasks
1. task-576-01-point-blank-test (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-01-point-blank-test.md) — cpp: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses
2. task-576-02-point-blank-fix (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-02-point-blank-fix.md) — cpp: Mouse aim at the centre of a robot under the cursor (option A) and aim assist raised to the Q5 value, with the point-blank cursor test
3. task-576-03-point-blank-game-check (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-03-point-blank-game-check.md) — capture: One -game run with robots against the miner, shot at contact, frames to the owner
4. task-576-04-point-blank-doc (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-04-point-blank-doc.md) — doc: Update the weapon system doc with the point-blank hit rule and the new test

## Relations
- [[tasks-done-index]] — parent index.
- [[task-576-01-point-blank-test]] — step 1, cpp.
- [[task-576-02-point-blank-fix]] — step 2, cpp.
- [[task-576-03-point-blank-game-check]] — step 3, capture.
- [[task-576-04-point-blank-doc]] — step 4, doc.
