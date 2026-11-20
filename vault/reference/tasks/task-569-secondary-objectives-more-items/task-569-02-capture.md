---
id: task-569-02-capture
description: "Capture: check the counter and items in game"
parent: task-569-secondary-objectives-more-items
kind: task
status: done
---
# Secondary objectives: fix missing items and double their count: capture

- goal: check the counter and items in game
- agent: capture
- depends_on: task-569-01-cpp-check-fix
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 the HUD counter of the drawn objective shows the needed count; C2 at least one item with its blinking beacon on screen during a normal level.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-569
- usage: included in the executor run of task-569
- runs: 2
- milestone: M2
- started: 2026-11-20T15:00:47Z
- waiting_for: none
- result: Two -game launches on L_ArenaM1, level 1 drawn type (black boxes, 8 placed per rr.BlackBox.List, all burial depth 3). C1 seen: HUD counter BLACK BOXES 0/3 top right (Saved/Captures/t569_02/start_00.png, also on every frame). C2 seen: black box wreck in its rock pit with the white beacon lit on Saved/Captures/t569_02b/b2_00.png (crop Saved/Captures/t569_02b/crop_box-b2.png), unlit on b0_00.png (blink phase); boxes 0, 2, 3 each on screen at the game camera (Saved/Captures/t569_02b/contact_sheet.png). First launch t569_02 used rr.BlackBox.Goto 1 and its frames did not frame box 1 (no defect logged; second launch framed boxes 0, 2, 3).

## Relations
- [[task-569-secondary-objectives-more-items]] — parent global task.
