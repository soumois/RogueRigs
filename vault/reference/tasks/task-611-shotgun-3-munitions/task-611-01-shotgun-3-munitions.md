---
id: task-611-01-shotgun-3-munitions
description: "Executor: Apply the setting change of the request and check it at light size."
parent: task-611-shotgun-3-munitions
kind: task
status: done
---
# Réglage: Shotgun 3 munitions: executor

- goal: Apply the setting change of the request and check it at light size.
- agent: executor
- depends_on: none
- inputs: request-families (vault/reference/agents/request-families.md), verification-levels (vault/reference/agents/verification-levels.md)
- expected_output: see done_when
- done_when: A1 to A3 of the global pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-611
- usage: included in the executor run of task-611
- runs: 1
- milestone: M2
- started: 2026-11-27T17:33:25Z
- waiting_for: none
- result: WeaponStats.csv row Shotgun MagazineSize 2 -> 3 (commit 477d9281), sys-weapons data line updated. Checks: RogueRigs.Shotgun 7/7 and RogueRigs.Weapons.ClickWeapons 5/5 pass with the existing build (MagazineSize = CSV 3, reload after 3 shots); one -game launch with the shotgun added shows it in slot 2 firing (HUD ammo is a bar, count not readable on the frame): Saved/Captures/task611-shotgun-mag/task611_00.png. No new asset or system, no C++ change.

## Relations
- [[task-611-shotgun-3-munitions]] — parent global task.
