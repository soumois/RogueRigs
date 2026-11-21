---
id: task-581-01-weapon-offer-rarity-rule
description: "Cpp: Upgrade cards in an offer holding a new-weapon card draw blue or higher with miner luck +7 for that draw; tests prove it."
parent: task-581-weapon-offer-upgrade-blue-min
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T01:48:31Z
- waiting_for: none
- result: open

## Relations
- [[task-581-weapon-offer-upgrade-blue-min]] — parent global task.
