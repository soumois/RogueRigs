---
id: task-577-01-black-box-shot-damage
description: "Cpp: black box has 150 health, takes shot and explosion damage, shows hit feedback, breaks apart at 0 and counts"
parent: task-577-black-box-shootable
kind: task
status: done
---
# Black box destroyed by shots, readable damage, more space, new look: cpp

- goal: black box has 150 health, takes shot and explosion damage, shows hit feedback, breaks apart at 0 and counts
- agent: cpp
- depends_on: none
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), task-558-black-boxes (vault/reference/tasks/task-558-black-boxes.md), damage-numbers (vault/reference/gdd/weapons/damage-numbers.md), enemy-death (vault/reference/gdd/enemies/enemy-death.md), explosions (vault/reference/gdd/terrain/explosions.md)
- expected_output: see done_when
- done_when: Tests or a game run show: rifle shots and explosions lower a black box's health from 150; each hit triggers the white flash, sparks and damage numbers; the health bar appears after the first hit; at 0 it breaks apart without explosion damage, BLACK BOXES rises by 1 and the magenta data chip drops; the drone no longer digs it. Existing tests broken by the rule change are updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-577
- usage: included in the executor run of task-577
- runs: 1
- milestone: M2
- started: 2026-11-21T02:03:35Z
- waiting_for: none
- result: Done (c28d81e1). Black box health 150 (SecondaryObjectives.csv new column Health); shots (ApplyShotDamage on a BlackBox cell, projectile path) and explosions (URRExplosionSubsystem::Explode -> ARRArenaGrid::DamageBlackBoxesInRadius, row Damage 40) lower it; the terrain pass leaves its cells standing; the drone no longer digs it (IsDiggableCell false, ApplyTerrainDamage refused). Each hit: damage number above it (URRDamageNumberSubsystem::AddHit), white emissive flash 0.08 s on every slot (ARRBlackBox::NotifyDamaged), small red health bar (screen-space UWidgetComponent, new C++ URRWorldHealthBarWidget) from the first hit; impact sparks come from the existing projectile block path. At 0: DestroyBlackBox, cells to floor, Rig teal debris through new URRExplosionSubsystem::PlayBlockDebris (32 particles), actor Break hides it, BLACK BOXES counts at once (extractor removal not counted), magenta data chip pops as an uncounted reward. rr.BlackBox.Reach replaced by rr.BlackBox.Damage <id> [amount]. Tests: BlackBox 3/3 (Shots and Explosion rewritten), Explosions 10/10, Dig 19/19 (FineGridDefaults excludes black box cells), ArmoredCrate 3/3, SpecialBarrel 2/2, SecondaryObjective 1/1. Sparks, flash and bar not yet seen in a frame: checked in game after task-577-02 (box reachable).

## Relations
- [[task-577-black-box-shootable]] — parent global task.
