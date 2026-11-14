---
id: task-555-04-capture
description: "Capture: Level 2 -game capture of the elite fight"
parent: task-555-elite-heavy
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4: capture

- goal: Level 2 -game capture of the elite fight
- agent: capture
- depends_on: task-555-03-heavy-look
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: C1 on level 2 no console arrives and the letter E sits at 80 % of the alert bar; C2 the elite heavy is visibly bigger than a normal heavy, eyes and stripes lit; C3 the alert bar stays still while it lives; C4 the ELITE HEAVY bar shows at the top centre at 1920x1080, 1280x720, 1920x1200 and 2560x1080 without clipping; C5 the open chest and the purple or yellow cards appear at its death; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-555
- usage: included in the executor run of task-555
- runs: 5
- milestone: M2
- started: 2026-11-14T15:29:26Z
- waiting_for: none
- result: Done. Level 2 reached by New Run + rr.Run.NextLevel (no force cheat), rr.Cheat.AlertSpeed 12, cards picked by rr.Cheat.ChooseUpgrade until the elite died, rr.Elite.Health to end the fight. C1 seen: E at 0.8, no C, bar past 0.4 with no console and no locator (Saved/Captures/t555_04_level2/c1_start_00.png, c1_mid_00.png). C2 seen: elite clearly bigger than a regular heavy beside it, eye plate and yellow stripes lit (Saved/Captures/t555_04_level2c/c2_elite_01.png); after the first level-2 run the stripes did not stand out under the player light, one correction StripeGlow 3 -> 8 (99c1520e), seen lit in level2c. C3 seen: bar still at 0.8 from the arrival through the fight (t555_04_level2/c3_arrived_00.png, c3_paused_00.png, t555_04_level2b/c2_elite_00..02.png). C4 seen at 1920x1080, 1280x720, 1920x1200, 2560x1080 without clipping, from the -game run of subtask 02 on L_ArenaM1 with rr.Elite.Force 1 (same widget; Saved/Captures/t555_02_bar/top.png), and at 1920x1080 on level 2. C5 seen: bar empties then goes at death, the chest opens with Duskite flying, then a 3-card screen purple, yellow, purple (Saved/Captures/t555_04_level2e/sheet.png, c5_03.png, c5_07.png). 5 level-2 launches (limit 5): runs 1 to 4 lost frames to level-up screens and to the elite surviving at low health far from the auto-aim. Note: the auto-aim prefers near robots, so a far elite can stay alive a while; not a defect of this task.

## Relations
- [[task-555-elite-heavy]] — parent global task.
