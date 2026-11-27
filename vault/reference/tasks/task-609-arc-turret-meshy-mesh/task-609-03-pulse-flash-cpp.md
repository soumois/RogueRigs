---
id: task-609-03-pulse-flash-cpp
description: "Agent-cpp: orb flash on each damage pulse and arc and ring origin at the orb, C++ on the arc turret, values exposed to the Blueprint"
parent: task-609-arc-turret-meshy-mesh
kind: task
status: done
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material: agent-cpp

- goal: orb flash on each damage pulse and arc and ring origin at the orb, C++ on the arc turret, values exposed to the Blueprint
- agent: agent-cpp
- depends_on: task-609-02-orb-material
- inputs: arc-turret (vault/reference/gdd/weapons/arc-turret.md), sys-turret (vault/reference/tech/systems/combat/sys-turret.md), bp-arc-turret (vault/reference/tech/blueprints/player/bp-arc-turret.md)
- expected_output: see done_when
- done_when: on each damage pulse the arc turret drives the orb material flash parameter up then back down over about 0.15 s (Q3), with the duration and peak editable in the Blueprint; the arcs and the ring origin is set from the Blueprint (offset or socket) so it can sit at the orb centre (Q4); damage, radius, fire rate, line of sight, charges and lifetime unchanged; the project builds and existing tests pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-609
- usage: included in the executor run of task-609
- runs: 1
- milestone: M2
- started: 2026-11-27T16:52:13Z
- waiting_for: none
- result: ARRArcTurret (commit in task-609-03): BeginPlay makes a dynamic material instance on the first mesh slot named OrbMaterialSlot (default M_ArcTurretOrb); after each pulse (FireOnce, after SpawnPulseLook) StartOrbFlash, and Tick (UpdateOrbFlash) writes OrbFlashParameter (Flash) = OrbFlashPeak (1) x OrbFlashAlpha: linear rise over the first 20 % of OrbFlashDuration (0.15 s), linear fall to 0 at its end. OrbMaterialSlot, OrbFlashParameter, OrbFlashPeak and OrbFlashDuration are EditDefaultsOnly (Blueprint). Arc origin stays the Muzzle (BP-set relative location, so it can sit at the orb centre, Q4); the ring stays at the actor location (the pivot, under the orb). Damage, radius, fire rate, line of sight, charges and lifetime untouched. verify: build + RogueRigs.Turret.Arc: 3 passed 0 failed (new RogueRigs.Turret.Arc.OrbFlash for the curve).

## Relations
- [[task-609-arc-turret-meshy-mesh]] — parent global task.
