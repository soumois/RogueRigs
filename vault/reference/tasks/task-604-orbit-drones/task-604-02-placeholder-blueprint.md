---
id: task-604-02-placeholder-blueprint
description: "Bp: Orbit drones weapon Blueprint and the simple-shape drone placeholder."
parent: task-604-orbit-drones
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots: bp

- goal: Orbit drones weapon Blueprint and the simple-shape drone placeholder.
- agent: bp
- depends_on: task-604-01-behaviour
- inputs: sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), bp-mcp-lessons (vault/reference/agents/bp-mcp-lessons.md), placeholder-weapon-icons (vault/reference/gdd/art-audio/placeholder-weapon-icons.md)
- expected_output: see done_when
- done_when: Blueprints compile and save; in PIE 3 placeholder drones circle the miner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-604
- usage: included in the executor run of task-604
- runs: 1
- milestone: M2
- started: 2026-11-26T13:58:04Z
- waiting_for: none
- result: BP_OrbitDrones (parent ARROrbitDrones: DroneMesh /Engine/BasicShapes/Sphere scaled 0.6 x 0.6 x 0.24 = 60 uu disc, DroneMaterial MI_GB_OrbitDrone player-side white (0.80, 0.80, 0.76), no collision, no shadow), BP_Miner WeaponCatalogue entry; built headless by Tools/unreal/setup_orbit_drones.py (compiled, saved, read back). Tests RogueRigs.Integration 35/35 (catalogue eleven weapons, drones acquirable, one collision-free mesh per drone). In game (-game capture Saved/Captures/task604-02-od/contact_sheet.png, rr.Debug.AddWeapon): 3 white discs evenly spaced around the miner, turning between frames; HUD slot shows the name fallback Escort drones until the icon subtask.

## Relations
- [[task-604-orbit-drones]] — parent global task.
