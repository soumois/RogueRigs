---
id: task-556-01-ground-shot
description: "Cpp: Elite shooter ground shot: target zone, delay, straight or lobbed shell, impact damage"
parent: task-556-elite-shooter
kind: task
status: done
---
# Elite shooter: ground shots with a zone to leave, lobbed without line of sight: cpp

- goal: Elite shooter ground shot: target zone, delay, straight or lobbed shell, impact damage
- agent: cpp
- depends_on: none
- inputs: enemy-shooter (vault/reference/gdd/enemies/enemy-shooter.md), objective-variants (vault/reference/gdd/run/objective-variants.md), ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), sys-enemy-ai (vault/reference/tech/systems/enemies/sys-enemy-ai.md)
- expected_output: see done_when
- done_when: A1 to A6 hold.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-556
- usage: included in the executor run of task-556
- runs: 1
- milestone: M2
- started: 2026-11-14T15:43:03Z
- waiting_for: none
- result: Commit bc1c2b30. New ARREliteShell (Projectiles/RREliteShell.*): orange danger zone 250 uu at the miner's position at the shot, progress circle to the edge in 1.5 s, shell straight at 2400 uu/s launched late so it lands at 1.5 s with sight, lobbed (apex 600 uu over the higher end) for the whole 1.5 s without; impact via ARRShooter::ResolveGroundShotImpact hurts only the miner if his centre is within the radius, no terrain, no robots; zone and shell vanish with a dead or destroyed shooter. ARRShooter elite branch (UpdateEliteBehavior, FireGroundShot): ground shot every 2.5 s within AttackRange and on screen, no line of sight needed, laser shots off; straight shot holds Aim (no laser) until launch. FRRRunFlowConfig EliteKinds = heavy + shooter (ELITE SHOOTER, 6000, scale 1.5, AttackRangeScale 1, knockback 1); cheat rr.Elite.Kind (-1 random, 0 heavy, 1 shooter). Build 0, no warning in touched files. Tests RogueRigs.Shooter (8, new EliteGroundShot) and RogueRigs.RunFlow (EliteObjective set to kind 0 and 2 kinds; new EliteShooterKind) pass.

## Relations
- [[task-556-elite-shooter]] — parent global task.
