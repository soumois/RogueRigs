---
id: task-581-02-weapon-offer-rarity-doc
description: "Doc: sys-upgrades describes the weapon-offer rarity rule as built."
parent: task-581-weapon-offer-upgrade-blue-min
kind: task
status: done
---
# Upgrades offered beside a new weapon are blue or higher, drawn with +7 luck: doc

- goal: sys-upgrades describes the weapon-offer rarity rule as built.
- agent: doc
- depends_on: task-581-01-weapon-offer-rarity-rule
- inputs: sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), upgrades (vault/reference/gdd/weapons/upgrades.md), rarities (vault/reference/gdd/weapons/rarities.md)
- expected_output: see done_when
- done_when: sys-upgrades states the rule (grey and green excluded, luck +7 for that draw, reroll case) and its data or constants as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-581
- usage: included in the executor run of task-581
- runs: 1
- milestone: M2
- started: 2026-11-21T01:52:16Z
- waiting_for: none
- result: Commit bc6677a5. sys-upgrades: new 'Weapon offer rarity' rule (MinTier Blue, luck + WeaponOfferLuckBonus 7 for that draw only, reroll keeps it only when it again holds a weapon card, chest/shop/plain offers unchanged, measured shares), entry points and tunables updated. Lint clean.

## Relations
- [[task-581-weapon-offer-upgrade-blue-min]] — parent global task.
