---
id: task-566-elite-shooter-lob-aim
description: "Global task: Replace the straight-line aim of the elite shooter lob by a look the owner picks among three proposals; runs after the lob shot task."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Elite shooter: lob aim that is not a straight line

- request: Owner 2026-11-20, verbatim: "AIM du boss tireur en cloche : ce ne doit pas être une ligne droite. Fais-moi des propositions."
- goal: The elite shooter aim shows a lob, not a straight line. Runs after the global elite-shooter-lob-shot (it uses its timing).
- acceptance: A1 no straight aim line from the elite shooter to the target remains; A2 the chosen aim look (owner answer to Q1) shows on every elite shot, near and far; A3 it uses enemy colours (red lines from a robot, orange danger circle) and disappears at the impact or at the robot death; A4 rules unchanged (target, circle, damage, timing of the lob task).
- gdd_check: Read objective-variants (elite shooter attack), ground-telegraph (danger circle, fill, visibility rule), color-code (enemy shots and targeting laser red). Aim look open: three proposals asked. Default edit writes option 3. Preview gate: look not decided.
- verification_level: standard
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-566-01-preview
- started: open
- waiting_for: owner choice on Q1
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Visée de l'élite tireur, au choix : (1) arc en pointillés projeté au sol du robot à la cible, sa hauteur suit la distance, visible pendant la visée ; (2) pas de ligne : seul le cercle qui se remplit, avec une ombre du projectile qui descend vers le centre jusqu'à l'impact ; (3) l'arc en pointillés apparaît au tir avec le cercle qui se remplit, et reste jusqu'à l'impact. Défaut : (3).

## Subtasks
1. task-566-01-preview (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-01-preview.md) — bp: one in-game slice of the chosen aim on one elite shot, one capture, owner go
2. task-566-02-build (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-02-build.md) — cpp: chosen aim on every elite shot, straight line removed
3. task-566-03-capture (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-03-capture.md) — capture: check the aim in game
4. task-566-04-doc (vault/reference/tasks/task-566-elite-shooter-lob-aim/task-566-04-doc.md) — doc: sys/bp nodes and ground-telegraph use

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-566-01-preview]] — step 1, bp.
- [[task-566-02-build]] — step 2, cpp.
- [[task-566-03-capture]] — step 3, capture.
- [[task-566-04-doc]] — step 4, doc.
