---
id: task-557-05-crate-bp
description: "Bp: Armored crate Blueprint with the model and blinking beacon"
parent: task-557-armored-crates
kind: task
status: done
---
# Secondary objective per level, first type: armored crates opened only by explosions: bp

- goal: Armored crate Blueprint with the model and blinking beacon
- agent: bp
- depends_on: task-557-04-hud-counter
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: A4 holds in a -game run; Blueprint doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-557
- usage: included in the executor run of task-557
- runs: 1
- milestone: M2
- started: 2026-11-14T17:49:18Z
- waiting_for: none
- result: BP_ArmoredCrate (ARRArmoredCrate, no override) spawned via BP_ArenaGrid ArmoredCrateClass; SM_ArmoredCrate slots set to MI_ArmoredCrate_Steel/Band/Seam and MI_ObjectiveBeacon (M_ArmoredCrate, blink 1.25 Hz). A4 seen in -game: gunmetal riveted crate, violet seams, white beacon blinking (Saved/Captures/t557_beacon2/beacon.png: off, on, on, off, off, on). One correction: first values read near black with no off phase (t557_beacon), lightened and off phase darkened. Doc bp-armored-crate, bp-arena-grid.

## Relations
- [[task-557-armored-crates]] — parent global task.
