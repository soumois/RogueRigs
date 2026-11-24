---
id: wbp-upgrade-tile
description: "WBP_UpgradeTile: one tile of the Upgrades grid, icon, name, level n/15, teal selection and gold max outlines; created by C++ per MetaUpgrades.csv row."
parent: blueprints-ui-index
kind: doc
---
# WBP_UpgradeTile

- asset_path: /Game/RogueRigs/UI/WBP_UpgradeTile
- parent_class: `URRUpgradeTileWidget` ([[sys-main-menu]])
- purpose: one upgrade of [[wbp-upgrades]]; a click selects it.
- components (Root CanvasPanel):

| Widget | Anchors / slot | Notes |
|---|---|---|
| TileButton | (0,0)-(1,1) | T_Meta_TileFrame Box, margins 0.24 (hover tint 1.2, pressed 0.8) |
| MaxedFrame (Image) | same slot as SelectedFrame | RoundedBox outline 5, radius 14, gold (1, 0.72, 0.18); shown by C++ when the upgrade is at max (task-594-05) |
| SelectedFrame (Image) | (0,0)-(1,1), insets -3 | RoundedBox outline 5, radius 14, teal (0.1, 0.95, 0.9), transparent fill; shown on the selected tile, drawn over MaxedFrame |
| IconImage | point (0.5,0.37), 76 x 76 | row icon (T_Meta_Icon_*) |
| NameText | point (0.5,0.64), auto size | name, Roboto Bold 18, outline 1 |
| LevelText | point (0.5,0.78), auto size | "n/15", 22, orange |

- exposed_defaults: none.
- events: none in the graph; C++ binds TileButton (select) and its hover (no plate brightening); `MaxedFrame` is an optional binding of `URRUpgradeTileWidget` (commit 144c070a), visible when the row is maxed.
- logic_in_bp: none.
- assets: T_Meta_TileFrame ([[meta-progression-ui-assets]]).
- owner_agent: agent-bp

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-upgrades]] — the screen that creates the tiles.
