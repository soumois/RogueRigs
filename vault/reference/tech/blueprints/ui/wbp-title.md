---
id: wbp-title
description: "WBP_Title: title screen at a launch outside the editor, menu background, ROGUE RIGS logo at the left, pulsing press-any-key prompt."
parent: blueprints-ui-index
kind: doc
---
# WBP_Title

- asset_path: /Game/RogueRigs/UI/WBP_Title
- parent_class: `URRTitleScreenWidget` ([[sys-main-menu]])
- purpose: first screen of a launch outside the editor ([[main-menu]]); any key, mouse or gamepad button opens [[wbp-saves]] over it.
- origin: WBP_Title of the single-agent trial (copy RogueRigs-simple, 459d642), reparented; replaces the layout of tasks 593 and 594. Its text title is the logo image here.
- components (Root CanvasPanel):

| Widget | Anchors / slot | Notes |
|---|---|---|
| BackgroundImage (Image) | (0,0)-(1,1) | T_MainMenuBackground |
| Texts (CanvasPanel) | (0,0)-(1,1) | holds the two below; hidden by C++ under the saves screen |
| LogoImage (Image) | point (0,0.42), align (0,0.5), left 120, 900 x 254 | T_Meta_Logo |
| PromptText (TextBlock) | point (0.5,0.9), align (0.5,0.5), auto size | "Press any key to continue", Roboto Bold 32; opacity pulsed by C++ |

- exposed_defaults: none; pulse period and lowest opacity in `URRMenuSettings`.
- events: none in the graph. logic_in_bp: none.
- assets: T_MainMenuBackground, T_Meta_Logo ([[meta-progression-ui-assets]]), Roboto Bold.
- owner_agent: agent-bp
- verified (2026-12-23): -game 1920 x 1080 and 2560 x 1080, compared with the captures of the trial (`Saved/Captures/AUR_m_1920`, `AUR_m_2560`); SpaceBar opened the saves screen. Not seen: a real gamepad button.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-main-menu]] — C++ base and the start-up flow.
- [[main-menu]] — the design.
- [[wbp-saves]] — the screen it opens.
- [[wbp-main-menu]] — same background and title font.
- [[meta-progression-ui-assets]] — the logo.
