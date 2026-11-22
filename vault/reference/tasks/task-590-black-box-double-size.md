---
id: task-590-black-box-double-size
description: "Global task: black box secondary objective shown and colliding at twice its size, placement reserving the larger footprint."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Black box twice as big

- request: Owner 2026-11-22, after a run on the Shipping package built from master that day, video C:\Users\soumo\Videos\2026-11-22 04-57-39.mp4, verbatim: "Voilà, la vidéo de ma dernière run, voici les modifications :
* Il faut que le degré d'aide pour le aim assist change en fonction de la distance ( on aide plus de loin que de prés , c'est léger par contre ).
* Le AIM assist ne doit pas bouger le AIM Laser, c'est trop visible, il faut modifier l'angle des balles
* Les barils et les objectives à détruire doivent faire partie de ce qui le aim assist cible )
* La size de la black box doit être doublé.
* 2:21 à 2:24, j'essaye de miner la roche dérriere moi en reculant, mais je reste coincé" This global covers the fourth point (black box size doubled). The relay saw it as a réglage; planned here because the footprint is a choice (Q4).
- goal: The black box reads twice as big in game, and its collision and placement follow its new size.
- acceptance: A1 the black box is shown at twice its task-577 size, collision with it (shots and miner hit what is seen), per Q4; A2 placement keeps the free floor rings around its new edge on generated levels and layouts, 8 per level, 3 to destroy, none in rock; A3 health 150, hit flash, health bar above its new top, break-apart, magenta chip and white beacon still work; black box tests pass; A4 one -game launch and one sheet beside the task-577 capture.
- gdd_check: Read objective-variants (black box 2 × 2, FreeCells, look), task-577, task-578 (special barrel x2 precedent: drawn x2 with collision, grid property). No conflict. Footprint is a choice, asked in Q4, edit on objective-variants. Family written comportement because only task-reglage.js writes reglage. No code read.
- verification_level: light
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-22)
- milestone: M2
- next_step: task-590-01-black-box-double-size-scale
- started: open
- waiting_for: owner answer to Q4 and plan confirmation
- result: open

## Questions
Asked 2026-11-22, each with a default; open until the owner answers.
- Q4 Boîte noire x2. Défaut : affichée deux fois plus grande, collision aussi, elle occupe donc 4 × 4 cases au lieu de 2 × 2 ; les 3 anneaux de sol libre sont comptés depuis son nouveau bord ; 150 PV et le reste inchangés. (Autre choix, comme le baril spécial : seul le dessin double, elle déborde de ses 2 × 2 cases sur le sol libre.)

## Subtasks
1. task-590-01-black-box-double-size-scale (vault/reference/tasks/task-590-black-box-double-size/task-590-01-black-box-double-size-scale.md) — cpp: Black box at twice its size with collision and placement per Q4
2. task-590-02-black-box-double-size-capture (vault/reference/tasks/task-590-black-box-double-size/task-590-02-black-box-double-size-capture.md) — capture: One -game launch, one sheet of the bigger black box beside the task-577 look
3. task-590-03-black-box-double-size-doc (vault/reference/tasks/task-590-black-box-double-size/task-590-03-black-box-double-size-doc.md) — doc: Black box and arena grid docs state the new size

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-590-01-black-box-double-size-scale]] — step 1, cpp.
- [[task-590-02-black-box-double-size-capture]] — step 2, capture.
- [[task-590-03-black-box-double-size-doc]] — step 3, doc.
