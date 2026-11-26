---
id: task-604-06-doc
description: "Doc: Gdd node of the orbit drones under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-604-orbit-drones
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots: doc

- goal: Gdd node of the orbit drones under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-604-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-604
- usage: included in the executor run of task-604
- runs: 1
- milestone: M2
- started: 2026-11-26T14:11:22Z
- waiting_for: none
- result: Created orbit-drones (gdd, under weapons-index Children, every decided value provisional owner 2026-11-26, CSV row OrbitDrones cited) and bp-orbit-drones (under blueprints-player-index). Updated sys-weapons (ARROrbitDrones, ARRWeapon::UsesUpgradeStat, OrbitDrones row), sys-upgrades (targeted card filter, Escort drones icon), bp-miner (catalogue), wbp-weapons (Escort drones branch), text-content-events (wpn_orbit_drones), weapons-index description shortened to 25 words. Lint OK (weapons-index prose 121 words warning pre-existing). Budget: ALERT at closing of 04/05, executor run over the standard budget (84 turns, 1.93 M units at that point): cause = six subtasks in one run including a C++ weapon with a new upgrade filter, a Blueprint built headless, an image generation with critic review, a widget edit through MCP, two -game captures and the doc set.

## Relations
- [[task-604-orbit-drones]] — parent global task.
