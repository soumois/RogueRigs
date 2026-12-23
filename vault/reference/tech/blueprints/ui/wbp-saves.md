---
id: wbp-saves
description: "WBP_Saves: saves screen over the blurred title or main menu, three slot cards, Back, and the delete confirmation dialog."
parent: blueprints-ui-index
kind: doc
---
# WBP_Saves

- asset_path: /Game/RogueRigs/UI/WBP_Saves
- parent_class: `URRSavesScreenWidget` ([[sys-main-menu]])
- purpose: the saves screen of [[main-menu]], opened by [[wbp-title]] or the Saves button of [[wbp-main-menu]].
- origin: WBP_SaveSlots of the single-agent trial (copy RogueRigs-simple, 459d642), reparented; replaces the layout of tasks 593 and 594.
- components (Root CanvasPanel):

| Widget | Anchors | Notes |
|---|---|---|
| Blur, Dim | (0,0)-(1,1) | background blur, dark tint |
| TitleBarL, TitleBarR, Title | point (0.5,0.11) | "SAVES" 60, bars at -/+230 |
| SlotsRow (HorizontalBox) | point (0.5,0.515), auto size | Slot1..3 ([[wbp-save-card]]); C++ numbers them in child order |
| BackButton | point (0.5,0.915) | 360 x 88 |
| ConfirmDialog (CanvasPanel) | (0,0)-(1,1) | ConfirmDim (full), ConfirmFrame (0.3,0.32)-(0.7,0.68), ConfirmQuestion y 0.42, ConfirmWarning y 0.49, ConfirmDeleteButton (0.415,0.592), ConfirmCancelButton (0.585,0.592), 320 x 84 |

- Pieces of [[ui-shared-pieces]]: plate, frame and title bars.
- exposed_defaults: none. events: none in the graph. logic_in_bp: none.
- owner_agent: agent-bp
- verified (2026-12-23): -game 1920 x 1080 and 2560 x 1080, compared with the captures of the trial (`Saved/Captures/AUR_m_1920`, `AUR_m_2560`): hold half way, dialog, delete of a damaged slot, load, opened again from the main menu.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base and the start-up flow.
- [[sys-save]] — the slots it lists.
- [[wbp-save-card]] — its three cards.
- [[wbp-title]] — the screen under it at start-up.
- [[wbp-main-menu]] — the menu its Saves button opens it from.
