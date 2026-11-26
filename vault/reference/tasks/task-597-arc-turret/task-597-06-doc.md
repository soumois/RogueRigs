---
id: task-597-06-doc
description: "Doc: Gdd node of the arc turret under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-597-arc-turret
kind: task
status: done
---
# Arc turret: placed turret dealing area damage, electric look: doc

- goal: Gdd node of the arc turret under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-597-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-597
- usage: included in the executor run of task-597
- runs: 1
- milestone: M2
- started: 2026-11-26T08:25:03Z
- waiting_for: none
- result: e60b5491: new gdd node arc-turret (spec, provisional owner 2026-11-26, values cited from WeaponStats.csv row ArcTurret) in weapons-index Children; new bp-arc-turret in blueprints-player-index; updated sys-turret (arc classes, pulse, look, row values, tests), sys-weapons, sys-upgrades (icon map), bp-miner (catalogue), wbp-weapons (GetWeaponIcon branch), text-content-events (wpn_arc_turret), placeholder-weapon-icons, bp-level-up-burst relations. Lint OK (warnings only). Budget ALERT carried (causes in 02 and 04).

## Relations
- [[task-597-arc-turret]] — parent global task.
