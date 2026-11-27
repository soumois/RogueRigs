---
id: task-613-02-capture
description: "Capture: One -game capture of the auto grenade and its HUD slot"
parent: task-613-grenade-auto-weapon
kind: task
status: done
---
# Grenade becomes an auto weapon: 50 damage, 1 grenade, reload 2.5 s: capture

- goal: One -game capture of the auto grenade and its HUD slot
- agent: capture
- depends_on: task-613-01-auto-throw
- inputs: grenade (vault/reference/gdd/weapons/grenade.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 the grenade is thrown with no click toward the aim and explodes on robots; C2 about 2.5 s between two throws (log or frames); C3 its HUD slot shows it as an auto weapon with no charge counter; C4 the left and right click slots do not show the grenade. Sheet compared with the look before and sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-613
- usage: included in the executor run of task-613
- runs: 1
- milestone: M2
- started: 2026-11-27T17:45:28Z
- waiting_for: none
- result: One -game capture Saved/Captures/Grenade613 (1 launch, no click command): C1 seen, grenade thrown with no click toward the cursor aim, explodes on the chasers there (ga_04..07, gb_00 ring; log: BP_ChaserV2_C_30 died, instigator BP_Grenade_C_0); C2 seen in log, throws at 17:46:15.740, 18.236, 20.739 at slomo 1 = 2.50 s apart; C3 seen, slot 2 shows the grenade with one reload bar (red while reloading) like the rifle, no charge segments (hud_compare.png vs Grenade606slow); C4 seen, no slot shows click charges. Sheets compare.png and hud_compare.png. GameUserSettings back to 1920x1080 and pause-on-focus-loss on (checked).

## Relations
- [[task-613-grenade-auto-weapon]] — parent global task.
