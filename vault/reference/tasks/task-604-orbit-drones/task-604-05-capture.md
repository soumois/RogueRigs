---
id: task-604-05-capture
description: "Capture: -game capture of the orbit drones in play."
parent: task-604-orbit-drones
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots: capture

- goal: -game capture of the orbit drones in play.
- agent: capture
- depends_on: task-604-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 3 drones evenly spaced around the miner; C2 a robot hit by a drone (damage number); C3 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-604
- usage: included in the executor run of task-604
- runs: 1
- milestone: M2
- started: 2026-11-26T14:11:17Z
- waiting_for: none
- result: 1 -game launch at 1600x900 (task604-05-od; plus task604-02-od counted in 02), spawner off, invulnerable, rr.Debug.AddWeapon BP_OrbitDrones, 5 chasers spawned 450 uu away. C1 seen: 3 white drone discs evenly spaced around the miner (Saved/Captures/task604-05-od/od_00.png, od_01.png). C2 seen: 15 damage numbers (drone Damage; rifle shows 10) on chasers at the orbit (od_00.png, od_02.png, od_03.png). C3 seen: HUD slot 2 shows the escort drones icon with 3 magazine segments (Saved/Captures/task604-05-od/hud-hud.png). No defect.

## Relations
- [[task-604-orbit-drones]] — parent global task.
