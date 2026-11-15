---
id: task-560-03-cpp-dedup-gameplay
description: "Cpp: replace duplicated C++ in player, weapons, projectiles, combat and enemies with shared code"
parent: task-560-project-cleanup
kind: task
status: done
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: replace duplicated C++ in player, weapons, projectiles, combat and enemies with shared code
- agent: cpp
- depends_on: task-560-02-cpp-dead-code
- inputs: code-review-m1-gameplay (vault/reference/tech/conventions/code-review-m1/code-review-m1-gameplay.md), code-review-m1-plan (vault/reference/tech/conventions/code-review-m1/code-review-m1-plan.md), code-review-m1-deferred (vault/reference/tech/conventions/code-review-m1/code-review-m1-deferred.md), systems-core-index (vault/reference/tech/systems/core/systems-core-index.md), systems-combat-index (vault/reference/tech/systems/combat/systems-combat-index.md), systems-enemies-index (vault/reference/tech/systems/enemies/systems-enemies-index.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md)
- expected_output: see done_when
- done_when: No logic block is repeated in two or more classes of these systems where a shared helper, component or base class can hold it; behaviour unchanged (same numbers, same tests); Blueprint-overridden property names kept or redirected; builds; all automation tests pass; the result lists each merge (before places, shared code).
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-560
- usage: included in the executor run of task-560
- runs: 1
- milestone: M2
- started: 2026-11-15T05:59:45Z
- waiting_for: none
- result: Commit 9dd8ecf9. Detection: exact clones of 5+ normalized lines over Source/RogueRigs (comments and blank lines stripped) plus review of the code-review-m1 findings. Merges: (1) ARRWeapon::FireOnce and ARRShotgun::FireOnce shot preconditions and damage-spec warning -> ARRWeapon::CanFireShot and MakeShotDamageSpec(ShotLabel); (2) URRGE_Damage, URRGE_DamageFlat, URRGE_DamageExplosion constructors (instant policy, TargetTagRequirements subobject refusing State.Dead and State.Invulnerable) -> new abstract base URRGE_InstantDamage (Damage/RRGE_InstantDamage), same subobject name, no asset references these classes; (3) robot tests: SpawnRobot<T> (native, ARRTestPickupXP drop) copied in RRHeavyTests, RRShooterTests, RRKamikazeTests, RRRobotMovementTests (SpawnLightRobot), SpawnRobot<T>(Class) copied in RRHeavyIntegrationTests and RRShooterIntegrationTests, Health() copied in 5 files -> RRTestHarness. Kept: ARREnemy/ARRMiner ASC + attribute set + MoveSpeed binding (about 20 lines each, F12): a shared ARRCombatCharacter base reparents BP_Miner and every robot Blueprint (R10, medium risk), left for the owner; per-robot EnterState/ResetStateMachine (different state enums); FRRWaveDirectorConfig::MakeLastLevel (owner-frozen copy of MakeDefault, kept on doubt). No reflected name changed, no Blueprint impact. Checks: editor and game targets build; full suite 314/315, only the pre-existing RogueRigs.Cheats.LightHalo failure. Budget overrun (ALERT at 02): project-wide sweep of about 105k lines, two non-unity verification builds and full suites per subtask.

## Relations
- [[task-560-project-cleanup]] — parent global task.
