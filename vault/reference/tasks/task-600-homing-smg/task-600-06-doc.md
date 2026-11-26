---
id: task-600-06-doc
description: "Doc: Gdd node of the homing SMG under weapons-index with the decided values, and the sys/bp nodes changed."
parent: task-600-homing-smg
kind: task
status: done
---
# Homing SMG: locks the 5 nearest robots, empties 15 rounds in one salvo: doc

- goal: Gdd node of the homing SMG under weapons-index with the decided values, and the sys/bp nodes changed.
- agent: doc
- depends_on: task-600-05-capture
- inputs: weapons-index (vault/reference/gdd/weapons/weapons-index.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), wbp-weapons (vault/reference/tech/blueprints/ui/wbp-weapons.md), agent-doc (vault/reference/agents/agent-doc.md)
- expected_output: see done_when
- done_when: New gdd weapon node linked from weapons-index Children with every decided value (provisional, owner 2026-11-26, this task); sys-* and bp-* nodes touched by the task created or updated; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-600
- usage: included in the executor run of task-600
- runs: 1
- milestone: M2
- started: 2026-11-26T12:43:01Z
- waiting_for: none
- result: Created homing-smg (gdd, provisional, owner 2026-11-26, under weapons-index Children; values cited by CSV row HomingSmg, non-CSV values 5 targets, 540 deg/s, lifetime x1.5 listed) and bp-homing-smg (under blueprints-player-index). Updated sys-weapons (ARRHomingSmg, virtual Acquire, row HomingSmg, loadout), sys-projectiles (ARRHomingBullet, URRHomingMovementComponent), sys-auto-fire (RestartReload), sys-upgrades (icon mapping), bp-miner, bp-projectile, wbp-weapons (Homing SMG branch), text-content-events (wpn_homing_smg). Lint clean (one pre-existing weapons-index prose warning). ALERT cause: see 03.

## Relations
- [[task-600-homing-smg]] — parent global task.
