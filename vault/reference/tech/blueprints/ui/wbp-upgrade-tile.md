---
id: wbp-upgrade-tile
description: "WBP_UpgradeTile: one tile of the Upgrades grid, icon, name, level n/15 and orange selection outline; created by C++ per MetaUpgrades.csv row."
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
| TileButton | (0,0)-(1,1) | T_LevelEnd_Frame Box style (hover tint 1.2, pressed 0.8) |
| SelectedFrame (Image) | (0,0)-(1,1), insets -3 | RoundedBox outline 5, radius 14, orange (1, 0.55, 0.12), transparent fill; shown on the selected tile |
| IconImage | point (0.5,0.36), 56 x 56 | row icon |
| NameText | point (0.5,0.64), auto size | name, Roboto Bold 20, outline 1 |
| LevelText | point (0.5,0.78), auto size | "n/15", 22, orange |

- exposed_defaults: none.
- events: none in the graph; C++ binds TileButton (select) and its hover (no plate brightening).
- logic_in_bp: none.
- assets: T_LevelEnd_Frame.
- owner_agent: agent-bp

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-upgrades]] — the screen that creates the tiles.
