---
id: task-594-03-title-and-saves-look
description: "Bp: Apply the validated look to the title screen and the saves screen."
parent: task-594-meta-progression-look
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look: bp

- goal: Apply the validated look to the title screen and the saves screen.
- agent: bp
- depends_on: task-594-02-logo-and-ui-elements
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: Title shows the logo; saves screen matches the mockup; task-593 behaviour unchanged; doc nodes updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-594
- usage: included in the executor run of task-594
- runs: 1
- milestone: M2
- started: 2026-11-24T17:25:09Z
- waiting_for: none
- result: Title: LogoBox (ScaleBox, (0.18,0.04)-(0.82,0.36)) with T_Meta_Logo replaces the ROGUE RIGS text. Saves: SAVES on a header plate with bolted side bars, separators; cards on T_Meta_PanelFrame with slot number tabs, amber labels and dividers, translucent frame behind + Create Save, trash on the tile frame with the trash icon and a teal hold bar. Checked -game at 1920x1080, 1280x720, 1920x1200, 2560x1080 (Saved/Captures/T594_Saves_sheet.png); date font 22 after it touched the frame at 1920x1200. Gotcha found and fixed: plain-texture Box brushes size corners from the texture, frames recut at 377x512 and 229x232. Behaviour unchanged (same widget names, C++ untouched). Docs wbp-title, wbp-saves, wbp-save-card updated (a47c549e).

## Relations
- [[task-594-meta-progression-look]] — parent global task.
