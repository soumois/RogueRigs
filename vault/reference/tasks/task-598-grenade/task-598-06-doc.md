---
id: task-598-06-doc
description: "Doc: Gdd node of the grenade under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-598-grenade
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius: doc

- goal: Gdd node of the grenade under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-598-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-598
- usage: included in the executor run of task-598
- runs: 1
- milestone: M2
- started: 2026-11-27T13:59:59Z
- waiting_for: none
- result: Docs: new gdd node grenade (weapons-index Children, values cited from WeaponStats.csv row Grenade, provisional owner 2026-11-26) and bp-grenade (blueprints-player-index); updated sys-weapons (ARRGrenadeWeapon, ARRGrenadeShell, rr.Debug.UseClick, HUD charges for every click weapon), sys-hud (click-weapon charges), bp-miner (catalogue entry), wbp-weapons (Grenade branch), text-content-events (wpn_grenade). Lint clean (one pre-existing weapons-index prose warning). Budget ALERT: run over standard (two classes with tests at 01, provider refusal and owner icon round trip at 03).

## Relations
- [[task-598-grenade]] — parent global task.
