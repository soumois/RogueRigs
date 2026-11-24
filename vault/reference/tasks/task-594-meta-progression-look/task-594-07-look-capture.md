---
id: task-594-07-look-capture
description: "Capture: Visual check against the validated mockups, sent to the owner."
parent: task-594-meta-progression-look
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look: capture

- goal: Visual check against the validated mockups, sent to the owner.
- agent: capture
- depends_on: task-594-06-riftstone-look
- inputs: umg-layout (vault/reference/tech/conventions/umg-layout.md), agent-capture (vault/reference/agents/agent-capture.md)
- expected_output: see done_when
- done_when: Frames at the four umg-layout resolutions, checklist: C1 title with the logo; C2 saves screen with a used card and a Create Save button as in the mockup; C3 trash held with its bar; C4 delete modal; C5 upgrades screen with the 12 icons and the panel; C6 a Riftstone deposit and pickup beside Duskite in a level, and the HUD icon; nothing clipped at any resolution.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-594
- usage: included in the executor run of task-594
- runs: 1
- milestone: M2
- started: 2026-11-24T18:43:56Z
- waiting_for: none
- result: 4 launches (-game, no map, 1920x1080, 1280x720, 1920x1200, 2560x1080), sheets Saved/Captures/T594_Final_C1..C8.png. C1 title with the logo: seen at the 4 resolutions (also T594_Saves_sheet). C2 used card 2 and Create Save on 1 and 3: seen. C3 trash held, teal bar at 55 %: seen. C4 delete modal: seen (T594_Modal_sheet, final assets). C5 upgrades with 12 icons and the panel, Luck maxed gold, Damage selected teal: seen; at 1920x1200 the description wraps on 2 lines close above the value line, not clipped. C6 Riftstone deposit and chunks beside Duskite, HUD icon: seen at the 4 resolutions for deposit and HUD (C7 sheet), chunks beside Duskite chunks at 1920x1080 only (T594_L_pick/l1_00.png). Nothing clipped. Ambiguous: none.

## Relations
- [[task-594-meta-progression-look]] — parent global task.
