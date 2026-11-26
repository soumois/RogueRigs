---
id: task-603-06-doc
description: "Doc: Gdd node of the grenade launcher under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-603-grenade-launcher
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade: doc

- goal: Gdd node of the grenade launcher under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-603-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-603
- usage: included in the executor run of task-603
- runs: 1
- milestone: M2
- started: 2026-11-26T13:47:28Z
- waiting_for: none
- result: commit 52d9aed2: new gdd node grenade-launcher (provisional, owner 2026-11-26, values cited from WeaponStats.csv row GrenadeLauncher; shot sound open) linked from weapons-index; new bp-grenade-launcher; sys-weapons (ARRGrenadeLauncher, shared RRGrenadeThrow, CSV row, loadout), sys-upgrades, bp-miner, wbp-weapons, text-content-events, blueprints-player-index updated; grenade nodes untouched; lint clean (the weapons-index prose warning predates this task). ALERT (budget standard 90 turns / 1.5 M units exceeded at 77 turns, 1.77 M units): cause: six subtasks in one run with 4 -game captures (one to retint the placeholder, two to catch the flight and compare both blasts), two critic runs and a C++ refactor of the grenade throw.

## Relations
- [[task-603-grenade-launcher]] — parent global task.
