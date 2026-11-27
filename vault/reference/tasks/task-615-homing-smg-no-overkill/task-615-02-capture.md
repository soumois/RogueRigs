---
id: task-615-02-capture
description: "Capture: One -game run checking the salvo spreads without overkill"
parent: task-615-homing-smg-no-overkill
kind: task
status: done
---
# Homing SMG: no overkill, no bullet on a robot its bullets already kill: capture

- goal: One -game run checking the salvo spreads without overkill
- agent: capture
- depends_on: task-615-01-no-overkill
- inputs: homing-smg (vault/reference/gdd/weapons/homing-smg.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 on a salvo against weak robots, no bullet leaves for a robot already doomed (log of bullet targets with committed damage and health); C2 a salvo ends early when every target is doomed; C3 the lock rings and homing look unchanged on a frame. Result sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-615
- usage: included in the executor run of task-615
- runs: 1
- milestone: M2
- started: 2026-11-27T18:04:56Z
- waiting_for: none
- result: One -game run (Saved/Captures/task615-02-smg, L_ArenaM1, 2 chasers 30 HP, SMG 12 dmg, log LogRRHomingSmg Verbose). C1 seen (run.log L1838-1858): each bullet logs committed + its damage vs health; robot 31 got shots 0,2,4 and robot 30 shots 1,3,5 (3 each instead of 8/7 round-robin); shot 6 skips both slots as doomed. C2 seen: 'salvo ends early after 6 of its bullets, every target doomed'. C3 seen on contact_sheet.png: teal lock rings under both robots, green homing bullets, 12 damage numbers, look as task-600. 1 launch, 5 of 6 shots written (one missing, not needed). Owner settings restored: 1920x1080, bPauseOnFocusLoss=True.

## Relations
- [[task-615-homing-smg-no-overkill]] — parent global task.
