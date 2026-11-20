---
id: task-565-elite-shooter-lob-shot
description: "Global task: elite shooter always lobs at constant speed, landing as the circle fills; raised arm, bigger shell, longer trail."
parent: tasks-done-index
kind: task
status: done
---
# Elite shooter: visible lob shot timed to the circle

- request: Owner 2026-11-20, verbatim: "Le boss tireur tire en cloche, mais ça ne se voit pas dans l'animation : il doit avoir le bras plus haut selon la cloche. On doit voir le projectile être tiré avec une traînée plus longue, et le projectile peut être un peu plus gros. Le projectile touche le sol au moment où le cercle est rempli. Il ne va pas plus vite selon la distance : le robot tire plus tôt si nécessaire pour correspondre au cercle. Il faut une cloche minimum, même s'il tire tout près.". Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: The elite shooter lob reads on screen: arm raised to the arc, shell visible in flight with a long trail, impact exactly at the full circle.
- acceptance: A1 every elite shooter shell flies a lob, with or without line of sight, and at the closest range its apex is still at least the minimum height; A2 the shell horizontal speed is the same at any distance; the robot fires earlier for a far target; A3 the shell touches the ground when the growing circle reaches the zone edge (within one frame at 60 fps), and the damage applies then, rules unchanged (250 uu, 1.5 s fill, hurts the miner only, breaks no rock); A4 when the flight is longer than 1.5 s the shot leaves before the circle appears; A5 at firing the arm points up along the launch angle, higher for a higher arc; A6 the shell is 1.5 x its earlier size and its trail twice as long; A7 rate of fire (one ground shot every 2.5 s, on screen only) unchanged.
- gdd_check: Read objective-variants (elite shooter attack: "Straight fast shell with line of sight, lobbed shell over the rock without": conflict with "cloche minimum, même s'il tire tout près", replaced by default edit: always lobbed) and ground-telegraph (danger circle, fill 1.5 s). Open values, asked with defaults: minimum apex, shell speed, size and trail factors, case flight longer than the fill. Aim look is a separate global (task after this one).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-20, "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste")
- milestone: M2
- next_step: none
- started: 2026-11-20T11:55:43Z
- waiting_for: none
- executor_tokens: input 228, cache write 264170, cache read 20563603, output 98526
- executor_usage: runs 1, turns 110, context start 16k peak 277k, resumes 4, 27 min, units 2.88 M, USD 7.41
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: A1-A7 met: every elite shell lobbed (apex at least 200 above the muzzle at 300 uu), horizontal speed 533 at every range, impact at circle full within one frame, far flights over 1.5 s leave before the circle, arm raised to the launch angle (60-83 deg) then back, shell 1.5x with a 0.7 s red ribbon trail, cadence 2.5 s unchanged; tests RogueRigs.Shooter 9/9; frames Saved/Captures/t565_04_sheet.png. The trail had no earlier asset: 2x measured against the 0.35 s pickup ribbon. Over the standard budget (110 turns, 2.88 M units): arm rig built in MF_RobotAnimWPO (no arm pose existed), muzzle fix, new trail asset.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Tous les tirs de l'élite tireur passent en cloche, y compris avec ligne de vue (le tir droit rapide disparaît). Défaut : oui.
- Q2 Vitesse du projectile : constante, celle du tir en cloche actuel ; cloche minimum : sommet au moins 200 uu au-dessus du canon, même tout près. Défaut : ces valeurs, provisoires.
- Q3 Si le vol dure plus que les 1,5 s de remplissage du cercle (cible lointaine), le robot tire avant que le cercle apparaisse et l'impact tombe toujours au cercle plein. Défaut : oui (l'autre option : allonger le remplissage pour ces tirs).
- Q4 « Un peu plus gros » = projectile 1,5 x ; traînée 2 x plus longue. Défaut : ces facteurs.

## Subtasks
1. task-565-01-cpp-trajectory (vault/reference/tasks/task-565-elite-shooter-lob-shot/task-565-01-cpp-trajectory.md) — cpp: always-lob trajectory, constant speed, minimum apex, fire time so the impact lands at the full circle
2. task-565-02-bp-arm (vault/reference/tasks/task-565-elite-shooter-lob-shot/task-565-02-bp-arm.md) — bp: elite shooter arm raised to the launch angle at the shot
3. task-565-03-bp-shell (vault/reference/tasks/task-565-elite-shooter-lob-shot/task-565-03-bp-shell.md) — bp: elite shell 1.5 x size and trail twice as long
4. task-565-04-capture (vault/reference/tasks/task-565-elite-shooter-lob-shot/task-565-04-capture.md) — capture: check the lob in game
5. task-565-05-doc (vault/reference/tasks/task-565-elite-shooter-lob-shot/task-565-05-doc.md) — doc: sys and bp nodes of the elite shell, arm and timing

## Relations
- [[tasks-done-index]] — parent index.
- [[task-565-01-cpp-trajectory]] — step 1, cpp.
- [[task-565-02-bp-arm]] — step 2, bp.
- [[task-565-03-bp-shell]] — step 3, bp.
- [[task-565-04-capture]] — step 4, capture.
- [[task-565-05-doc]] — step 5, doc.
