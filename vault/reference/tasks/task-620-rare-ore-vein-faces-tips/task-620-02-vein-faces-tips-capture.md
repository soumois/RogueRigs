---
id: task-620-02-vein-faces-tips-capture
description: "Capture: game captures of rare ore veins after the retouch, compared with the owner before frame"
parent: task-620-rare-ore-vein-faces-tips
kind: task
status: done
---
# Rare ore vein: crystals on the faces, softer tips: capture

- goal: game captures of rare ore veins and a shard after the retouch, compared with the owner before frame
- agent: capture
- depends_on: task-620-01-vein-faces-tips-preview
- inputs: sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: In a -game run with rare ore drawn: C1 veins at different quarter turns show plain rock faces, no crystal on them and none floating, the emerald cluster on the top only; C2 vein tips barely apart from the body, nothing white, no bloom halo, crystals read deep emerald from above; C3 a shard on the floor: tips barely apart from its body, core a dimmer lighter emerald, not white, still findable; C4 one dig pops a shard and the RARE ORE counter rises as before. Sheet with the before frame sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 14, cache write 37444, cache read 141380, output 5179
- usage: turns 6, context start 8k peak 41k, resumes 1 (message x1), 1 min, units 0.09 M, USD 0.32
- runs: 1
- milestone: M2
- started: 2026-12-02T14:21:48Z
- waiting_for: none
- result: Two -game runs (Saved/Captures/t620_02_capture, t620_02_shard), sheet with the owner before frame Saved/Scratch/task-620/t620_02_sheet.png. C1 seen: veins 0, 3, 5, 8 (different quarter turns) plain faceted faces, top cluster only, nothing floating. C2 seen: tips one step from the body, no white, no bloom, deep emerald. C3 seen: shard on the floor, core a slightly lighter emerald, not white, findable on the red floor (c3_floor crop). C4 seen: rr.RareOre.Dig 4 pops a shard, RARE ORE 0/5 -> 1/5 at pickup (log 'RareOre 1/5'). Critic 9 pass, 1 fail on the before reference only. Budget ALERT (91 turns at the 620-01 close): preview loop with critic rounds, the owner retouch round on the shard core and capture relaunches (window focus pause, magnet pickups).

## Relations
- [[task-620-rare-ore-vein-faces-tips]] — parent global task.
