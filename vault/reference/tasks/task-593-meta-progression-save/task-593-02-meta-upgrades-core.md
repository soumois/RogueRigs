---
id: task-593-02-meta-upgrades-core
description: "Cpp: The 12 meta upgrades: data table of steps, max levels and costs, buy and refund against the slot balance, bonuses applied at run start."
parent: task-593-meta-progression-save
kind: task
status: done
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
- model: opus
- tokens: input 10, cache write 24315, cache read 67182, output 4424
- usage: turns 5, context start 8k peak 24k, resumes 0, 1 min, units 0.06 M, USD 0.22
- runs: 1
- milestone: M2
- started: 2026-11-24T15:23:51Z
- waiting_for: none
- result: URRMetaUpgradeSubsystem + MetaUpgrades.csv (12 rows: stat, target, operation, step, MaxLevel 15, FirstLevelCost 2, CostStep 5, display texts, icon; commit 2c6e8184). Buy takes cost 2,5,10..70 from the slot balance, refused short or at max; Refund All returns RiftstoneSpent; levels and balance saved. Every new miner of a run gets the levels as stat cards (URRUpgradeComponent::ApplyMetaCards, replayed on weapons acquired later, kept out of the picked list), run start adds Starting Duskite to the secured ore (URRRunFlowSubsystem::GrantStartingOre); pause stats sum meta cards with all-weapons picks. rr.Meta.List/Buy/Refund/Grant. Texts passed style-guide (29/29). Build OK; RogueRigs.MetaUpgrades 2/2, Upgrades 16/16.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
