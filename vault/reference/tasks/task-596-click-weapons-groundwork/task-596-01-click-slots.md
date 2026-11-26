---
id: task-596-01-click-slots
description: "Cpp: Click-weapon kind, left/right click and trigger binding by acquisition order, turret launcher as click weapon, card filter, Radius column; input assets included."
parent: task-596-click-weapons-groundwork
kind: task
status: in-progress
---
# Click weapons: two mouse-click slots, card filter, Radius stat: cpp

- goal: Click-weapon kind, left/right click and trigger binding by acquisition order, turret launcher as click weapon, card filter, Radius column; input assets included.
- agent: cpp
- depends_on: none
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), sys-player (vault/reference/tech/systems/core/sys-player.md), weapons-index (vault/reference/gdd/weapons/weapons-index.md), upgrades (vault/reference/gdd/weapons/upgrades.md), turret (vault/reference/gdd/weapons/turret.md)
- expected_output: see done_when
- done_when: A1 to A6 hold: build clean; existing weapon, turret and upgrade tests pass (expectations broken by the change updated only); in PIE, the turret launcher taken from a card places a turret on its mouse click, a second click weapon (a test class is enough until 598 exists) answers the other click, and no click-weapon card is drawn with two owned.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-26T07:37:55Z
- waiting_for: none
- result: open

## Relations
- [[task-596-click-weapons-groundwork]] — parent global task.
