---
id: task-594-05-upgrades-screen-look
description: "Bp: Apply the validated look and the 12 icons to the Upgrades screen."
parent: task-594-meta-progression-look
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look: bp

- goal: Apply the validated look and the 12 icons to the Upgrades screen.
- agent: bp
- depends_on: task-594-04-delete-modal-look
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: Upgrades screen matches the mockup with the kept icons; temporary icons removed with their note; behaviour unchanged; doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-594
- usage: included in the executor run of task-594
- runs: 1
- milestone: M2
- started: 2026-11-24T17:45:59Z
- waiting_for: none
- result: Upgrades: title on the header plate, Riftstone balance and cost icons T_Meta_Icon_Riftstone, detail panel T_Meta_PanelFrame with a header plate; tiles on T_Meta_TileFrame, icons 76, names 18, teal selection, gold MaxedFrame (C++ optional binding 144c070a); MetaUpgrades.csv Icon column on the 11 T_Meta_Icon_* (Starting Duskite keeps T_Icon_Ore). Checked -game at the four resolutions (Saved/Captures/T594_Upgrades_sheet.png). Temporary icons no longer used by this screen; the stat icons stay for the in-run screens. Behaviour unchanged. Docs wbp-upgrades, wbp-upgrade-tile updated (7d0cce1a). Budget ALERT: global over the standard budget, cause: one executor run carries the preview resume, 9 art generations and a texture-corner rendering investigation (8 extra captures).

## Relations
- [[task-594-meta-progression-look]] — parent global task.
