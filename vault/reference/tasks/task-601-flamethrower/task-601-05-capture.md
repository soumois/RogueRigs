---
id: task-601-05-capture
description: "Capture: -game capture of the flamethrower in play."
parent: task-601-flamethrower
kind: task
status: done
---
# Flamethrower: short continuous cone toward the aim: capture

- goal: -game capture of the flamethrower in play.
- agent: capture
- depends_on: task-601-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the flame cone from the Muzzle toward the aim; C2 robots inside hit (damage numbers); C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-601
- usage: included in the executor run of task-601
- runs: 1
- milestone: M2
- started: 2026-11-26T13:07:18Z
- waiting_for: none
- result: -game captures (L_ArenaM1, BP_Flamethrower added by rr.Debug.AddWeapon, aim fixed yaw 0, spawner off, invulnerable): C1 seen: orange-yellow flame puffs fill a cone from the rifle Muzzle along the aim (Saved/Captures/task601-02-flame2/zoom.png; also task601-05-flame/flame.png, partly behind a heavy). C2 seen: 4-damage numbers stacked over the heavy standing in the cone, several per second (task601-05-flame/flame.png); robots beside the miner show none. C3 seen: flamethrower icon in HUD slot 2, reads as a flamethrower at slot size (task601-05-flame/hud.png). 3 launches over subtasks 02 and 05. ALERT cause: see 03.

## Relations
- [[task-601-flamethrower]] — parent global task.
