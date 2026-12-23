---
id: main-menu
description: "Main menu at game start: background image content and camera, layout, the buttons, title, saves and upgrades screens, start-up map. Open for menu work."
parent: run-index
kind: spec
status: provisional
---
# Main menu

All values provisional, owner 2026-10-28 ("ok" to Q1 to Q11 of [[task-337-main-menu-background]]).

## Background image
- One static 16:9 image, key art style ([[art-style-guide]], [[color-code]]), made by the art agent through Kie.ai GPT Image 2 image-to-image from `vault/assets/keyart.jpg`, `rigs-lineup.jpg` and `enemies-lineup.jpg`; 1K (cap kept), stretched to the screen.
- Content: the miner and his drone at the cliff edge of the arena asteroid, facing the void (indigo, violet, magenta nebula, stars, floating asteroids, a distant planet as in the key art; image only, the in-game void stays without planet); violet Duskite crystals in the rocks; a few corporate robots (yellow chasers, red eyes) coming over the rocks behind; left third calmer and darker for the menu column.
- Camera: three-quarter view about 35 degrees, lower than the game camera; [[art-style-guide]] A12 stays the rule for gameplay scene art.
- No text, no UI in the image.

## Layout
- Full-screen image with a dark gradient behind a left column: the ROGUE RIGS game logo of the title screen ([[meta-progression-ui-assets]]; owner 2026-11-24, "Oui, logo au menu", [[task-595-oui-logo-menu-logo]]; drawn by the widget, never in the image; was the text "ROGUE RIGS"), then the buttons "New Run", "Upgrades", "Saves", "Options", "Exit".
- Labels in English, exactly these words, hardcoded in the widget (not in screen_texts.json).
- Buttons (provisional, owner 2026-11-06, [[task-487-main-menu-buttons-plate]]; were bare white text turning orange): the cream rusty plate of the run-lost and pause buttons, dark brown Roboto Bold label, all the same size, stacked in the left column under the title; Options is active since task-510 ([[options-screen]], provisional, owner 2026-11-12). Mouse hover is the plate hover of [[ui-button-hover]]; keyboard focus shows no outline (owner 2026-11-13, UI batch, provisional; was a thin orange (1, 0.35, 0.1) outline around the plate): focus stays on New Run and Enter starts a run. Logo, background image and left gradient unchanged.
- No animation, no music.

## Title, saves and upgrades screens (owner 2026-11-24, provisional, [[task-593-meta-progression-save]])
- Look and layout (2026-12-23, owner: the trial screens and the golden crystal "sont meilleurs"), provisional: the screens reuse the pieces of the pause and level-end screens: bolted title bars, riveted frame with teal corners, cream plate buttons, amber field labels. Replaces the look of [[task-594-meta-progression-look]] (kept: the logo).
- Title screen first, at a launch outside the editor: the menu background image, the ROGUE RIGS game logo at the left ([[meta-progression-ui-assets]]), "Press any key to continue" at the bottom centre, slowly pulsing. Any key, mouse button or gamepad button opens the saves screen.
- Saves screen over the blurred, darkened title screen, or over the blurred main menu from its Saves button: title "SAVES", slots 1 to 3 side by side, "Back". A used slot is a framed block with "Play time" (h:mm:ss), "Runs launched" and "Last save" (23 Dec 2026, 06:00), and "Hold to delete" under it; an empty slot is a "Create Save" button. A slot whose file is damaged reads "This save cannot be read": it is never loaded nor overwritten, only "Hold to delete" acts on it. A block or Create Save loads or creates the slot and opens this menu; Back or Escape returns to the main menu when a slot is loaded, else to the title.
- Delete: holding "Hold to delete" 1.5 s fills it in red, an early release empties it; then a dialog "Delete save 2?", "This cannot be undone.", buttons "Delete" and "Cancel", focus and Escape on Cancel. The deleted slot shows Create Save.
- Buttons of the column: New Run, Upgrades, Saves, Options, Exit. Upgrades screen over the blurred menu: title "UPGRADES", 12 tiles in a 4 x 3 grid with icon, level "n/15" and level bar, amber frame on the selected tile; at the right the Aurelite balance and a framed panel: icon, name, "Level n of 15", one-line description, current > next value, cost ("MAX" at max level); "Buy" (greyed when short or at max), "Refund All" (no confirmation), "Back"; Back or Escape returns here. No categories, no market. Values: [[ore-economy]] Meta-progression.

## Behaviour
- New Run: resets the run and opens L_ArenaM1 at level 1 ([[run-structure]]) behind the loading screen of the level changes ([[wbp-loading]], "DROPPING IN", "Level 1"): drawn over the menu before the map opens, kept in the arena until level 1 is ready (gameplay held as between levels), then a 0.5 s fade in from black. The map loading has no measured progress, so the loading animation of [[intermission]] replaces the bar (owner 2026-10-30, provisional, task-379).
- Level 1 terrain (owner 2026-11-10, provisional, [[task-496-generator-in-runs]]): generated in the background as soon as the menu opens, without blocking the menu; New Run builds level 1 from it, waiting behind the loading screen if it is not ready yet. Retry draws a new run and generates its level 1 the same way.
- Options: opens the [[options-screen]] (task-510, provisional, owner 2026-11-12); Back or Escape returns here.
- Exit: quits the game.
- Mouse cursor shown; keyboard focus on New Run (Enter starts a run).
- Start-up: a launch outside the editor (-game, packaged) opens the menu map L_MainMenu; the editor and PIE keep L_ArenaM1 and start a run directly.
- Run won (owner 2026-10-30, provisional, task-390 Q3, Q4): the button of the run-won end screen reads "Main Menu"; it resets the run (ore back to 0) and opens L_MainMenu directly (no loading screen, no fade), in the packaged game, -game and PIE alike. The run-lost screen has "Retry" and "Main Menu" ([[death-screen]], owner 2026-11-06, task-484).
- The run-lost screen Main Menu button returns here too ([[death-screen]], owner 2026-11-06, task-484; was out of scope). The pause menu Exit returns here as the run-won button does ([[pause-menu]], owner 2026-11-03, task-424 Q1).

## Relations
- [[run-index]] — parent index.
- [[run-structure]] — the run New Run starts.
- [[art-style-guide]] — rules the background follows.
- [[wbp-loading]] — the loading screen New Run shows.
- [[task-337-main-menu-background]] — the task that makes the image.
- [[task-338-main-menu-screen]] — the task that builds the screen.
- [[pause-menu]] — the in-run pause menu whose Exit leads here.
- [[options-screen]] — the screen the Options button opens.
- [[meta-progression-ui-assets]] — logo, frames and icons of the title, saves and upgrades screens.
- [[task-595-oui-logo-menu-logo]] — the réglage that put the logo on this menu.
