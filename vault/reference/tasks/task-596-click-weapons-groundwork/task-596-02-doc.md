---
id: task-596-02-doc
description: "Doc: Update sys nodes for click weapons, binding, card filter and Radius."
parent: task-596-click-weapons-groundwork
kind: task
status: done
---
# Click weapons: two mouse-click slots, card filter, Radius stat: doc

- goal: Update sys nodes for click weapons, binding, card filter and Radius.
- agent: doc
- depends_on: task-596-01-click-slots
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), sys-upgrades (vault/reference/tech/systems/core/sys-upgrades.md), sys-player (vault/reference/tech/systems/core/sys-player.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: sys-* nodes touched describe the click-weapon kind, binding, card filter and Radius column; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-596
- usage: included in the executor run of task-596
- runs: 1
- milestone: M2
- started: 2026-11-26T07:53:28Z
- waiting_for: none
- result: Done (commit after 47ee375e): sys-weapons (ARRClickWeapon, Radius column), sys-turret (launcher as click weapon, OnClickChargesChanged), sys-player and sys-player-classes (click slots, MaxClickWeapons, left/right click and trigger keys, place-turret action removed), sys-upgrades (card filter at two click weapons); lint clean. Budget ALERT at the previous closing: standard level exceeded (1.66 M units at 70 turns) by the refactor of the launcher charges into a shared base plus a game capture run.

## Relations
- [[task-596-click-weapons-groundwork]] — parent global task.
