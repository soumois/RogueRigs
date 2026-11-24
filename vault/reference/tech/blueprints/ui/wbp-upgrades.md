---
id: wbp-upgrades
description: "WBP_Upgrades: main menu Upgrades screen, Riftstone balance, grid of 12 upgrade tiles, detail panel, Upgrade and Refund All; open to change its layout."
parent: blueprints-ui-index
kind: doc
---
# WBP_Upgrades

- asset_path: /Game/RogueRigs/UI/WBP_Upgrades
- parent_class: `URRUpgradesScreenWidget` ([[sys-main-menu]])
- purpose: the Upgrades screen of [[main-menu]], opened over [[wbp-main-menu]] (menu collapsed, z 45); values from `MetaUpgrades.csv` through [[sys-meta-upgrades]].
- components (Root CanvasPanel, direct children):

| Widget | Anchors / slot | Notes |
|---|---|---|
| BackgroundImage | (0,0)-(1,1) | T_MainMenuBackground |
| Veil (Image, Visible) | (0,0)-(1,1) | flat (0.005, 0.006, 0.015, 0.7) |
| BackButton (Button) | point (0.06,0.08), align (0.5,0.5), auto size | T_Options_Arrow 44 x 40 for every state, render scale X -1 (points left) |
| TitleText | point (0.06,0.08), offset left 46, align (0,0.5) | "UPGRADES", Roboto Bold 56, outline 2 |
| BalanceIcon (Image) | point (0.5,0.08), offset -8, 48 x 48, align (1,0.5) | T_Icon_Ore tinted (1, 0.66, 0.16): temporary Riftstone icon until [[task-594-meta-progression-look]] |
| BalanceText | point (0.5,0.08), align (0,0.5) | balance, Roboto Bold 44 |
| BalanceLabel | point (0.5,0.125), align (0,0.5) | "Riftstone", 26, amber |
| TileGrid (UniformGridPanel) | (0.05,0.19)-(0.6,0.9) | SlotPadding 8; C++ fills it with [[wbp-upgrade-tile]], 4 per row (URRMenuSettings::UpgradeGridColumns) |
| DetailFrame (Image) | (0.64,0.19)-(0.95,0.64) | T_LevelEnd_Frame Box |
| DetailNameText | point (0.795,0.235) | 40, outline 2 |
| DetailIcon (Image) | point (0.795,0.32), 88 x 88 | the row icon |
| DetailLevelText | point (0.795,0.39) | "n/15", 28, orange |
| DetailDescriptionText | (0.66,0.42)-(0.93,0.49), auto wrap | 26 |
| DetailValueText | point (0.795,0.53) | "+4%  =>  +6%" ("+30%" at max), 34, orange |
| CostPanel (HorizontalBox) | point (0.795,0.59), auto size | CostIcon (T_Icon_Ore tinted, 36 x 36) and CostText 34; hidden at max |
| UpgradeButton | point (0.795,0.7), auto size | plate, UpgradeButtonText "Upgrade" / "MAX" (set by C++), disabled when short or at max |
| RefundButton | point (0.795,0.82), auto size | plate, "Refund All", disabled when nothing is spent |

- exposed_defaults: class paths and grid columns in `URRMenuSettings`.
- events: none in the graph; C++ binds Back, Upgrade, Refund All, Escape (Back), plate hover.
- logic_in_bp: none.
- assets: T_MainMenuBackground, T_Options_Arrow, T_Icon_Ore, T_LevelEnd_Frame, T_Shop_ButtonContinue.
- owner_agent: agent-bp
- temporary look (task-593, provisional): tile icons are the existing stat icons `T_Icon_Stat_*` (32 x 32) and T_Icon_Ore for Starting Duskite, named in the `Icon` column of `MetaUpgrades.csv`; the Riftstone icon is the Duskite ore icon tinted amber. No new icon file was made; the final icons come from [[task-594-meta-progression-look]].
- verified (task-593-07): -game 1920 x 1080: `Saved/Captures/T593_Flow3` (menu with Upgrades second, screen, Back), `T593_Max` (Damage 15/15 "MAX" greyed, then Refund All gave back 527, balance 600), `T593_Max2` (Luck 3/15 selected, balance 583, "+3 => +4", cost 15).

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base.
- [[sys-meta-upgrades]] — levels, costs and balance.
- [[wbp-upgrade-tile]] — its tiles.
- [[wbp-main-menu]] — the menu its Back returns to.
