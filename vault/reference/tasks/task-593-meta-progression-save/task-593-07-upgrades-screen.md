---
id: task-593-07-upgrades-screen
description: "Bp: Main menu Upgrades button and the Upgrades screen: balance, 12 tiles with levels, detail panel, Upgrade and Refund All, temporary icons."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: bp

- goal: Main menu Upgrades button and the Upgrades screen: balance, 12 tiles with levels, detail panel, Upgrade and Refund All, temporary icons.
- agent: bp
- depends_on: task-593-06-delete-save-modal
- inputs: main-menu (vault/reference/gdd/run/main-menu.md), ore-economy (vault/reference/gdd/run/ore-economy.md), umg-layout (vault/reference/tech/conventions/umg-layout.md), ui-button-hover (vault/reference/gdd/art-audio/ui-button-hover.md), Saved/Planner/refs-task-593/4.webp
- expected_output: see done_when
- done_when: A6 and A7 hold in a -game launch; tiles and panel come from the data table (A8); temporary icons are marked temporary in their file names and a vault note; the widget doc nodes are written.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T16:14:04Z
- waiting_for: none
- result: Main menu New Run, Upgrades, Options, Exit (UpgradesButton second); WBP_Upgrades on URRUpgradesScreenWidget: back arrow, UPGRADES, Riftstone balance, 12 WBP_UpgradeTile built from MetaUpgrades.csv in a 4x3 grid with n/15, detail panel (name, icon, level, description, current => next, cost), Upgrade greyed when short, MAX at max, Refund All, Back/Escape to the menu focusing Upgrades. Max level and costs read from the table (A8, RogueRigs.MetaUpgrades). Checked -game 1920x1080: T593_Flow3, T593_Max (MAX, Refund All 527), T593_Max2. Icons: existing T_Icon_Stat_* and T_Icon_Ore named in the CSV Icon column, Riftstone icon = T_Icon_Ore tinted amber; no new icon file, temporary look noted in wbp-upgrades (final icons task-594). Docs wbp-upgrades, wbp-upgrade-tile, wbp-main-menu. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
