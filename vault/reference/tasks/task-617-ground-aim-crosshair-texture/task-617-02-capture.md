---
id: task-617-02-capture
description: "Capture: One -game capture of the crosshair marker, then the owner go"
parent: task-617-ground-aim-crosshair-texture
kind: task
status: wait-answers
---
# Ground aim marker: the owner crosshair texture, black transparent, at least three times larger: capture

- goal: One -game capture of the crosshair marker, then the owner go
- agent: capture
- depends_on: task-617-01-crosshair-slice
- inputs: task-616-lob-ground-aim-marker (vault/reference/tasks/task-616-lob-ground-aim-marker.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md)
- expected_output: see done_when
- done_when: Frames from one -game run, side by side with the task-616 sheet: C1 the crosshair at the cursor on the aim line, its shape and supplied green readable; C2 no black square or fringe over floor, rock or robot; C3 about 72 uu, three times the old ring, next to the miner, with a sentence on whether it hides the miner; C4 dimmer beyond the longest Range; C5 stopped at a wall, not drawn over it; C6 the red laser unchanged. The result says whether 195 px looks low at that size (no proposal). Ends with the owner go on the look.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T23:50:13Z
- waiting_for: owner go on the look after his correction, Saved/Captures/task617-sheet/sheet-v2.png and cmp-mb-v2.png
- result: Owner correction 2026-11-28 applied (commit 739fb1295): the 72 uu teal ring is kept (RingWidth 9 uu, fill 0.1) and the owner crosshair is added inside it as a mask in the same teal (CrosshairScale 0.75, CrosshairGain 2.5 after Marker617d showed it too faint); colour-code row updated, green exception removed. Frames Marker617e: ring and crosshair readable at the cursor, no black, stopped at both walls, dimmer beyond range, gone at death, red laser unchanged; robot overlap unverified, miner hides the marker when close, 195 px not low. Remains: owner go, then doc 03 (sys-ground-aim-zone, bp-ground-aim-zone-material, aim-indicator line).

## Relations
- [[task-617-ground-aim-crosshair-texture]] — parent global task.
