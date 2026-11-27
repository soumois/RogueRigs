---
id: task-606-02-tumble-cpp
description: "Agent-cpp: chaotic tumble of the grenade shell in flight, C++, visual only, values exposed to the Blueprint"
parent: task-606-grenade-meshy-mesh
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:33:36Z
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
