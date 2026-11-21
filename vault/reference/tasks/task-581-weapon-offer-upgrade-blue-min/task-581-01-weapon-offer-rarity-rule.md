---
id: task-581-01-weapon-offer-rarity-rule
description: "Cpp: Upgrade cards in an offer holding a new-weapon card draw blue or higher with miner luck +7 for that draw; tests prove it."
parent: task-581-weapon-offer-upgrade-blue-min
kind: task
status: done
---
# Upgrades offered beside a new weapon are blue or higher, drawn with +7 luck: cpp

- goal: Upgrade cards in an offer holding a new-weapon card draw blue or higher with miner luck +7 for that draw; tests prove it.
- agent: cpp
- depends_on: none
- inputs: upgrades (vault/reference/gdd/weapons/upgrades.md), rarities (vault/reference/gdd/weapons/rarities.md), xp-level-up (vault/reference/gdd/run/xp-level-up.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: Acceptance A1 to A7 hold: an automation test over many offers shows no grey or green upgrade card beside a weapon card, a higher purple and yellow share than at the miner luck alone, unchanged draws without a weapon card and for chest and shop, the miner luck stat unchanged, and the reroll case of A4; build and existing upgrade tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-581
- usage: included in the executor run of task-581
- runs: 1
- milestone: M2
- started: 2026-11-21T01:48:31Z
- waiting_for: none
- result: Commit 2a013585. URRUpgradeComponent::DrawOffer: when the drawn offer (or reroll) holds a new-weapon card, its stat cards draw their tier with WeaponOfferMinTier (Blue) and luck + WeaponOfferLuckBonus (7), both EditDefaultsOnly; GetTierWeights/DrawTier/DrawCards take a MinTier (default Grey). New test RogueRigs.Upgrades.WeaponOfferRarity: 1000 offers beside a weapon 0/0/798/941/261 (purple+yellow 0.601 vs 0.592 expected at luck+7, 0.437 at luck alone), rerolls still holding a weapon 0/0/815/915/270, normal and weapon-less reroll offers keep grey/green, shop keeps green, miner luck unchanged. Build OK; RogueRigs.Upgrades 16/16, RogueRigs.LevelUp 9/9.

## Relations
- [[task-581-weapon-offer-upgrade-blue-min]] — parent global task.
