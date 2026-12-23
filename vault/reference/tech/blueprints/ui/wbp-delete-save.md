---
id: wbp-delete-save
description: "WBP_DeleteSave: removed 2026-12-23, the delete confirmation is now a dialog inside WBP_Saves; history only."
parent: blueprints-ui-index
kind: doc
---
# WBP_DeleteSave

- removed (2026-12-23): asset and class `URRDeleteSaveModalWidget` deleted; see ConfirmDialog of [[wbp-saves]]. The lines below are history.
- asset_path: /Game/RogueRigs/UI/WBP_DeleteSave
- parent_class: `URRDeleteSaveModalWidget` ([[sys-main-menu]])
- purpose: the modal a full trash hold opens over [[wbp-saves]] ([[main-menu]]); Delete save data empties the slot, Cancel or Escape keeps it; focus starts on Cancel.
- components (Root CanvasPanel, direct children):

| Widget | Anchors / slot | Notes |
|---|---|---|
| Veil (Image, Visible) | (0,0)-(1,1) | black alpha 0.6, takes the clicks off the saves screen |
| Frame (Image) | (0.2,0.25)-(0.8,0.75) | T_Meta_PanelFrame Box, margins 0.19 / 0.13 (task-594-04) |
| HeaderPlate (Border) | point (0.5,0.262), align (0.5,0.5), auto size | T_Meta_HeaderPlate Box (margins 0.08 / 0), padding 64/6/64/8, on the top bar of the frame; holds HeaderText "Delete save slot?", Roboto Bold 40, outline 2 |
| TrashIcon (Image) | point (0.5,0.385), 80 x 80, auto size | T_Meta_Icon_Trash, HitTestInvisible |
| QuestionText | point (0.5,0.465) | "Are you sure you want to delete this save?", 32 |
| WarningText | point (0.5,0.52) | "This action is irreversible!", 32, red (0.85, 0.08, 0.03), as on the validated mockup |
| DeleteButton | point (0.5,0.625), offset -16, align (1,0.5), auto size | T_Meta_ButtonDelete Box 760 x 150, margins 0.13 / 0 (red ends), DeleteText "Delete save data" 28, padding 95/9 |
| CancelButton | point (0.5,0.625), offset +16, align (0,0.5), auto size | plate, "Cancel" 28, padding 105/20 |

- exposed_defaults: none.
- events: none in the graph; C++ binds both buttons, Escape = Cancel, plate hover.
- logic_in_bp: none.
- assets: T_Meta_PanelFrame, T_Meta_HeaderPlate, T_Meta_Icon_Trash, T_Meta_ButtonDelete ([[meta-progression-ui-assets]]), T_Shop_ButtonContinue.
- verified (task-594-04): -game 1920 x 1080, 1280 x 720, 1920 x 1200, 2560 x 1080, `Saved/Captures/T594_Modal_sheet.png`.
- owner_agent: agent-bp
- verified (task-593-06): -game 1920 x 1080, `Saved/Captures/T593_Flow4/ic_00.png`; `rr.Debug.SlateKey Escape` with the focus on Cancel logged `delete modal of slot 2 closed (cancelled)`; `rr.Menu.Saves confirm` logged `slot 2 deleted` and the card showed Create Save (`T593_Flow2/gf_00.png`); a relaunch listed the slot empty. Layout reworked in task-593-09 after the 1920 x 1200 frame showed the buttons on the frame border: checked at 1920 x 1200 and 2560 x 1080 (`Saved/Captures/T593_Modal_sheet.png`). Not seen: real mouse clicks.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-saves]] — the screen under it.
- [[meta-progression-ui-assets]] — its textures.
- [[wbp-ui-trash-icon]] — the temporary icon it used before task-594 (removed).
