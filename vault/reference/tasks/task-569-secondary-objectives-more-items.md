---
id: task-569-secondary-objectives-more-items
description: "Global task: Owner met few secondary-objective items: fix any missing or unreachable items, and double the items per level."
parent: tasks-done-index
kind: task
status: done
---
# Secondary objectives: fix missing items and double their count

- request: Owner 2026-11-20, verbatim: "Je n'ai pas croisé beaucoup d'objectifs secondaires durant ma game." Asked: (a) fix a defect, counts unchanged; (b) double the items (8 crates, 8 black boxes, 16 barrels); (c) both. Owner answer 2026-11-20, verbatim: "569 : Les deux". Owner answer 2026-11-20 (relayed by the main session, verbatim): "3/3/6 inchangés" = the plan and the defaults of Q1 accepted.
- goal: In a normal run the player meets the secondary objective of every level, with twice as many items as before.
- acceptance: A1 every level draws one secondary objective and its HUD counter shows; A2 the level holds 8 armored crates, 8 black boxes or 16 special barrels, each with the blinking white beacon, placed by the existing rules (crate barrel within 350 uu, box 3 cells inside rock, barrels in walls along paths); A3 on a logged sample of generated levels the items stand where the miner goes in a normal level, not all out of reach, and any defect that left items missing is fixed; A4 the counts needed to finish follow the owner answer to Q1 (default 3 / 3 / 6 unchanged); reward (+3 luck) unchanged.
- gdd_check: Read objective-variants (secondary objective, tasks 557 to 559). Owner chose both: fix and double the items (edits). Count needed to finish open: asked in Q1. Not diagnosed at planning.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-20, "3/3/6 inchangés")
- milestone: M2
- next_step: none
- started: 2026-11-20T14:43:11Z
- waiting_for: none
- executor_tokens: input 158, cache write 196168, cache read 10874829, output 55585
- executor_usage: runs 1, turns 79, context start 16k peak 209k, resumes 0, 21 min, units 1.61 M, USD 4.27
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. 8eeb6733: sys-objectives-secondary (counts doubled in the CSV with targets and reward unchanged, path rule ComputePathDistances / SquarePathDistance, before/after sample, fixed draw per level noted), sys-objectives-black-boxes and sys-objectives-special-barrels (ItemCount from the CSV, path placement, measured after), sys-automation-tests (SecondaryObjective.Sample, updated SpecialBarrel and Ore tests, two unrelated failures). Lint clean (0 errors).

## Questions
Decided 2026-11-20 (owner "3/3/6 inchangés"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Le nombre d'éléments double (8 caisses, 8 boîtes noires, 16 barils). Le nombre à réussir pour valider reste-t-il 3 / 3 / 6, ce qui rend l'objectif plus facile, ou double-t-il aussi (6 / 6 / 12) ? Défaut : 3 / 3 / 6 inchangés.

## Subtasks
1. task-569-01-cpp-check-fix (vault/reference/tasks/task-569-secondary-objectives-more-items/task-569-01-cpp-check-fix.md) — cpp: measure secondary items per level, fix what is missing or out of reach, double the counts
2. task-569-02-capture (vault/reference/tasks/task-569-secondary-objectives-more-items/task-569-02-capture.md) — capture: check the counter and items in game
3. task-569-03-doc (vault/reference/tasks/task-569-secondary-objectives-more-items/task-569-03-doc.md) — doc: sys nodes of the secondary objective placement and counts

## Relations
- [[tasks-done-index]] — parent index.
- [[task-569-01-cpp-check-fix]] — step 1, cpp.
- [[task-569-02-capture]] — step 2, capture.
- [[task-569-03-doc]] — step 3, doc.
