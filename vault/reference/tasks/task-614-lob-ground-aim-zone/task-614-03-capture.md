---
id: task-614-03-capture
description: "Capture: One -game capture of the ground aim zone"
parent: task-614-lob-ground-aim-zone
kind: task
status: done
---
# Ground aim zone for lobbed weapons: strip along the aim line and landing circle: capture

- goal: One -game capture of the ground aim zone
- agent: capture
- depends_on: task-614-02-zone-look
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the strip on the floor along the aim; C2 the dimmer part beyond range; C3 a circle of each size with both weapons owned; C4 the strip stopped at a wall, not over it; C5 a grenade landing inside its circle; C6 the red laser unchanged. Sheet sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-614
- usage: included in the executor run of task-614
- runs: 3
- milestone: M2
- started: 2026-11-27T17:58:03Z
- waiting_for: none
- result: 3 launches (Saved/Captures/Zone614a look round before the emissive fix, Zone614b, Zone614c), sheet Saved/Captures/task614-sheet/sheet.png. C1 seen (flat teal strip along the aim, zc_01, za_02); C2 seen (strip dimmer past the 900 circle centre, crop2-a); C3 seen (rings of 200 and 150 at 900 and 800 uu, zc_01, za_02); C4 seen (strip stops at the top wall face zc_01 and the left cliff edge zb_00; the circle may spill past the edge, it shows the blast radius); C5 seen (explosions inside the circles, za_06); C6 seen (thin red laser, stops on the robot the strip passes under). A5 hidden at death seen (zd_00). GameUserSettings back to 1920x1080 and pause-on-focus-loss on (checked).

## Relations
- [[task-614-lob-ground-aim-zone]] — parent global task.
