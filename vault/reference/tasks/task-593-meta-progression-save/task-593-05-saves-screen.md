---
id: task-593-05-saves-screen
description: "Bp: Saves screen over the blurred title screen: 3 cards or Create Save buttons, load or create, hold-to-delete trash with its fill bar."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: bp

- goal: Saves screen over the blurred title screen: 3 cards or Create Save buttons, load or create, hold-to-delete trash with its fill bar.
- agent: bp
- depends_on: task-593-04-title-screen
- inputs: main-menu (vault/reference/gdd/run/main-menu.md), umg-layout (vault/reference/tech/conventions/umg-layout.md), ui-button-hover (vault/reference/gdd/art-audio/ui-button-hover.md), Saved/Planner/refs-task-593/2.webp
- expected_output: see done_when
- done_when: A2, A3 and the hold part of A4 hold in a -game launch; the full bar opens the delete modal; the widget doc node is written.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T16:13:39Z
- waiting_for: none
- result: WBP_Saves (blur + veil over the title, SAVES, Card1..3 of WBP_SaveCard) on URRSavesScreenWidget/URRSaveCardWidget: used card shows Last Save dd-mm-yyyy HH:MM:SS, Play Time h:mm, Runs Started and a trash plate; empty slot is a single Create Save plate; card or Create Save loads/creates the slot and opens the main menu; Escape back to the title; trash hold fills TrashFill over 1.5 s, early release empties, full bar opens the modal. Checked -game 1920x1080 (Saved/Captures/T593_Flow4, T593_Flow2); real mouse hold not seen (bar forced by rr.Menu.Saves hold). Docs wbp-saves, wbp-save-card, wbp-ui-trash-icon. Four-resolution frames in subtask 09. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
