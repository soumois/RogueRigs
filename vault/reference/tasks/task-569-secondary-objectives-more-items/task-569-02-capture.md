---
id: task-569-02-capture
description: "Capture: check the counter and items in game"
parent: task-569-secondary-objectives-more-items
kind: task
status: in-progress
---
# Secondary objectives: fix missing items and double their count: capture

- goal: check the counter and items in game
- agent: capture
- depends_on: task-569-01-cpp-check-fix
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 the HUD counter of the drawn objective shows the needed count; C2 at least one item with its blinking beacon on screen during a normal level.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-20T15:00:47Z
- waiting_for: none
- result: open

## Relations
- [[task-569-secondary-objectives-more-items]] — parent global task.
