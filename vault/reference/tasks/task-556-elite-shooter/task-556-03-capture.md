---
id: task-556-03-capture
description: "Capture: Elite shooter -game capture"
parent: task-556-elite-shooter
kind: task
status: done
---
# Elite shooter: ground shots with a zone to leave, lobbed without line of sight: capture

- goal: Elite shooter -game capture
- agent: capture
- depends_on: task-556-02-shell-look
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md)
- expected_output: see done_when
- done_when: C1 the elite shooter is visibly bigger than a normal shooter; C2 an orange zone with a growing inner circle shows where the miner stood; C3 a lobbed shell crosses a rock wall; C4 the impact leaves the rock intact; C5 the ELITE SHOOTER bar shows at the top centre; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-556
- usage: included in the executor run of task-556
- runs: 5
- milestone: M2
- started: 2026-11-14T16:06:36Z
- waiting_for: none
- result: 5 -game launches (limit 5) plus the subtask-02 run t556_02_look. C1 seen: elite shooter on the left about 1.5x the regular shooter at the top (Saved/Captures/t556_03_lob/lb_03.png). C2 seen: orange dotted 250 uu zone where the miner stood, white disc growing to the edge, then the impact ring (Saved/Captures/t556_02_look/el_08.png, contact_sheet.png). C3 seen: log 'elite ground shot 1 ... lobbed', red shell above the rock wall between the elite and the miner (Saved/Captures/t556_03_lob4/lb_06.png); the elite itself stands behind that wall under the top HUD bar. C4 seen: zone drawn over the rock top below the miner, rock still standing after the impact (t556_03_lob4/contact_sheet.png frames lb_09..lb_15). C5 seen: ELITE SHOOTER red bar at the top centre (el_08.png). Lob placement needed a debug command rr.Elite.Place (commit of this subtask, build only); runs lob2 (elite off screen, no shot), lob3 (miner placed in rock, elite not spawned) and size (game paused by focus loss) gave nothing. Observation: the elite often holds at the top edge partly under the HUD alert bar (existing on-screen rule of the shooter).

## Relations
- [[task-556-elite-shooter]] — parent global task.
