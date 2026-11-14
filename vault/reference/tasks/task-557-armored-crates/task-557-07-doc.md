---
id: task-557-07-doc
description: "Doc: Document the secondary objective and the armored crate"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: doc

- goal: Document the secondary objective and the armored crate
- agent: doc
- depends_on: task-557-06-capture
- inputs: sys-grid-deposits (vault/reference/tech/systems/world/sys-grid/sys-grid-deposits.md), sys-objectives-console-chest (vault/reference/tech/systems/world/sys-objectives/sys-objectives-console-chest.md)
- expected_output: see done_when
- done_when: The sys and bp nodes touched describe the system as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-557
- usage: included in the executor run of task-557
- runs: 1
- milestone: M2
- started: 2026-11-14T17:53:19Z
- waiting_for: none
- result: sys-objectives-secondary (new: subsystem, CSV, luck card, grid cells, placement, opening, actor, HUD class, debug commands, measures, unverified), sys-grid, sys-grid-deposits, sys-upgrades (GrantRewardCard), sys-automation-tests (ArmoredCrate family); bp nodes written in subtasks 04-05 (wbp-secondary-objective, wbp-hud, bp-armored-crate, bp-arena-grid). Lint clean.

## Relations
- [[task-557-armored-crates]] — parent global task.
