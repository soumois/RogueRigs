---
id: task-614-02-zone-look
description: "Bp: Placeholder material and placement of the strip and circles"
parent: task-614-lob-ground-aim-zone
kind: task
status: done
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: bp

- goal: Placeholder material and placement of the strip and circles
- agent: bp
- depends_on: task-614-01-zone-logic
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md), ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md)
- expected_output: see done_when
- done_when: A4 and A5 hold: the strip and circles render flat on the floor with the Q4 values, the red laser unchanged; assets compile and save.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-614
- usage: included in the executor run of task-614
- runs: 1
- milestone: M2
- started: 2026-11-27T17:53:59Z
- waiting_for: none
- result: M_GroundAimZone (/Game/RogueRigs/FX, unlit translucent two-sided, Color, Shape 0 strip / 1 ring+fill, FillOpacity, RingOpacity, RingWidth; built headless by Tools/unreal/ground_aim_zone_material.py). Component pushes teal (0, 0.85, 0.75) x EmissiveGain 0.33 (at 1 the 10 % fill read as a solid disc in capture Zone614a), strip 16 uu at 25 % / 10 %, ring 4 uu at 60 %, fill 10 %, strip starts 40 uu out from the miner axis. Checked in -game frames Saved/Captures/Zone614b: flat teal strip and two rings on the floor, red laser unchanged, zone kept during the grenade reload.

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
