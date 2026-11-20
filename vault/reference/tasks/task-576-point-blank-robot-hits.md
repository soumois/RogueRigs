---
id: task-576-point-blank-robot-hits
description: "Global task: Burst rifle shots miss robots touching the miner; a point-blank test, then the fix it shows, shot look unchanged."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Burst rifle shots must hit robots very close to the miner

- request: Owner 2026-11-20: "Regarde, mais j'ai l'impression de rater souvent les robots lorsqu'ils sont très proche de moi. ( est-ce possible que parceque la collision de la balle pop à l'intérieur d'eux, ils ne se detectent pas ?" Video: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4. After the main session listed three suspects (shot leaving from the hand Muzzle offset sideways and parallel to the aim so it passes beside a small robot hugging the miner; aim assist at very short range; robots overlapping the start of the miner-axis to Muzzle sweep not raising a hit), the owner answered: "ok pour les trois" (investigate all three). Owner answer 2026-11-20 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: A burst rifle shot aimed at a robot in contact with the miner, or very close, hits it every time, for the small chaser and for a larger robot, straight on the aim line or slightly off it; the shot keeps its look (leaves from the Muzzle, flat, parallel to the aim).
- acceptance: A1 the owner video is looked at first and what it shows at the misses (robot type, distance, side relative to the Muzzle, aim) is written in the task result before any cause is chosen; A2 an automated point-blank test places a robot touching the miner capsule and at gaps up to 100 uu, straight on the aim line and offset to each side by up to the robot half-width, for a chaser and for a heavy, fires the burst rifle and counts hits; each of the three suspects (Muzzle side offset, aim assist at short range, robot overlapping the start of the sweep) is either shown by the test to cause misses or shown not to, and the result is written per suspect; A3 after the fix every case of A2 is hit on every shot, the test passes and the existing weapon, aim assist and projectile tests still pass (only expectations the change breaks are updated); A4 shots at robots farther than 100 uu, rock blocking (no hit through a rock between miner and robot), pierce count and aim assist behaviour at normal range are unchanged, checked by the existing tests or the new one; A5 one -game run with robots pushed against the miner, the miner shooting them at contact: hits seen (damage numbers or impact bursts on the robots), and the shot still leaves from the Muzzle on the frames; frames sent to the owner with what is unverified said plainly.
- gdd_check: Read burst-rifle, miner (aim assist), verification-levels. No conflict with the request: the GDD already says a rock or robot between the miner and the Muzzle is checked first (task-412) and that shots fly parallel to the aim from the Muzzle; the fix must keep both unless the owner decides otherwise (Q1). No open value needed: the 100 uu point-blank gap and the half-width side offset are set as provisional defaults (Q2). In M1 scope. No code read by the planner; the three suspects come from the main session analysis and are not verified. Edit on confirmation: burst-rifle gets a point-blank hits line.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-20, "ok")
- milestone: M2
- next_step: task-576-02-point-blank-fix
- started: 2026-11-20T19:33:34Z
- waiting_for: owner decision: the three suspects cause no miss (720/720 hits when the aim points at the robot); the misses come from the mouse aim: a cursor on a close robot body is projected on the floor beyond it (camera 50 deg), aim 10-98 deg off, up to 180 deg for a heavy below the miner on screen (131/192 chaser, 120/192 heavy hits). Fix options: (a) default, cursor over a robot = aim at that robot centre (trace under the cursor on the robot hit capsules), floor plane otherwise; (b) raise the mouse aim plane to the shot height (simple value, helps the heavy, the chaser error flips toward the camera); (c) change nothing and close the task. Shot look unchanged in (a) and (b).
- executor_tokens: input 124, cache write 219368, cache read 8451169, output 46032
- executor_usage: runs 1, turns 59, context start 16k peak 232k, resumes 3, 13 min, units 1.35 M, USD 3.71
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: open

## Questions
Decided 2026-11-20 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Si le test montre que la balle passe à côté d'un robot collé au mineur parce qu'elle part du canon décalé, comment corriger ? Défaut : la balle continue de partir du canon, à plat, parallèle à la visée, même rendu ; on élargit seulement la vérification déjà faite entre l'axe du mineur et le canon pour qu'un robot au contact devant le mineur, sur la ligne de visée, soit touché. (Autre option : la balle part du canon vers le point visé, en convergeant, ce qui change un peu sa trajectoire à l'écran.)
- Q2 Jusqu'où compte « très proche » pour le test et la règle ? Défaut : du contact jusqu'à 100 uu d'écart, robot pile sur la ligne de visée ou décalé de chaque côté jusqu'à sa demi-largeur, avec un chaser (petit) et un heavy (gros).
- Q3 Quelles armes ? Défaut : le fusil à rafales seulement (tir principal et les 3 tirs du tir 4 directions s'ils partent aussi du canon) ; le fusil à pompe et les tourelles ne sont pas touchés.
- Q4 Si l'aide à la visée dévie la balle vers un autre robot à bout portant et fait rater celui collé, que faire ? Défaut : à bout portant (jusqu'à 100 uu), un robot que la ligne de visée brute traverse passe avant l'aide à la visée, qui ne dévie alors pas ; les 5 degrés et le reste de la règle ne changent pas.

## Subtasks
1. task-576-01-point-blank-test (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-01-point-blank-test.md) — cpp: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses
2. task-576-02-point-blank-fix (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-02-point-blank-fix.md) — cpp: Fix what the test points to so every point-blank case is hit, shot look unchanged
3. task-576-03-point-blank-game-check (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-03-point-blank-game-check.md) — capture: One -game run with robots against the miner, shot at contact, frames to the owner
4. task-576-04-point-blank-doc (vault/reference/tasks/task-576-point-blank-robot-hits/task-576-04-point-blank-doc.md) — doc: Update the weapon system doc with the point-blank hit rule and the new test

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-576-01-point-blank-test]] — step 1, cpp.
- [[task-576-02-point-blank-fix]] — step 2, cpp.
- [[task-576-03-point-blank-game-check]] — step 3, capture.
- [[task-576-04-point-blank-doc]] — step 4, doc.
