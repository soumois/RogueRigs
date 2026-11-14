---
id: wbp-elite-health-bar
description: "WBP_EliteHealthBar, HUD panel: red ELITE HEAVY health bar at the top centre in the riveted frame while an elite lives; open for tree and anchors."
parent: blueprints-ui-index
kind: doc
---
# WBP_EliteHealthBar

- asset_path: /Game/RogueRigs/UI/WBP_EliteHealthBar
- parent_class: URREliteHealthBarWidget (/Script/RogueRigs.RREliteHealthBarWidget, task-555-01), a URRHUDPanelWidget ([[sys-hud-events]])
- purpose: shows the name and health of the living elite (objective-variants, task-555) at the top centre, under the alert bar; a sub-widget of [[wbp-hud]] (variable EliteHealthBar, anchors 0,0 to 1,1, zero offsets, z 7, HitTestInvisible).
- components: CanvasPanel Root > EliteBlock (CanvasPanel) > EliteHealthBar (ProgressBar, variable, fill red linear 0.9/0.05/0.03, background tint 0.012/0.016/0.018 = the dark track of the alert bar), EliteFrame (Image, variable, HitTestInvisible, brush T_HUD_AlertFrame 1024 x 131, the riveted alert frame), EliteNameText (TextBlock, variable, HitTestInvisible, designer text "ELITE HEAVY", Roboto Bold 22, white, outline 2 black, centred).
- layout (per [[umg-layout]]; slate units, reference 1920 x 1080):

| Widget | Parent | Anchors min / max | Alignment | Offsets | Size | Z |
|---|---|---|---|---|---|---|
| EliteBlock | Root | 0.5,0 / 0.5,0 | 0.5,0 | 0, 160 | 468 x 60 fixed (frame sprite at 0.457) | 0 |
| EliteHealthBar | EliteBlock | 0.0699,0.3 / 0.9258,0.711 (the frame window, as the horde gauge) | 0,0 | 0 | from anchors | 0 |
| EliteFrame | EliteBlock | 0,0 / 1,1 | 0,0 | 0 | fills the block | 1 |
| EliteNameText | EliteBlock | 0.5,0 / 0.5,0 | 0.5,1 | 0, 6 | auto size | 2 |

- exposed_defaults: none.
- events: no graph. The C++ parent binds OnEliteChanged and OnEliteHealthChanged of the run flow in its native BindToRunFlow (do not override BindToRunFlow in this Blueprint): it shows the panel (SelfHitTestInvisible) with the kind name and percent = health / max health while an elite lives, and collapses it otherwise ([[sys-objectives-console-chest]] for the elite system).
- logic_in_bp: none.
- assets: T_HUD_AlertFrame (/Game/RogueRigs/UI/HUD, shared with [[wbp-alert-objectives]]).
- owner_agent: agent-bp
- verified: task-555-02: compiled, saved; -game on L_ArenaM1 with rr.Elite.Force 1, rr.Elite.Skip, rr.Elite.Health 0.6: name and 60 % red bar in the frame under the alert bar, no clipping at 1920 x 1080, 1280 x 720, 1920 x 1200 and 2560 x 1080 (Saved/Captures/t555_02_bar/top.png).

## Relations
- [[blueprints-ui-index]] — parent index.
- [[wbp-hud]] — places it as a child instance.
- [[sys-hud-events]] — the panel base class and its binding hooks.
- [[wbp-alert-objectives]] — the alert bar above it and the shared frame sprite.
- [[umg-layout]] — the layout rule its anchors table follows.
