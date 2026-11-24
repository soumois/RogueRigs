---
id: wbp-run-lost
description: "WBP_RunLost, the run-lost screen (death or missed shuttle): anchors table for owner retouches, appearance graph with skip, Retry and Main Menu."
parent: blueprints-ui-index
kind: doc
---
# WBP_RunLost

- asset_path: /Game/RogueRigs/UI/WBP_RunLost (task-484-04, commit 0ec081cd)
- parent_class: URRRunLostWidget (/Script/RogueRigs.RRRunLostWidget, [[sys-run-lost]])
- purpose: the screen of [[death-screen]]; created by [[bp-rr-player-controller]] (RunLostWidgetClass, Z 45) on OnRunLost, game paused, HUD hidden. Duplicated from [[wbp-pause-menu]] and reparented; layout from the validated mockup of [[art-prompts-death-screen-mockup]] (1672x941). Every top-level widget is a direct child of Root (CanvasPanel); anchors are fractions; sizes in slate units.
- components (textures reused: T_Shop_TitleBar, T_LevelEnd_Frame, T_Shop_ButtonContinue; no new sprite):

| Widget | Anchors | Notes |
|---|---|---|
| Backdrop (Border) | (0,0)-(1,1) | black alpha 0.75 |
| TitleBarL / TitleBarR (Image) | point (0.5,0.202), align (1,0.5) / (0,0.5) | 210 x 29; X set at show to -/+ (title width / 2 + 24); R mirrored |
| Title | point (0.5,0.202), align (0.5,0.5) | auto size, Roboto Bold 60, outline 3, rust red (0.6,0.055,0.035) |
| Subtitle | point (0.5,0.278), align (0.5,0.5) | auto size, 24, outline 2, grey 0.85 |
| SubLineL / SubLineR (Image) | point (0.5,0.278), align (1,0.5) / (0,0.5) | 130 x 2, grey alpha 0.6; X set at show to -/+ (subtitle width / 2 + 16) |
| RecapBlock (CanvasPanel) | (0.25,0.343)-(0.749,0.667) | holds the widgets below, anchors relative to it |
| Frame (Border) | (0,0)-(1,1) | T_LevelEnd_Frame Box, margins L/R 0.0955, T/B 0.1878 |
| RowLine1 / RowLine2 | (0.095,0.384)-(0.907,0.384) / y 0.616 | height 2 |
| LevelLabel, RobotsLabel, DuskiteLabel | point (0.126, 0.266 / 0.505 / 0.738), align (0,0.5) | 30, outline 2: "Level reached", "Robots destroyed", "Duskite lost" |
| LevelValue, RobotsValue, DuskiteValue | point (0.874, same y), align (1,0.5) | 30, right |
| RetryButton | point (0.367,0.765), align (0.5,0.5) | 440 x 108, T_Shop_ButtonContinue as in WBP_PauseMenu; RetryText "Retry" 30 |
| MainMenuButton | point (0.634,0.765), align (0.5,0.5) | same; MainMenuText "Main Menu" 30 |
| SkipButton | (0,0)-(1,1) | invisible (NoDrawType, alpha 0), not focusable, on top during the appearance; shown, clicked and collapsed by [[sys-screen-entrance]] |

- exposed_defaults: none on the widget. Variables Elapsed (float), Animating (bool): unused leftovers since task-547.
- events: OnRunLostShown(NewRecap): sets Title, Subtitle and the three values from the recap texts, ForceLayoutPrepass, places the rails and lines from the desired widths; the C++ base then starts the appearance. Construct: SetShouldPerformFullTickWhenPaused(true) on the owning controller. Retry and Main Menu clicks are bound by the C++ base. OnSkipAppearanceRequested not implemented.
- functions: none. The appearance (values of [[death-screen]] Appearance) is the shared C++ [[sys-screen-entrance]] since task-547 (923df28a): the Tick event, the ApplyAppearance function, OnClicked(SkipButton) and the OnSkipAppearanceRequested graph were removed; frames identical before and after (Saved/Captures/t547_rl_before, t547_rl_after).
- logic_in_bp: display only.
- assets: the textures above; font Roboto Bold.
- verified (task-484-04 to 06): compiled with warnings as errors, saved; -game death and missed shuttle at 1920x1080, 1280x720, 1920x1200, 2560x1080 (Saved/Captures/rl06_owner); no script error. Not verified on screen: non-zero recap values, gamepad confirm, skip by key.
- owner_agent: agent-bp
- button_hover (task-485-03, ca37b1da): RetryButton and MainMenuButton attached in URRRunLostWidget::NativeOnInitialized (same runtime brush swap as [[wbp-pause-menu]]); SkipButton not attached; the appearance (button opacity) is unchanged. Asset unchanged. Verified: -game at the four resolutions (Saved/Captures/task485_a1080/rl_crop.png, task485_resA/sheet_rl.png, task485_rl1200). See [[sys-button-hover]]; values of [[ui-button-hover]] (scale 1.05, about +25 %, 0.1 s real time).

- riftstone (task-593-08): `RiftstoneKeptText` (TextBlock, point (0.5,0.692), align (0.5,0.5), auto size, Roboto Bold 28, amber (1, 0.66, 0.16), outline 2) between the recap block and the buttons; C++ `URRRunLostWidget::ShowRunLost` writes "Riftstone kept: N (80 %)" from `FRRRunLostRecap::RiftstoneKept` before OnRunLostShown. Not in the entrance groups (it shows at once). Verified -game 1920 x 1080 after a death with 4 in stock: "Riftstone kept: 3 (80 %)" (`Saved/Captures/T593_Hud2/rc_00.png`).
## Relations
- [[blueprints-ui-index]] — parent index.
- [[sys-run-lost]] — the C++ base, recap and actions.
- [[bp-rr-player-controller]] — creates it through RunLostWidgetClass.
- [[death-screen]] — the design.
- [[art-prompts-death-screen-mockup]] — the validated mockup and element mapping.
- [[sys-button-hover]] — shared mouse hover of its buttons.
- [[sys-screen-entrance]] — the shared appearance that drives it.
