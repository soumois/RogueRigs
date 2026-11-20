---
id: task-569-03-doc
description: "Doc: sys nodes of the secondary objective placement and counts"
parent: task-569-secondary-objectives-more-items
kind: task
status: done
---
# Secondary objectives: fix missing items and double their count: doc

- goal: sys nodes of the secondary objective placement and counts
- agent: doc
- depends_on: task-569-02-capture
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: sys-* nodes give the new counts and the placement fix; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-569
- usage: included in the executor run of task-569
- runs: 1
- milestone: M2
- started: 2026-11-20T15:03:07Z
- waiting_for: none
- result: 8eeb6733: sys-objectives-secondary (counts doubled in the CSV with targets and reward unchanged, path rule ComputePathDistances / SquarePathDistance, before/after sample, fixed draw per level noted), sys-objectives-black-boxes and sys-objectives-special-barrels (ItemCount from the CSV, path placement, measured after), sys-automation-tests (SecondaryObjective.Sample, updated SpecialBarrel and Ore tests, two unrelated failures). Lint clean (0 errors).

## Relations
- [[task-569-secondary-objectives-more-items]] — parent global task.
