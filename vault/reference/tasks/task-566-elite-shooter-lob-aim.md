---
id: task-566-elite-shooter-lob-aim
description: "Global task: elite shooter aim becomes a dotted arc pointing at the danger circle centre; runs after task-565."
parent: tasks-done-index
kind: task
status: done
---
# Elite shooter: dotted arc aim toward the circle centre

- request: Owner 2026-11-20, verbatim: "AIM du boss tireur en cloche : ce ne doit pas être une ligne droite. Fais-moi des propositions." Owner answers 2026-11-20, verbatim: "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.". Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1 accepted.
- goal: The elite shooter aim is a dotted arc ending at the centre of its danger circle, never a straight line. Runs after task-565-elite-shooter-lob-shot (it uses its timing and arc).
- acceptance: A1 no straight aim line from the elite shooter remains; A2 on every elite shot, near and far, a dotted arc goes from the robot to the centre of the danger circle; A3 it shows with the circle and disappears at the impact or at the robot death; A4 enemy colours (red lines from a robot, orange danger circle); A5 rules unchanged (target, circle, damage, timing of task-565).
- gdd_check: Read objective-variants (elite shooter attack), ground-telegraph (danger circle, visibility rule), color-code (enemy shots and targeting laser red). Owner chose the dotted arc toward the circle centre; the edit is in the task-563 defaults (same sentence as the lob shot). Arc drawn along the shell path by default; exact look approved at the preview gate.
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
- started: 2026-11-20T14:26:45Z
- waiting_for: none
- executor_tokens: input 128, cache write 318598, cache read 7053272, output 39833
- executor_usage: runs 1, turns 55, context start 16k peak 194k, resumes 9, 130 min, units 1.30 M, USD 3.80
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: A1-A5 pass. Elite shot aim = red dotted arc (AimArc on ARREliteShell) along the shell path from the cannon to the danger circle centre, dots marching toward the impact (owner 'Points qui avancent'), larger dots inside the circle; shown with the circle, gone at impact or with the robot; no straight line from the elite (the straight red line on frames is the miner's aim laser). Rules unchanged (RogueRigs.Shooter 10/10 incl. new EliteAimArc). Frames Saved/Captures/t566_01_preview.png, Saved/Captures/t566_03_sheet.png. Known: shots from the top of the screen foreshorten the arc toward a line (camera); far arcs leave the top of the frame at their apex.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Visée : arc en pointillés du robot vers le centre du cercle, affiché avec le cercle jusqu'à l'impact (réponse du propriétaire). Décidé.

## Subtasks
1. task-566-01-preview (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-01-preview.md) — bp: one in-game slice of the dotted arc on one elite shot, one capture, owner go
2. task-566-02-build (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-02-build.md) — cpp: dotted arc on every elite shot, straight line removed
3. task-566-03-capture (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-03-capture.md) — capture: check the aim in game
4. task-566-04-doc (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-04-doc.md) — doc: sys/bp nodes and ground-telegraph use

## Relations
- [[tasks-done-index]] — parent index.
- [[task-566-01-preview]] — step 1, bp.
- [[task-566-02-build]] — step 2, cpp.
- [[task-566-03-capture]] — step 3, capture.
- [[task-566-04-doc]] — step 4, doc.
