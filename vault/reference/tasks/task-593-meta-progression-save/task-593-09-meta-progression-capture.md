---
id: task-593-09-meta-progression-capture
description: "Capture: Visual check of the new screens and Riftstone in a -game run, sent to the owner."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: capture

- goal: Visual check of the new screens and Riftstone in a -game run, sent to the owner.
- agent: capture
- depends_on: task-593-08-riftstone-hud-and-end-lines
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: Frames at 1920x1080, 1280x720, 1920x1200, 2560x1080 for the screens, checklist: C1 title screen with "ROGUE RIGS" and "Press any key to continue"; C2 saves screen over the blurred title with one used card (Last Save, Play Time, Runs Started, trash) and one Create Save button; C3 trash held, bar partly filled; C4 delete modal with its texts and buttons; C5 main menu with New Run, Upgrades, Options, Exit; C6 Upgrades screen with balance, 12 tiles with levels, detail panel with current => next and cost; C7 HUD with the Riftstone counter beside Duskite in a level with a Riftstone deposit in view; C8 run-lost recap with the Riftstone kept line; nothing clipped or overlapping at any resolution.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 7
- milestone: M2
- started: 2026-11-24T16:23:33Z
- waiting_for: none
- result: 4 launches (one per resolution, menu flow then New Run into the arena) + 3 modal rechecks. C1-C8 seen at 1920x1080, 1280x720, 1920x1200, 2560x1080: Saved/Captures/T593_Cap_<res>/contact_sheet.png (title, saves with used card 2 and two Create Save, trash bar 55 %, delete modal, main menu New Run/Upgrades/Options/Exit, Upgrades Damage 3/15 balance 83 '+6% => +8%' cost 15, HUD Riftstone 7 beside Duskite with a Riftstone deposit next to the miner, run-lost 'Riftstone kept: 5 (80 %)'). Defect found and fixed: at 1920x1200 the modal buttons sat on the frame border; frame and rows respaced, rechecked at 1920x1200 and 2560x1080 (Saved/Captures/T593_Modal_sheet.png). Over the 5-launch capture rule by 2 for that recheck. Run-won line checked in subtask 08 at 1920x1080 only. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
