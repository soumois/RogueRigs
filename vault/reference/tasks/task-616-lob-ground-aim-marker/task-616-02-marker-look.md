---
id: task-616-02-marker-look
description: "Bp: M_GroundAimZone adapted or reused for the small teal ring with faint fill and its dimmer beyond-range state"
parent: task-616-lob-ground-aim-marker
kind: task
status: in-progress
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
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T18:29:21Z
- waiting_for: none
- result: open

## Relations
- [[task-616-lob-ground-aim-marker]] — parent global task.
