---
id: main-menu
description: "Main menu at game start: background image content and camera, layout, the three buttons (New Run, Options placeholder, Exit), start-up map. Open for menu work."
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
- Full-screen image with a dark gradient behind a left column: the ROGUE RIGS game logo of the title screen ([[meta-progression-ui-assets]]; owner 2026-11-24, "Oui, logo au menu", [[task-595-oui-logo-menu-logo]]; drawn by the widget, never in the image; was the text "ROGUE RIGS"), then the buttons "New Run", "Options", "Exit".
- Labels in English, exactly these words, hardcoded in the widget (not in screen_texts.json).
- Buttons (provisional, owner 2026-11-06, [[task-487-main-menu-buttons-plate]]; were bare white text turning orange): the cream rusty plate of the run-lost and pause buttons, dark brown Roboto Bold label, all three the same size, stacked in the left column under the title; Options is active since task-510 ([[options-screen]], provisional, owner 2026-11-12). Mouse hover is the plate hover of [[ui-button-hover]]; keyboard focus shows no outline (owner 2026-11-13, UI batch, provisional; was a thin orange (1, 0.35, 0.1) outline around the plate): focus stays on New Run and Enter starts a run. Logo, background image and left gradient unchanged.
- No animation, no music.

## Title, saves and upgrades screens (owner 2026-11-24, provisional, [[task-593-meta-progression-save]])
- Look (owner go on the mockups 2026-11-24, "Go, Riftstone A", provisional, [[task-594-meta-progression-look]]): house riveted teal and gunmetal frames with corner brackets and gunmetal title plates with teal ends; amber field labels with thin dividers on the slot cards; teal trash hold bar; red warning line and red-ended "Delete save data" plate in the modal; upgrade tiles with white and teal icons, teal outline on the selected tile, gold on a maxed one; Riftstone icon sapphire. Assets: [[meta-progression-ui-assets]].
- Title screen first, at a launch outside the editor: the menu background image, the ROGUE RIGS game logo ([[meta-progression-ui-assets]], since [[task-594-meta-progression-look]]), "Press any key to continue" at the bottom centre, slowly pulsing. Any key, mouse button or gamepad button opens the saves screen.
- Saves screen over the blurred, darkened title screen: title "SAVES", three slot cards 1 to 3. A used slot shows "Last Save" (dd-mm-yyyy HH:MM:SS), "Play Time" (h:mm) and "Runs Started", with a trash button under it; an empty slot is a "Create Save" button, no trash. A card or Create Save loads or creates the slot and opens this menu; Escape returns to the title screen.
- Delete: holding the trash 1.5 s fills a bar on it, an early release empties it; then a modal "Delete save slot?", trash icon, "Are you sure you want to delete this save?", "This action is irreversible!", buttons "Delete save data" and "Cancel", focus and Escape on Cancel. The deleted slot shows Create Save.
- Upgrades button, second in the column (New Run, Upgrades, Options, Exit); no change-slot button. Upgrades screen: title "UPGRADES", back arrow, Riftstone balance at the top, 12 upgrade tiles in a 4 x 3 grid with their level "n/15"; the selected tile fills a right panel: name, one-line description, current => next value, cost, "Upgrade" button (greyed when short, "MAX" at max level); "Refund All", no confirmation; Back or Escape returns here. No categories, no market. Values: [[ore-economy]] Meta-progression.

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
