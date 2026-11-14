---
id: task-558-04-wreck-bp
description: "Bp: Wreck Blueprint with the model and beacon"
parent: task-558-black-boxes
kind: task
status: done
---
# Secondary objective type: buried black boxes to dig out: bp

- goal: Wreck Blueprint with the model and beacon
- agent: bp
- depends_on: task-558-03-boxes-core
- inputs: color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: A4 holds in a -game run; Blueprint doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-558
- usage: included in the executor run of task-558
- runs: 1
- milestone: M2
- started: 2026-11-14T18:27:17Z
- waiting_for: none
- result: 21b43fb9. BP_BlackBox (ARRBlackBox, no override), SM_BlackBoxWreck slots MI_BlackBox_White/Teal/Metal/Rust/Box/Chip (instances of M_ArmoredCrate, chip magenta emissive x6) + MI_ObjectiveBeacon; BP_ArenaGrid BlackBoxClass = BP_BlackBox_C (chip class C++ default BP_PickupXPBig); made headless by Tools/unreal/setup_black_box.py (editor closed, read back). A4 seen in -game: wreck white/teal with magenta box in the rock top, beacon on/off/on (Saved/Captures/t558_04c/c1zoom.png). For captures: -RRSecondaryObjective=<n> command-line switch (a -dpcvars cvar arrives after the map grid builds) and capture.js --extra. Doc bp-black-box, bp-arena-grid. Budget ALERT (standard 90 turns / 1.5 M) already passed at 03: new cell type, objective type, pickup tag, model and materials in one task.

## Relations
- [[task-558-black-boxes]] — parent global task.
