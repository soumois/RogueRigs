---
id: task-606-05-doc
description: "Agent-doc: update sys-weapons, bp-grenade and the vault node listing the kept grenade mesh files"
parent: task-606-grenade-meshy-mesh
kind: task
status: in-progress
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight: agent-doc

- goal: update sys-weapons, bp-grenade and the vault node listing the kept grenade mesh files
- agent: agent-doc
- depends_on: task-606-04-capture
- inputs: agent-doc (vault/reference/agents/agent-doc.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-grenade (vault/reference/tech/blueprints/player/bp-grenade.md), bp-grenade-launcher (vault/reference/tech/blueprints/player/bp-grenade-launcher.md), asset-pipeline (vault/reference/tech/pipelines/asset-pipeline.md)
- expected_output: see done_when
- done_when: sys-weapons describes the shell tumble; bp-grenade describes the new mesh, material, size and tumble values with the capture path; bp-grenade-launcher states its sphere is kept without tumble; the kept source files are listed in a vault node (existing asset list or a new mesh node linked from its index); lint clean; commit.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T16:40:40Z
- waiting_for: none
- result: open

## Relations
- [[task-606-grenade-meshy-mesh]] — parent global task.
