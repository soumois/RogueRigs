---
id: task-593-02-meta-upgrades-core
description: "Cpp: The 12 meta upgrades: data table of steps, max levels and costs, buy and refund against the slot balance, bonuses applied at run start."
parent: task-593-meta-progression-save
kind: task
status: in-progress
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: cpp

- goal: The 12 meta upgrades: data table of steps, max levels and costs, buy and refund against the slot balance, bonuses applied at run start.
- agent: cpp
- depends_on: task-593-01-save-slots-core
- inputs: ore-economy (vault/reference/gdd/run/ore-economy.md), player-stats (vault/reference/gdd/player/player-stats.md), upgrades (vault/reference/gdd/weapons/upgrades.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), sys-gas-core (vault/reference/tech/systems/core/sys-gas-core.md)
- expected_output: see done_when
- done_when: Buy raises a level and takes its cost (2, 5, 10 ... 70), refused when short or at max; Refund All returns every Riftstone spent; max levels and costs are read from the data table; at run start each level gives its step as in A9, stacking with level-up cards, Starting Duskite sets the run Duskite; the pause menu stats include the bonuses.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-24T15:23:51Z
- waiting_for: none
- result: open

## Relations
- [[task-593-meta-progression-save]] — parent global task.
