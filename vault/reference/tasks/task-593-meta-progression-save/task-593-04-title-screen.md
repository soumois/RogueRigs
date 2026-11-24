---
id: task-593-04-title-screen
description: "Bp: Title screen at a launch outside the editor: menu background, "ROGUE RIGS", pulsing "Press any key to continue", any input opens the saves screen."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: bp

- goal: Title screen at a launch outside the editor: menu background, "ROGUE RIGS", pulsing "Press any key to continue", any input opens the saves screen.
- agent: bp
- depends_on: task-593-03-riftstone-ore-and-rules
- inputs: main-menu (vault/reference/gdd/run/main-menu.md), umg-layout (vault/reference/tech/conventions/umg-layout.md), wbp-loading (vault/reference/tech/blueprints/ui/wbp-loading.md)
- expected_output: see done_when
- done_when: A1 holds in a -game launch; level 1 terrain generation still starts in the background at start-up; the widget doc node is written.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T15:49:18Z
- waiting_for: none
- result: WBP_Title on URRTitleScreenWidget (background, ROGUE RIGS text, pulsing 'Press any key to continue'); ARRMainMenuPlayerController shows it when no save slot is loaded, else the main menu; any Slate key or mouse button opens the saves screen (checked with rr.Debug.SlateKey SpaceBar/Enter); level 1 layout still requested at start-up in the same frame; editor/PIE unchanged (L_ArenaM1 flow untouched). C++ of all start-up screens committed here. Captures at 4 resolutions: Saved/Captures/T593_Title_sheet.png. Doc wbp-title. Budget overrun (ALERT at 03): gros task with 10 subtasks and a full UI set.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
