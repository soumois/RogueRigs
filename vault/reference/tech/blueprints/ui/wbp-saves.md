---
id: wbp-saves
description: "WBP_Saves: saves screen over the blurred title, SAVES title and three WBP_SaveCard slots; open to change its layout or wiring."
parent: blueprints-ui-index
kind: doc
---
# WBP_Saves

- asset_path: /Game/RogueRigs/UI/WBP_Saves
- parent_class: `URRSavesScreenWidget` ([[sys-main-menu]])
- purpose: the saves screen of [[main-menu]], opened by [[wbp-title]]; a card or Create Save loads or creates the slot and opens [[wbp-main-menu]]; Escape returns to the title.
- components (Root CanvasPanel, direct children):

| Widget | Anchors / slot | Notes |
|---|---|---|
| Blur (BackgroundBlur) | (0,0)-(1,1), offsets 0 | BlurStrength 12, blurs the title under it |
| Veil (Image) | (0,0)-(1,1), offsets 0 | flat (0.005, 0.006, 0.015, 0.6) |
| TitlePlate (Border) | point (0.5,0.11), align (0.5,0.5), auto size | T_Meta_HeaderPlate Box (margins 0.08 / 0), padding 80/6/80/10; holds TitleText "SAVES", Roboto Bold 80, white, outline 3 (task-594-03) |
| TitleBarL / TitleBarR ([[wbp-ui-bolted-bar]] H) | point (0.5,0.11), offsets -235 / +235, 330 x 34, align (1,0.5) / (0,0.5) | side bars of the title plate |
| Separator1 / Separator2 (Image) | x 0.355 / 0.645, y 0.22 to 0.92, 2 wide | flat (0.75, 0.5, 0.25, 0.45), between the cards |
| Card1, Card2, Card3 ([[wbp-save-card]]) | (0.1,0.2)-(0.32,0.86), (0.39,0.2)-(0.61,0.86), (0.68,0.2)-(0.9,0.86), offsets 0 | instance property SlotIndex 1, 2, 3 |

- exposed_defaults: none; class path, z orders (title 0, saves 10, modal 20) and the trash hold time in `URRMenuSettings`.
- events: none in the graph; C++ binds the cards and handles Escape (`NativeOnKeyDown`).
- logic_in_bp: none.
- assets: T_Meta_HeaderPlate ([[meta-progression-ui-assets]]).
- owner_agent: agent-bp
- verified (task-594-03): -game 1920 x 1080, 1280 x 720, 1920 x 1200, 2560 x 1080, `Saved/Captures/T594_Saves_sheet.png` (title with the logo, saves with card 2 used and the trash bar at 55 %).
- verified (task-593-05): -game 1920 x 1080, `Saved/Captures/T593_Flow4/contact_sheet.png` (used card 2 between Create Save cards 1 and 3, trash bar forced to 55 %, delete modal) and `T593_Flow2` (Escape back to the title, Enter reopens, delete then three Create Save). `rr.Menu.Saves choose 2` logged `slot 2 loaded, opening the main menu`. Not seen: a real mouse hold of the trash (the bar was forced by `rr.Menu.Saves hold`).

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base and start-up flow.
- [[wbp-save-card]] — its three cards.
- [[wbp-delete-save]] — the modal a held trash opens.
- [[wbp-title]] — the screen under it.
- [[meta-progression-ui-assets]] — its textures.
