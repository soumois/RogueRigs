---
id: task-554-02-doc
description: "Doc: Update the upgrade system doc for the per-source draw"
parent: task-554-rarity-by-source
kind: task
status: done
---
# Card rarity weights by source: level-up low, chest and shop high: doc

- goal: Update the upgrade system doc for the per-source draw
- agent: doc
- depends_on: task-554-01-weights
- inputs: sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md)
- expected_output: see done_when
- done_when: sys-upgrades describes the draw per source and its table as built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-554
- usage: included in the executor run of task-554
- runs: 1
- milestone: M2
- started: 2026-11-14T14:58:58Z
- waiting_for: none
- result: Commit 10ddfb2e. sys-upgrades: ERRUpgradeSource, tier draw per source (GetTierWeights/DrawTier Source, OfferSource kept by Reroll), measured shares, chest QueueBonusChoice() with PendingSources and +3 luck removed, DrawStatCardsWithOwnerLuck Source (shop), entry points and UpgradeRarities.csv columns. Lint clean.

## Relations
- [[task-554-rarity-by-source]] — parent global task.
