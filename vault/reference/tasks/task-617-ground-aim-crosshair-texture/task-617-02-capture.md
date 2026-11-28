---
id: task-617-02-capture
description: "Capture: One -game capture of the crosshair marker, then the owner go"
parent: task-617-ground-aim-crosshair-texture
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-617
- usage: included in the executor run of task-617
- runs: 1
- milestone: M2
- started: 2026-11-28T11:52:00Z
- waiting_for: none
- result: Owner go 2026-11-28 ('Oui, go') on Marker617e (sheet Saved/Captures/task617-sheet/sheet-v2.png): after the owner correction the 72 uu teal ring is kept and the owner crosshair added inside in the same teal (commit 739fb1295). C1, C3, C4, C5, C6 seen; C2 seen on floor and cliff, over a robot unverified; the miner hides the marker when close, the marker never hides the miner; 195 px not low (crosshair about 40 px on screen); perspective slants it at the screen edges. 5 launches (617a to 617e).

## Relations
- [[task-617-ground-aim-crosshair-texture]] — parent global task.
