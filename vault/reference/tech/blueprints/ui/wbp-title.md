---
id: wbp-title
description: "WBP_Title: title screen at a launch outside the editor, menu background, ROGUE RIGS logo image, pulsing press-any-key prompt; open to change its look or layout."
parent: blueprints-ui-index
kind: doc
---
# WBP_Title

- asset_path: /Game/RogueRigs/UI/WBP_Title
- parent_class: `URRTitleScreenWidget` ([[sys-main-menu]])
- purpose: first screen of a launch outside the editor ([[main-menu]]); any key, mouse or gamepad button opens [[wbp-saves]] over it.
- components (Root CanvasPanel, direct children):

| Widget | Anchors / slot | Notes |
|---|---|---|
| BackgroundImage (Image) | (0,0)-(1,1), offsets 0 | T_MainMenuBackground |
| BottomShade (Image) | (0,0.8)-(1,1), offsets 0 | flat colour (0.01, 0.012, 0.03, 0.45) behind the prompt |
| LogoBox (ScaleBox) | (0.18,0.04)-(0.82,0.36), offsets 0 | scale to fit; holds LogoImage (Image, T_Meta_Logo 1024 x 289, HitTestInvisible), the game logo of [[meta-progression-ui-assets]] (task-594-03, replaced the TitleText "ROGUE RIGS") |
| PressKeyText (TextBlock) | point (0.5,1), align (0.5,1), offset top -110, auto size | "Press any key to continue", Roboto Bold 40, white, outline 2; opacity pulsed by C++ |

- exposed_defaults: none; pulse period and lowest opacity in `URRMenuSettings` (TitlePulsePeriod 2.4 s, TitlePulseMinOpacity 0.3).
- events: none in the graph; C++ `NativeOnKeyDown` and `NativeOnMouseButtonDown` call `OpenSaves`.
- logic_in_bp: none.
- assets: T_MainMenuBackground, T_Meta_Logo, Roboto Bold.
- owner_agent: agent-bp
- verified (task-593-04): -game, no map argument, 1920 x 1080, 1280 x 720, 1920 x 1200, 2560 x 1080 (`Saved/Captures/T593_Title_sheet.png`); log `title screen shown (WBP_Title_C)` and the level 1 layout requested in the same frame; `rr.Debug.SlateKey SpaceBar` and `Enter` opened the saves screen. Not seen: a real mouse click or gamepad button.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base and the start-up flow.
- [[main-menu]] — the design.
- [[wbp-saves]] — the screen it opens.
- [[wbp-main-menu]] — same background and title font.
- [[meta-progression-ui-assets]] — the logo.
