---
id: task-616-02-marker-look
description: "Bp: M_GroundAimZone adapted or reused for the small teal ring with faint fill and its dimmer beyond-range state"
parent: task-616-lob-ground-aim-marker
kind: task
status: done
---
# Ground aim marker: one small circle at the cursor distance on the aim line, replacing the strip and landing circles: bp

- goal: M_GroundAimZone adapted or reused for the small teal ring with faint fill and its dimmer beyond-range state
- agent: bp
- depends_on: task-616-01-marker-logic
- inputs: bp-ground-aim-zone-material (vault/reference/tech/blueprints/fx/bp-ground-aim-zone-material.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: The marker renders in game as the aim-indicator Ground aim marker line says (teal ring about 24 uu across, ring about 3 uu, about 60 % with a 10 % fill, about half beyond range, unlit, static), the ring line stays crisp at that small size; strip-only material parts are removed or left unused and noted for the doc subtask.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-616
- usage: included in the executor run of task-616
- runs: 1
- milestone: M2
- started: 2026-11-27T18:29:21Z
- waiting_for: none
- result: Done, no asset change. M_GroundAimZone reused as is: Shape 1 (ring plus fill, fwidth-antialiased edges) gives the marker; the component pushes RingWidth 0.25 (3 uu of a 12 uu radius), RingOpacity 0.6 / FillOpacity 0.1 within range, x0.5 beyond, Color x EmissiveGain 0.33 (task-614 tuning kept). Seen in -game frames Saved/Captures/Marker616b (ma, mc): small teal ring flat on the floor at the cursor, ring crisp at about 12 px wide at 1920x1080 default camera, fill barely visible as intended. Strip-only part left unused for the doc subtask: Shape 0 branch (flat rectangle at FillOpacity); the 40 uu StripStartOffset was removed with the strip code.

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
