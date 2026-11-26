---
id: task-602-06-doc
description: "Doc: Gdd node of the flame turret under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-602-flame-turret
kind: task
status: done
---
# Flame turret: placed turret with a flamethrower: doc

- goal: Gdd node of the flame turret under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-602-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-602
- usage: included in the executor run of task-602
- runs: 1
- milestone: M2
- started: 2026-11-26T13:27:06Z
- waiting_for: none
- result: Created flame-turret (gdd, provisional owner 2026-11-26, linked from weapons-index Children) and bp-flame-turret (blueprints-player-index). Updated sys-turret (flame turret classes, FlameTurret row, tests), sys-weapons, sys-upgrades (icon mapping), bp-miner (catalogue), wbp-weapons (GetWeaponIcon branch), text-content-events (wpn_flame_turret). Lint clean (warnings pre-existing). Sound left open in the gdd.

## Relations
- [[task-602-flame-turret]] — parent global task.
