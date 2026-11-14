---
id: task-555-02-health-bar
description: "Bp: Elite health bar widget at the top centre of the HUD"
parent: task-555-elite-heavy
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4: bp

- goal: Elite health bar widget at the top centre of the HUD
- agent: bp
- depends_on: task-555-01-elite-core
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md), xp-level-up (vault/reference/gdd/run/xp-level-up.md)
- expected_output: see done_when
- done_when: A5 holds in a -game run; widget doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-555
- usage: included in the executor run of task-555
- runs: 1
- milestone: M2
- started: 2026-11-14T15:16:40Z
- waiting_for: none
- result: Done (8aca02f1). New WBP_EliteHealthBar (parent URREliteHealthBarWidget, no graph): EliteBlock anchored top centre at y 160, 468 x 60, T_HUD_AlertFrame riveted frame, red ProgressBar in its window, ELITE HEAVY name above; placed in WBP_HUD (z 7, full-screen slot); the C++ parent shows it while the elite lives and collapses it otherwise. WBP_AlertObjectives: AlertIconElite letter E (red 1/0.2/0.15) placed by the Elite case of ShowAlertIcons, collapsed in CollapseAlertIcons. WBP_MinimapLocator: Elite target wired to the console branch (teal arrow and distance). A5 seen in -game (rr.Elite.Force 1, rr.Elite.Skip, rr.Elite.Health 0.6): bar at the top centre in the frame, name, 60 % fill, no clipping at 1920x1080, 1280x720, 1920x1200, 2560x1080 (Saved/Captures/t555_02_bar/top.png); E at 0.8 and no C, bar paused at 0.8 (Saved/Captures/t555_02_letter/top.png). Bar removal at death is checked in the capture subtask. Doc nodes: wbp-elite-health-bar (new), wbp-hud, wbp-alert-objectives, wbp-minimap-locator, blueprints-ui-index. Note: ShowAlertIcons holds an older unreachable duplicate loop, left as is. Cost over the standard budget already at subtask 01 (large reads of the run flow, enemy, chest and HUD code for a new system).

## Relations
- [[task-555-elite-heavy]] — parent global task.
