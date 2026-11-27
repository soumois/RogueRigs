---
id: task-598-05-capture
description: "Capture: -game capture of the grenade in play."
parent: task-598-grenade
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius: capture

- goal: -game capture of the grenade in play.
- agent: capture
- depends_on: task-598-04-icon-in-game
- inputs: agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: C1 a grenade in flight on its arc; C2 the explosion at the aimed spot sized to Radius; C3 robots inside hit (damage numbers), blocks intact; C4 the icon in its HUD slot.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-598
- usage: included in the executor run of task-598
- runs: 1
- milestone: M2
- started: 2026-11-27T13:58:55Z
- waiting_for: none
- result: Capture Saved/Captures/Grenade05 (1 launch, L_ArenaM1 1600x900, BP_Grenade added, aim fixed up-screen, 3 chasers at 760 uu, one UseClick). C1 seen: grenade (teal sphere) in flight midway between miner and aimed spot (gr_00); from the top-down camera the arc height reads only as travel, the parabola itself is covered by RogueRigs.Weapons grenade tests. C2 seen: cartoon explosion ring then burst at the aimed spot (gr_01, ex_00). C3 seen: damage number 60 on the robot inside, robot debris; no block near the blast, block safety covered by the automation test. C4 seen: grenade icon in HUD slot 2 with its 3-charge bar recharging (zoom_hud.png). Card icon covered by RogueRigs.Upgrades.WeaponCards (level-up screen not capturable after a pick).

## Relations
- [[task-598-grenade]] — parent global task.
