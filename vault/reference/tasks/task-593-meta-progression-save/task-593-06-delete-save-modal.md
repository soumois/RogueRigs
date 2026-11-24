---
id: task-593-06-delete-save-modal
description: "Bp: Delete confirmation modal with the Q10 texts, "Delete save data" and "Cancel"."
parent: task-593-meta-progression-save
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen: bp

- goal: Delete confirmation modal with the Q10 texts, "Delete save data" and "Cancel".
- agent: bp
- depends_on: task-593-05-saves-screen
- inputs: main-menu (vault/reference/gdd/run/main-menu.md), umg-layout (vault/reference/tech/conventions/umg-layout.md), Saved/Planner/refs-task-593/3.webp
- expected_output: see done_when
- done_when: The modal part of A4 holds: texts as in main-menu, focus and Escape on Cancel, Delete empties the slot and the card shows Create Save; the widget doc node is written.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-593
- usage: included in the executor run of task-593
- runs: 1
- milestone: M2
- started: 2026-11-24T16:13:52Z
- waiting_for: none
- result: WBP_DeleteSave on URRDeleteSaveModalWidget: 'Delete save slot?', trash icon, 'Are you sure you want to delete this save?', 'This action is irreversible!', Delete save data / Cancel plates; focus on Cancel, Escape = Cancel (rr.Debug.SlateKey Escape logged cancelled), Delete removes the slot file and the card shows Create Save, still empty after a relaunch (T593_Flow2/gf_00.png, T593_Flow4/ic_00.png). Doc wbp-delete-save. Budget overrun: see 04.

## Relations
- [[task-593-meta-progression-save]] — parent global task.
