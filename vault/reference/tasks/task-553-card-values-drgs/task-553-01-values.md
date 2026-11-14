---
id: task-553-01-values
description: "Cpp: Set the decided upgrade values per stat, target and tier"
parent: task-553-card-values-drgs
kind: task
status: done
---
# Upgrade card values based on DRGS at luck 0: cpp

- goal: Set the decided upgrade values per stat, target and tier
- agent: cpp
- depends_on: none
- inputs: upgrades (vault/reference/gdd/weapons/upgrades.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), Content/RogueRigs/Data/Tables/UpgradeValues.csv
- expected_output: see done_when
- done_when: A1 to A4 hold; the sheet of a level-up screen with the new values is attached.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-553
- usage: included in the executor run of task-553
- runs: 1
- milestone: M2
- started: 2026-11-14T14:46:29Z
- waiting_for: none
- result: UpgradeValues.csv holds the Q1 values per stat and tier (A1), luck 1-5 and pierce 1/2/3 unchanged; FRRUpgradeValueRow TargetedMultiplier replaced by a per-row TargetedValue (exact targeted values, player stats write GlobalValue). A2 checked in RogueRigs.Upgrades.ValueLookup (targeted > global for damage, fire rate, reload, crit chance, crit damage). A4 build ok; RogueRigs.Upgrades, Weapons.Pierce, Shotgun, Text pass, only the multiplier formula in tests updated. A3 one launch: level-up cards +3% Crit chance, +2% Move speed, +5% Damage all weapons, earlier +10% fire rate / +15% reload targeted, pause stats whole numbers (Saved/Captures/task553-values2/contact_sheet.png). Commit 96db1db3.

## Relations
- [[task-553-card-values-drgs]] — parent global task.
