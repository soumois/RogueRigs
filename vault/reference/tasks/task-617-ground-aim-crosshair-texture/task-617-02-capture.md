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
- started: 2026-11-27T23:45:52Z
- waiting_for: owner go on the look, Saved/Captures/task617-sheet/sheet.png (and whether the ring should stay around the crosshair, owner remark 'le cercle a disparu')
- result: 3 launches (Marker617a, 617b, 617c); sheet Saved/Captures/task617-sheet/sheet.png and cmp-mb.png. C1 C3 C4 C5 C6 seen, C2 seen on floor and cliff, over a robot unverified (the chaser exploded twice); marker about 36-42 px vs 12-14 px ring, miner hides the marker when the cursor is close (marker never hides the miner), 195 px not low (about 5x the on-screen size), perspective tilts the crosshair at the screen edges. Remains: owner go, then doc subtask 03.

## Relations
- [[task-617-ground-aim-crosshair-texture]] — parent global task.
