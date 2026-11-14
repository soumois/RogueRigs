---
id: task-554-01-weights
description: "Cpp: Draw each card source from its own rarity weights, values in the rarity table"
parent: task-554-rarity-by-source
kind: task
status: in-progress
---
# Card rarity weights by source: level-up low, chest and shop high: cpp

- goal: Draw each card source from its own rarity weights, values in the rarity table
- agent: cpp
- depends_on: none
- inputs: rarities (vault/reference/gdd/weapons/rarities.md), run-shop (vault/reference/gdd/run/run-shop.md), objective-bonus-chest (vault/reference/gdd/run/objective-bonus-chest.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), Content/RogueRigs/Data/Tables/UpgradeRarities.csv
- expected_output: see done_when
- done_when: A1 to A6 hold, the A2 and A3 shares reported per source.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-14T14:52:37Z
- waiting_for: none
- result: open

## Relations
- [[task-554-rarity-by-source]] — parent global task.
