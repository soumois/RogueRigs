---
id: wbp-save-card
description: "WBP_SaveCard: one save slot card, used panel with Last Save, Play Time, Runs Started and hold-to-delete trash, or a Create Save plate."
parent: blueprints-ui-index
kind: doc
---
# WBP_SaveCard

- asset_path: /Game/RogueRigs/UI/WBP_SaveCard
- parent_class: `URRSaveCardWidget` ([[sys-main-menu]])
- purpose: one slot of [[wbp-saves]]; shows UsedPanel or EmptyPanel, never an empty data block.
- components (Root CanvasPanel):

| Widget | Anchors / slot | Notes |
|---|---|---|
| UsedPanel (CanvasPanel) | (0,0)-(1,1) | shown for a used slot |
| CardButton (Button, in UsedPanel) | (0,0.08)-(1,0.82) | T_Meta_PanelFrame Box style, ImageSize 376 x 512, margins 0.19 / 0.13 (hover tint 1.15, pressed 0.8); holds ValueColumn (VerticalBox, centred): LastSaveLabel, LastSaveValue (22), DividerA, PlayTimeLabel, PlayTimeValue, DividerB, RunsStartedLabel, RunsStartedValue (Roboto Bold 26, labels amber (1, 0.6, 0.18), values white, outline 1); dividers flat 280 x 2 (0.85, 0.75, 0.6, 0.55), padding 14 |
| TrashOverlay (Overlay, in UsedPanel) | point (0.5,1), align (0.5,1), auto size | TrashButton (T_Meta_TileFrame Box, ImageSize 96 x 96, margins 0.24, hover 1.2, pressed 0.8; content TrashGlyph, Image T_Meta_Icon_Trash 44 x 44, padding 28/24) and TrashFill (ProgressBar, fill teal (0.05, 0.75, 0.7, 0.55), transparent background, HitTestInvisible, padding 14) |
| EmptyPanel (CanvasPanel) | (0,0)-(1,1) | EmptyFrame (Button, HitTestInvisible, render opacity 0.5, same T_Meta_PanelFrame brush, (0,0.08)-(1,0.82)); CreateButton plate (T_Shop_ButtonContinue Box 320 x 82), point (0.5,0.45), CreateText "+ Create Save" Roboto Bold 30 dark brown, padding 62/18 |
| SlotTab (Border, last child, drawn on top) | point (0.5,0.08), align (0.5,0.5), auto size | T_Meta_HeaderPlate Box 320 x 60, padding 40/0/40/2; holds SlotNumberText "1" to "3", Roboto Bold 44, cream, outline 3 |

- exposed_defaults: `SlotIndex` (per instance in WBP_Saves).
- events: none in the graph; C++ binds CardButton and CreateButton (choose the slot), TrashButton OnPressed / OnReleased (hold over 1.5 s, early release empties), plate hover of the three buttons.
- logic_in_bp: none.
- assets: T_Meta_PanelFrame, T_Meta_TileFrame, T_Meta_HeaderPlate, T_Meta_Icon_Trash ([[meta-progression-ui-assets]]), T_Shop_ButtonContinue.
- gotcha (task-594-03): a Box brush on a plain texture (Image, Border, a Button without the plate hover) sizes its corners from the texture size, not ImageSize; a hovered plate button (material of [[sys-button-hover]]) uses ImageSize. The frame textures are cut at the corner size they are drawn at.
- owner_agent: agent-bp

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-saves]] — the screen that places it three times.
- [[meta-progression-ui-assets]] — its textures.
