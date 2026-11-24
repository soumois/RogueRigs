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
| CardButton (Button, in UsedPanel) | (0,0.08)-(1,0.82) | T_LevelEnd_Frame Box style (hover tint 1.15, pressed 0.8); holds ValueColumn (VerticalBox, centred): LastSaveLabel, LastSaveValue, PlayTimeLabel, PlayTimeValue, RunsStartedLabel, RunsStartedValue (Roboto Bold 26, labels orange (1, 0.55, 0.12), values white, outline 1) |
| TrashOverlay (Overlay, in UsedPanel) | point (0.5,1), align (0.5,1), auto size | TrashButton (plate T_Shop_ButtonContinue, content [[wbp-ui-trash-icon]] tinted dark brown, padding 104/14) and TrashFill (ProgressBar, fill (1, 0.42, 0.05, 0.65), transparent background, HitTestInvisible, padding 18/10) |
| SlotNumberText (TextBlock) | point (0.5,0.08), align (0.5,0.5) | "1" to "3", Roboto Bold 52, cream, outline 3 |
| EmptyPanel (CanvasPanel) | (0,0)-(1,1) | CreateButton plate, point (0.5,0.45), "Create Save" Roboto Bold 34 dark brown, padding 120/24 |

- exposed_defaults: `SlotIndex` (per instance in WBP_Saves).
- events: none in the graph; C++ binds CardButton and CreateButton (choose the slot), TrashButton OnPressed / OnReleased (hold over 1.5 s, early release empties), plate hover of the three buttons.
- logic_in_bp: none.
- assets: T_LevelEnd_Frame, T_Shop_ButtonContinue, WBP_UI_TrashIcon.
- owner_agent: agent-bp

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-saves]] — the screen that places it three times.
- [[wbp-ui-trash-icon]] — its trash icon.
