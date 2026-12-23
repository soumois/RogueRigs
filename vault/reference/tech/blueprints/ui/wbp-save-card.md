---
id: wbp-save-card
description: "WBP_SaveCard: one save slot of WBP_Saves, framed figures, Create Save, or the unreadable message, with the hold-to-delete button."
parent: blueprints-ui-index
kind: doc
---
# WBP_SaveCard

- asset_path: /Game/RogueRigs/UI/WBP_SaveCard
- parent_class: `URRSaveCardWidget` ([[sys-main-menu]])
- purpose: one slot of [[wbp-saves]]; C++ shows the parts of the slot state (used, empty, unreadable).
- origin: WBP_SaveSlot of the single-agent trial (copy RogueRigs-simple, 459d642), reparented; replaces the layout of tasks 593 and 594.
- components (SizeBox 420 x 680 > Card canvas):

| Widget | Slot | Notes |
|---|---|---|
| NumberText | top -4 | "1" to "3", 56, above the frame |
| SaveButton | top 30, height 540 | T_LevelEnd_Frame block; SaveContent: "Play time" / PlayTimeValue, "Runs launched" / RunsValue, Divider, "Last save" / LastSavedDate / LastSavedTime |
| CreateButton | y 300, 420 x 102 | plate, "Create Save" (empty slot) |
| UnreadableText | centre | "This save cannot be read" (damaged file) |
| DeleteGroup | y 625, 380 x 88 | DeleteButton (plate), DeleteFill (red ProgressBar over the plate only), DeleteText "Hold to delete"; used or unreadable slot |

- exposed_defaults: none; hold time in `URRMenuSettings`. events: none in the graph. logic_in_bp: none.
- owner_agent: agent-bp
- verified (2026-12-23): -game 1920 x 1080 and 2560 x 1080, compared with the captures of the trial (`Saved/Captures/AUR_m_1920`, `AUR_m_2560`), the three states side by side.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-saves]] — the screen that places it three times.
- [[sys-save]] — the slot states.
