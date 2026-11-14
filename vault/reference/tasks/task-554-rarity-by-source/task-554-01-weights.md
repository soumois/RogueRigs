---
id: task-554-01-weights
description: "Cpp: Draw each card source from its own rarity weights, values in the rarity table"
parent: task-554-rarity-by-source
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-554
- usage: included in the executor run of task-554
- runs: 1
- milestone: M2
- started: 2026-11-14T14:52:37Z
- waiting_for: none
- result: Commit 3141a705. UpgradeRarities.csv columns LevelUpWeight/ShopWeight/ChestWeight/LuckFactor (46/42/6/4/2, 0/10/65/15/10, 0/0/20/60/20, k 0.1); ERRUpgradeSource on BuildOffer, BuildOfferWithOwnerLuck, DrawStatCardsWithOwnerLuck (shop passes Shop), GetTierWeights, DrawTier; reroll keeps OfferSource; level-up queue PendingSources, QueueBonusChoice() queues Chest; ARRBonusChest BonusLuck (+3) removed. Measured, 10 000 DrawTier per source (test RogueRigs.Upgrades.RaritySources): luck 0 level-up grey+green 87.78 %; shop grey 0, blue+ 90.10 %; chest blue+ 100 %, purple+ 79.93 %. Luck 5 blue+: level-up 12.22 to 25.35 %, shop 90.10 to 94.60 %, chest stays 100 % (saturated, A3 impossible as written for the chest) so its luck gain is checked on purple+ 79.93 to 87.26 %. Chest offer + 50 rerolls no card below blue; 50 shop draws no grey. Build ok; 33 tests of Upgrades, LevelUp, Console, Weapons.PierceUpgrade, Shotgun.CardsOnlyWhenEquipped pass; only RarityDistribution changed (BaseWeight to LevelUpWeight).

## Relations
- [[task-554-rarity-by-source]] — parent global task.
