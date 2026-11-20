---
id: task-569-secondary-objectives-rarely-met
description: "Global task: The owner met few secondary-objective items in his run; make sure each level shows its drawn objective with the full count, within reach."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Secondary objectives: owner met few in a run

- request: Owner 2026-11-20, verbatim: "Je n'ai pas croisé beaucoup d'objectifs secondaires durant ma game."
- goal: In a normal run the player meets the secondary objective of every level.
- acceptance: A1 every level draws one secondary objective and its HUD counter shows (for example ARMORED CRATES 0/3); A2 the level holds the full count of items (4 crates, 4 black boxes or 8 special barrels), each with the blinking white beacon; A3 the symptom is gone: on a sample of generated levels the items stand where the miner goes in a normal level, not all out of reach; A4 rules and counts unchanged unless the owner answer to Q1 says otherwise.
- gdd_check: Read objective-variants (secondary objective, tasks 557 to 559). Reading of the sentence double: a defect (items missing or out of reach) or a wish for more items. Asked in Q1. Not diagnosed at planning.
- verification_level: standard
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-569-01-cpp-check-fix
- started: open
- waiting_for: owner answer on Q1
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 « Pas croisé beaucoup d'objectifs secondaires » : (a) défaut à corriger : vérifier que chaque niveau a bien son objectif avec le nombre complet d'éléments, visibles et atteignables, et corriger ce qui manque, nombres inchangés ; (b) tu en veux plus : doubler le nombre d'éléments (8 caisses, 8 boîtes noires, 16 barils) ; (c) les deux. Défaut : (a).

## Subtasks
1. task-569-01-cpp-check-fix (vault/reference/tasks/task-569-secondary-objectives-rarely-met/task-569-01-cpp-check-fix.md) — cpp: measure the secondary items per level against the spec and fix what is missing or out of reach
2. task-569-02-capture (vault/reference/tasks/task-569-secondary-objectives-rarely-met/task-569-02-capture.md) — capture: check the counter and items in game
3. task-569-03-doc (vault/reference/tasks/task-569-secondary-objectives-rarely-met/task-569-03-doc.md) — doc: sys nodes of the secondary objective placement

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-569-01-cpp-check-fix]] — step 1, cpp.
- [[task-569-02-capture]] — step 2, capture.
- [[task-569-03-doc]] — step 3, doc.
