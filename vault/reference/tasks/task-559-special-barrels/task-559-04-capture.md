---
id: task-559-04-capture
description: "Capture: Special barrel objective -game capture"
parent: task-559-special-barrels
kind: task
status: in-progress
---
# Secondary objective type: special barrels to find and destroy: capture

- goal: Special barrel objective -game capture
- agent: capture
- depends_on: task-559-03-barrels-core
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 a special barrel with band and beacon is told apart from a normal barrel; C2 destroying one raises the SPECIAL BARRELS counter; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-14T21:14:50Z
- waiting_for: none
- result: open

## Relations
- [[task-559-special-barrels]] — parent global task.
