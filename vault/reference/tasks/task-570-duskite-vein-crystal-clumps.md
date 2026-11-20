---
id: task-570-duskite-vein-crystal-clumps
description: "Global task: The crystals on a Duskite vein read as irregular clumps instead of an even row; layout unchanged by default."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Duskite veins: crystal clumps, not a row

- request: Owner 2026-11-20, verbatim: "Images de cristaux (capture jointe) : éviter les lignes de cristaux, il faut des paquets plutôt qu'une belle ligne." The capture shows an even row of pink crystal formations along a vein on a violet wall top.
- goal: A Duskite vein reads as clumps of crystals, not a neat line.
- acceptance: A1 seen at game camera, the crystals of a vein form irregular clumps of different sizes with uneven gaps, no even row of one formation per deposit; A2 each deposit stays one readable entity that the miner can tell is mineable; A3 vein layout, deposit count, mining and pulse desync unchanged (default of Q1); A4 the 3 formation variants per ore type remain.
- gdd_check: Read ore-blocks (veins of 2 x 2 deposits in a row, task-552; one crystal formation per deposit, at least 3 variants, task-234). Two readings: look only (rules versus rendering: rule stays) or vein layout as blobs. Asked in Q1, default look only (edit to ore-blocks). Look not decided: preview gate.
- verification_level: standard
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-570-01-preview
- started: open
- waiting_for: owner answer on Q1
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Les « paquets » : (a) visuel seulement : les cristaux d'une veine se regroupent en amas irréguliers (tailles et écarts variés), la veine reste une bande de dépôts 2 x 2 ; (b) disposition : les veines deviennent des amas de dépôts (blobs) au lieu de bandes. Défaut : (a).

## Subtasks
1. task-570-01-preview (vault/reference/tasks/task-570-duskite-vein-crystal-clumps/task-570-01-preview.md) — cpp: one vein in game with clumped crystals, one capture, owner go
2. task-570-02-build (vault/reference/tasks/task-570-duskite-vein-crystal-clumps/task-570-02-build.md) — cpp: clumped crystals on every vein
3. task-570-03-capture (vault/reference/tasks/task-570-duskite-vein-crystal-clumps/task-570-03-capture.md) — capture: check the veins in game
4. task-570-04-doc (vault/reference/tasks/task-570-duskite-vein-crystal-clumps/task-570-04-doc.md) — doc: sys-grid-deposits crystal placement

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-570-01-preview]] — step 1, cpp.
- [[task-570-02-build]] — step 2, cpp.
- [[task-570-03-capture]] — step 3, capture.
- [[task-570-04-doc]] — step 4, doc.
