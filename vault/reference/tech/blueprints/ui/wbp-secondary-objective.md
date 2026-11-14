---
id: wbp-secondary-objective
description: "WBP_SecondaryObjective, HUD panel: ARMORED CRATES 1/3 counter on a riveted plate top right and the completion banner; open for tree and anchors."
parent: blueprints-ui-index
kind: doc
---
# WBP_SecondaryObjective

- asset_path: /Game/RogueRigs/UI/WBP_SecondaryObjective
- parent_class: URRSecondaryObjectiveWidget (/Script/RogueRigs.RRSecondaryObjectiveWidget, task-557-03), a URRHUDPanelWidget ([[sys-hud-events]]); made by duplicating WBP_EliteHealthBar, reparenting and rebuilding the tree (task-557-04).
- purpose: the level's secondary objective counter and its completion banner ([[sys-objectives-secondary]]); a sub-widget of [[wbp-hud]] (variable SecondaryObjective, anchors 0,0 to 1,1, zero offsets, z 7, HitTestInvisible).
- components: CanvasPanel Root > CounterPanel (CanvasPanel, variable) > CounterPlate (Image, HitTestInvisible, brush T_HUD_AlertFrame as Box, image size 512 x 66, margins 0.07 / 0.3 / 0.074 / 0.289), CounterText (TextBlock, variable, designer text "ARMORED CRATES 0/3", Roboto Bold 18, white, outline 2 black, centred, auto size); BannerPanel (CanvasPanel, variable, Collapsed at design) > BannerPlate (Image, same Box brush), BannerText (TextBlock, variable, "ARMORED CRATES COMPLETE  +3 LUCK", Roboto Bold 22, gold linear 1 / 0.72 / 0.15 as the level-up text, outline 2 black, centred, auto size).
- layout (per [[umg-layout]]; slate units, reference 1920 x 1080):

| Widget | Parent | Anchors min / max | Alignment | Offsets | Size | Z |
|---|---|---|---|---|---|---|
| CounterPanel | Root | 1,0 / 1,0 | 1,0 | -24, 20 | 400 x 92 | 0 |
| CounterPlate | CounterPanel | 0,0 / 1,1 | 0,0 | 0 | fills the panel | 0 |
| CounterText | CounterPanel | 0.5,0.5 / 0.5,0.5 | 0.5,0.5 | 0, 0 | auto size | 1 |
| BannerPanel | Root | 0.5,0.26 / 0.5,0.26 | 0.5,0.5 | 0, 0 | 640 x 104 | 2 |
| BannerPlate | BannerPanel | 0,0 / 1,1 | 0,0 | 0 | fills the panel | 0 |
| BannerText | BannerPanel | 0.5,0.5 / 0.5,0.5 | 0.5,0.5 | 0, 0 | auto size | 1 |

- exposed_defaults: BannerSeconds 4 (C++ default).
- events: no graph. The C++ parent binds the world's URRSecondaryObjectiveSubsystem at construct: CounterText = the counter text, CounterPanel collapsed when the level has no secondary objective; at completion BannerText = the banner text and BannerPanel visible for BannerSeconds. Optional hooks OnCounterShown and OnBannerShown are not implemented.
- logic_in_bp: none.
- assets: T_HUD_AlertFrame (/Game/RogueRigs/UI/HUD, shared with [[wbp-alert-objectives]] and [[wbp-elite-health-bar]]).
- owner_agent: agent-bp
- verified: task-557-04: compiled, saved; -game on L_ArenaM1 at 1920 x 1080 with rr.Crate.Goto / rr.Crate.Blast: counter 0/3, 1/3, 2/3, 3/3 in the top right plate and the gold banner under the alert bar (Saved/Captures/t557_crate2). First try with 22 / 28 pt text overflowed the plate (Saved/Captures/t557_crate/hud_crop-b.png): text sizes lowered, plates enlarged. Other resolutions: [[task-557-armored-crates]] capture subtask.

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-hud]] — places it as a child instance.
- [[sys-objectives-secondary]] — the subsystem and the panel class.
- [[sys-hud-events]] — the panel base class.
- [[umg-layout]] — the layout rule its anchors table follows.
