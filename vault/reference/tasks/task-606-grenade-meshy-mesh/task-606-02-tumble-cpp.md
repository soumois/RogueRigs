---
id: task-606-02-tumble-cpp
description: "Agent-cpp: chaotic tumble of the grenade shell in flight, C++, visual only, values exposed to the Blueprint"
parent: task-606-grenade-meshy-mesh
kind: task
status: done
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight: agent-cpp

- goal: chaotic tumble of the grenade shell in flight, C++, visual only, values exposed to the Blueprint
- agent: agent-cpp
- depends_on: task-606-01-import-mesh
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), grenade (vault/reference/gdd/weapons/grenade.md), agent-cpp (vault/reference/agents/agent-cpp.md)
- expected_output: see done_when
- done_when: The grenade shell rotates its visual mesh in flight with a random axis and a random speed between 180 and 360 deg/s per throw, the axis drifting smoothly (Q2); values exposed as Blueprint defaults; collision, arc, landing and explosion untouched; the grenade launcher shell does not tumble (Q3); builds; existing tests that touch the grenade still pass; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-606
- usage: included in the executor run of task-606
- runs: 1
- milestone: M2
- started: 2026-11-27T16:33:36Z
- waiting_for: none
- result: ARRGrenadeShell (Source/RogueRigs/Projectiles/RRGrenadeShell.h/.cpp): EditDefaultsOnly Grenade|Tumble values bTumble (false on the native class, so the grenade launcher shell does not tumble, Q3), TumbleSpeedMin 180, TumbleSpeedMax 360 deg/s (Q2), TumbleAxisDrift 90 deg/s (executor default, Q2 gives no drift rate). Launch rolls a random start orientation, spin axis and speed; StepTumble in Tick drifts the axis about a perpendicular axis and turns the actor; locations, collision, arc, landing and explosion untouched. C++ getters IsTumbleEnabled, SetTumbleEnabled, GetTumbleSpeed, GetTumbleAxis. Verify scope build + RogueRigs.Weapons.Grenade: build OK, 6 passed 0 failed (new test RogueRigs.Weapons.Grenade.Tumble: native shell still, tumbling shell turns, axis drifts, flight point unchanged). Commit 4123af1e.

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
