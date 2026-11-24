---
id: task-593-10-meta-progression-doc
description: "Doc: Document the save system, meta upgrades, Riftstone rules and the new widgets."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: doc

- goal: Document the save system, meta upgrades, Riftstone rules and the new widgets.
- agent: doc
- depends_on: task-593-09-meta-progression-capture
- inputs: ore-economy (vault/reference/gdd/run/ore-economy.md), main-menu (vault/reference/gdd/run/main-menu.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), sys-gas-core (vault/reference/tech/systems/core/sys-gas-core.md), tech-index (vault/reference/tech/tech-index.md)
- expected_output: see done_when
- done_when: sys nodes for the save system, the meta upgrades and Riftstone created or updated, the bp nodes of the new widgets linked from their index, the gdd nodes ore-economy and main-menu match what was built, lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T16:30:51Z
- waiting_for: none
- result: New sys-save, sys-meta-upgrades, sys-riftstone (systems-core-index); sys-main-menu (start-up screens, flow, menu settings, rr.Menu.* and rr.Debug.SlateKey), sys-upgrades (meta cards), sys-automation-tests (Save, MetaUpgrades, Riftstone families), build-toolchain (Save/ folder) updated; bp nodes wbp-title, wbp-saves, wbp-save-card, wbp-delete-save, wbp-ui-trash-icon, wbp-upgrades, wbp-upgrade-tile linked from blueprints-ui-index (written at subtasks 04-08). gdd ore-economy and main-menu already match what was built (no edit). Lint clean. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
