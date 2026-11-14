---
id: task-555-01-elite-core
description: "Cpp: Elite as mandatory objective of levels 2 and 4: trigger, alert pause, locator and letter, stats multipliers, health target, open-chest reward"
parent: task-555-elite-heavy
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4: cpp

- goal: Elite as mandatory objective of levels 2 and 4: trigger, alert pause, locator and letter, stats multipliers, health target, open-chest reward
- agent: cpp
- depends_on: none
- inputs: level-flow (vault/reference/gdd/run/level-flow.md), objective-console (vault/reference/gdd/run/objective-console.md), objective-variants (vault/reference/gdd/run/objective-variants.md), objective-bonus-chest (vault/reference/gdd/run/objective-bonus-chest.md), enemy-heavy (vault/reference/gdd/enemies/enemy-heavy.md), rarities (vault/reference/gdd/weapons/rarities.md), Saved/RunLogs/20261113-112823.json
- expected_output: see done_when
- done_when: A1 to A4, A6 and A7 hold; the health figure and its computation are in the result.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-555
- usage: included in the executor run of task-555
- runs: 1
- milestone: M2
- started: 2026-11-14T15:00:45Z
- waiting_for: none
- result: Done (146af1ff). Elite system in URRRunFlowSubsystem: levels in EliteLevels {2,4} (rr.Elite.Force cheat overrides) have no console; at EliteAlertThreshold 0.8 the alert clamps and pauses, one of EliteKinds (heavy only) spawns off screen on a spawner candidate cell, outside the spawner (no pool, not counted in the 3-heavy cap, not recycled); ARREnemy::MakeElite: health 6000, slam radius x1.5 (542 uu), damage unchanged, knockback resistance 1, root capsule 24 uu unchanged, hit capsule and blob shadow x1.5, OnBecameElite(1.5) for the BP look. Alert bar event Elite (letter E) at 0.8, locator target Elite, OnEliteChanged / OnEliteHealthChanged + C++ panel URREliteHealthBarWidget for subtask 02. Death: bonus chest dropped on the nearest free 2x2 floor spot and opened at once (OpenAsReward), 5 Duskite, 3 big XP chips, 3 cards from new source Elite (UpgradeRarities.csv EliteWeight purple 75 yellow 25, luck applies). Run log event elite killed/not_killed. Health A4: Saved/RunLogs/20261113-112823.json level 2 damage_dealt_by_weapon 19245.3 + 11008.9 + 5025.58 = 35279.8 in time_per_level 234.563 s = 150.4 DPS; x 40 s = 6016, rounded to 6000. Checks: build OK; RogueRigs.RunFlow (new EliteObjective test), Upgrades, LevelUp, Heavy, Console, Extraction, HUD, Cheats pass except RogueRigs.Cheats.LightHalo, which fails the same way alone (miner already holds a point light; not touched by this change). Letter E drawing and locator arrow for target Elite are WBP work, done in subtask 02.

## Relations
- [[task-555-elite-heavy]] — parent global task.
