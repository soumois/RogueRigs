---
id: task-601-06-doc
description: "Doc: Gdd node of the flamethrower under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-601-flamethrower
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim: doc

- goal: Gdd node of the flamethrower under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-601-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-601
- usage: included in the executor run of task-601
- runs: 1
- milestone: M2
- started: 2026-11-26T13:07:27Z
- waiting_for: none
- result: Gdd node flamethrower (provisional, owner 2026-11-26, values cited from WeaponStats.csv row Flamethrower; shot sound left open) linked from weapons-index; bp-flamethrower created (blueprints-player-index); sys-weapons (ARRFlamethrower, RRFlameCone, URRFlameLookComponent, CSV row, loadout), sys-upgrades (icon map), bp-miner (catalogue), wbp-weapons (GetWeaponIcon branch), text-content-events (wpn_flamethrower) updated; lint clean. ALERT cause (run over budget): see 03.

## Relations
- [[task-601-flamethrower]] — parent global task.
