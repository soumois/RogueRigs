---
id: wbp-upgrade-tile
description: "WBP_UpgradeTile: one tile of the Upgrades grid, icon, level n/15, level bar, amber selection frame; created by C++ per MetaUpgrades.csv row."
parent: blueprints-ui-index
kind: doc
---
# WBP_UpgradeTile

- asset_path: /Game/RogueRigs/UI/WBP_UpgradeTile
- parent_class: `URRUpgradeTileWidget` ([[sys-main-menu]])
- purpose: one upgrade of [[wbp-upgrades]]; the focus selects it, a click moves on to Buy.
- origin: WBP_UpgradeTile of the single-agent trial (copy RogueRigs-simple, 459d642), reparented; replaces the layout of tasks 593 and 594.
- components (SizeBox > Tile canvas): TileButton, SelectedFrame (amber), Icon 92 x 92, LevelText "n/15", LevelBar 140 x 8.
- exposed_defaults: none. events: none in the graph. logic_in_bp: none.
- owner_agent: agent-bp
- verified (2026-12-23): -game 1920 x 1080 and 2560 x 1080, compared with the captures of the trial (`Saved/Captures/AUR_m_1920`, `AUR_m_2560`).

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-upgrades]] — the screen that creates the tiles.
