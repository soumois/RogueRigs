---
id: task-601-02-placeholder-blueprint
description: "Bp: Flamethrower weapon Blueprint and its placeholder flame effect."
parent: task-601-flamethrower
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim: bp

- goal: Flamethrower weapon Blueprint and its placeholder flame effect.
- agent: bp
- depends_on: task-601-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE the flame effect fills the cone while firing.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-601
- usage: included in the executor run of task-601
- runs: 1
- milestone: M2
- started: 2026-11-26T12:54:38Z
- waiting_for: none
- result: BP_Flamethrower (parent ARRFlamethrower, FlameMaterial M_FlamePuff) and M_FlamePuff built headless by Tools/unreal/setup_flamethrower.py; BP_Miner catalogue entry; compiled and saved; RogueRigs.Integration.StartLoadout passes (8 catalogue weapons). -game frames (Saved/Captures/task601-02-flame2/zoom.png): orange-yellow flame puffs fill the cone from the rifle Muzzle along the aim while firing, 4-damage ticks shown; first pass too pale, one colour correction (emissive 2.5 -> 1.2, more saturated).

## Relations
- [[task-601-flamethrower]] — parent global task.
