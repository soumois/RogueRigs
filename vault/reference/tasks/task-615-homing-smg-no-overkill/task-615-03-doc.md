---
id: task-615-03-doc
description: "Doc: Doc of the no-overkill rule"
parent: task-615-homing-smg-no-overkill
kind: task
status: done
---
# Homing SMG: no overkill, no bullet on a robot its bullets already kill: doc

- goal: Doc of the no-overkill rule
- agent: doc
- depends_on: task-615-02-capture
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-homing-smg (vault/reference/tech/blueprints/player/bp-homing-smg.md), homing-smg (vault/reference/gdd/weapons/homing-smg.md)
- expected_output: see done_when
- done_when: sys-weapons describes the committed-damage check; the homing-smg gdd node matches what shipped; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-615
- usage: included in the executor run of task-615
- runs: 1
- milestone: M2
- started: 2026-11-27T18:06:35Z
- waiting_for: none
- result: sys-weapons ARRHomingSmg entry: NextSlot round-robin, IsDoomed / GetCommittedDamage / GetRemainingHealth, InFlightBullets, ARRHomingBullet::GetCommittedTarget, early end (Ammo 0, reload = next lock), FindReplacement(bSkipDoomed), LogRRHomingSmg (commit a1a17169c). homing-smg gdd no_overkill line (applied at confirmation) matches what shipped; bp-homing-smg unchanged (no Blueprint touched). Lint clean.

## Relations
- [[task-615-homing-smg-no-overkill]] — parent global task.
