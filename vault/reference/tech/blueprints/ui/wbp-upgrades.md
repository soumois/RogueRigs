---
id: wbp-upgrades
description: "WBP_Upgrades: main menu Upgrades screen, grid of 12 tiles, Aurelite balance, detail panel, Buy, Refund All, Back; open to change its layout."
parent: blueprints-ui-index
kind: doc
---
# WBP_Upgrades

- asset_path: /Game/RogueRigs/UI/WBP_Upgrades
- parent_class: `URRUpgradesScreenWidget` ([[sys-main-menu]])
- purpose: the Upgrades screen of [[main-menu]], over the blurred [[wbp-main-menu]] (z 45); values from `MetaUpgrades.csv` through [[sys-meta-upgrades]].
- origin: WBP_Upgrades of the single-agent trial (copy RogueRigs-simple, 459d642), reparented; replaces the layout of tasks 593 and 594.
- components (Root CanvasPanel):

| Widget | Anchors | Notes |
|---|---|---|
| Blur, Dim | (0,0)-(1,1) | as [[wbp-saves]] |
| TitleBarL, TitleBarR, Title | point (0.5,0.11) | "UPGRADES" 60 |
| TileGrid (UniformGridPanel) | point (0.075,0.56), align (0,0.5), auto size | filled by C++ with [[wbp-upgrade-tile]] |
| AureliteRow | point (0.745,0.215), auto size | icon, "Aurelite:", AureliteText |
| DetailFrame, Detail | (0.56,0.27)-(0.93,0.7) | DetailIcon, DetailName, DetailLevel, DetailDescription, DetailBonus, CostRow (CostText, "MAX" at max) |
| BuyButton, RefundButton | point (0.65,0.775), (0.84,0.775) | 340 x 88 plates |
| BackButton | point (0.745,0.895) | 360 x 88 plate |

- icons: `Icon` column of `MetaUpgrades.csv`: the T_Icon_Stat_* icons of the cards, T_Icon_Ore for Starting Duskite; T_Icon_Aurelite (T_Icon_Ore with a hue shift) for the currency.
- exposed_defaults: tile class and columns in `URRMenuSettings`. events: none in the graph. logic_in_bp: none.
- owner_agent: agent-bp
- verified (2026-12-23): -game 1920 x 1080 and 2560 x 1080, compared with the captures of the trial (`Saved/Captures/AUR_m_1920`, `AUR_m_2560`): selection and purchase with the mouse, then purchase and Refund All with the keyboard (`Saved/Captures/AUR_k`). Not seen: a maxed upgrade.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base.
- [[sys-meta-upgrades]] — levels, costs and balance.
- [[wbp-upgrade-tile]] — its tiles.
- [[ui-shared-pieces]] — plate, frame and title bars.
