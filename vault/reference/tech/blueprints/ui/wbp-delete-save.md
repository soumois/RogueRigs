---
id: wbp-delete-save
description: "WBP_DeleteSave: delete save confirmation modal with its texts, Delete save data and Cancel buttons; open to change its look or texts."
parent: blueprints-ui-index
kind: doc
---
# WBP_DeleteSave

- asset_path: /Game/RogueRigs/UI/WBP_DeleteSave
- parent_class: `URRDeleteSaveModalWidget` ([[sys-main-menu]])
- purpose: the modal a full trash hold opens over [[wbp-saves]] ([[main-menu]]); Delete save data empties the slot, Cancel or Escape keeps it; focus starts on Cancel.
- components (Root CanvasPanel, direct children):

| Widget | Anchors / slot | Notes |
|---|---|---|
| Veil (Image, Visible) | (0,0)-(1,1) | black alpha 0.6, takes the clicks off the saves screen |
| Frame (Image) | (0.24,0.27)-(0.76,0.72) | T_LevelEnd_Frame Box (UI.frameBrush) |
| TitleBarL / TitleBarR (Image) | point (0.5,0.325), offsets -250 / +250, 210 x 29, align (1,0.5) / (0,0.5) | T_Shop_TitleBar, the right one mirrored |
| HeaderText | point (0.5,0.325), auto size | "Delete save slot?", Roboto Bold 40, outline 2 |
| TrashIcon ([[wbp-ui-trash-icon]]) | point (0.5,0.405), auto size | render scale 1.4 |
| QuestionText | point (0.5,0.485) | "Are you sure you want to delete this save?", 32 |
| WarningText | point (0.5,0.54) | "This action is irreversible!", 32, orange (1, 0.55, 0.12) |
| DeleteButton | point (0.5,0.62), offset -20, align (1,0.5), auto size | plate, "Delete save data" 30, padding 120/24 |
| CancelButton | point (0.5,0.62), offset +20, align (0,0.5), auto size | plate, "Cancel" 30, padding 120/24 |

- exposed_defaults: none.
- events: none in the graph; C++ binds both buttons, Escape = Cancel, plate hover.
- logic_in_bp: none.
- assets: T_LevelEnd_Frame, T_Shop_TitleBar, T_Shop_ButtonContinue, WBP_UI_TrashIcon.
- owner_agent: agent-bp
- verified (task-593-06): -game 1920 x 1080, `Saved/Captures/T593_Flow4/ic_00.png`; `rr.Debug.SlateKey Escape` with the focus on Cancel logged `delete modal of slot 2 closed (cancelled)`; `rr.Menu.Saves confirm` logged `slot 2 deleted` and the card showed Create Save (`T593_Flow2/gf_00.png`); a relaunch listed the slot empty. Not seen: real mouse clicks.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-saves]] — the screen under it.
- [[wbp-ui-trash-icon]] — its icon.
