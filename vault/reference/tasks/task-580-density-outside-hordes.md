---
id: task-580-density-outside-hordes
description: "Global task: level 1 robots spawn further off screen, less ahead, with longer pauses, so the miner reaches the zone between hordes."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Moins de robots collés au mineur entre les hordes

- request: Owner 2026-11-20, verbatim, first message: "Regarde le nombre de monstre aussi, tu peux comparer avec la vidéo de ma run de deeprock, j'avais l'impression que même en dehors de la vague, c'était compliqué pour moi d'aller sur la zone ( lors de ma deuxiéme vie )". Second message, approving three proposals of the main session: "ok pour les trois". The proposal of this task, as the main session wrote it (no values given): "Densité, famille réglage : éloigner la distance minimum d'apparition, réduire la part d'apparitions devant toi et étirer les pauses entre les groupes." Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (Rogue Rigs run, second life from about 3:15, first death about 3:00 during the console hack in a swarm) and C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor, packs from further away, calm moments between). First routed as réglage task-575, cancelled by its executor as wrong family (no values named, pacing choice).
- goal: Between hordes on level 1, the robots no longer stay packed on the miner's path: they spawn further off screen, less often in front of where he runs, and the pauses between groups are longer, so he can walk to the objective zone; hordes and the last-level profile stay as they are.
- acceptance: A1 the decided values (spawn band, heading split, front detour filter, wave and lone-robot intervals) are the ones in effect in L_ArenaM1 at run time, read back from the C++ defaults or the placed spawner, whichever applies, and the last-level profile, hordes, pack sizes, the 80 cap and robot stats are unchanged; A2 in a -game run of L_ArenaM1 every non-horde spawn and every relocation is logged inside the new band, and the robots within about 1500 uu of the miner between the first pack and the first horde lull, averaged over the same window, are fewer after than before (both numbers in result); A3 one sheet of the after run at the same run times as the before (owner video around 3:15-4:00 and the baseline run) shows more free floor around the miner between hordes; A4 existing spawner and director tests whose expectations the change breaks are updated and all pass, docs updated, lint clean, committed.
- gdd_check: Read: enemies-spawn-rules, enemies-current-values, enemies-tuning-history, sys-spawner-director (tech: the pauses between groups live in the director phases, needed for Q3), task-575 (cancelled réglage, its executor findings: band 100-500 cm, split 55/35/10 with front cells accepted whatever the path, relocation >1800 uu into the spawn band, MaxAlive 80, director on by default). No code read. Conflicts with earlier owner decisions, all provisional, which this request reverses: spawn band 100-500 uu "keep" (2026-10-06, first contact within 2 s); 55/35/10 split so running does not escape (2026-10-06); no detour filter in front (2026-10-07, digging toward robots); director "no calm phase" (DRGS analysis) stays true at the start, only gaps between groups grow. No value marked open. All new values are proposed below as defaults; the edits write them, provisional, into enemies-current-values, enemies-spawn-rules and enemies-tuning-history. Relocation follows the spawn band and split, so it changes with them (Q2). Milestone M2.
- verification_level: light
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-580-01-spawn-density-values
- started: open
- waiting_for: Owner values for spawn band, heading split, front detour filter, pauses, cap and hordes (Q1-Q5)
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Distance d'apparition : la bande passe de 100-500 uu au-delà du bord de l'écran à combien ? Default: 400-900 uu (4 à 9 m hors écran, le premier contact arrive environ 1 à 2 s plus tard).
- Q2 Part devant toi quand tu cours : devant / côtés / derrière passe de 55 / 35 / 10 à combien ? Les robots laissés loin derrière et replacés suivent la même répartition. Default: 35 / 45 / 20 (encore un peu plus devant qu'un tirage uniforme 25 / 50 / 25, fuir ne vide pas l'écran).
- Q3 Pauses entre les groupes au niveau 1 : vagues de paquets toutes les 7,1 -> 5,5 s et robot isolé toutes les 2,35 s aujourd'hui. Default: vagues toutes les 10 -> 7,5 s, robot isolé au plus toutes les 4 s après le premier paquet (début de partie inchangé jusqu'à 15 s) ; tailles de paquets, hordes et profil du dernier niveau inchangés.
- Q4 Robots qui apparaissent derrière la roche que tu creuses (exception de 2026-10-07 : devant toi, ils apparaissent derrière le mur et t'attendent à la sortie). Default: on supprime l'exception, le filtre de détour s'applique aussi devant, donc plus de robots qui t'attendent sur le chemin de la zone.
- Q5 Nombre de robots : plafond de 80 vivants au niveau 1 et hordes inchangés pour ce premier essai (tu as dit "même en dehors de la vague"). Default: ok, 80 et hordes inchangés ; on baisse le plafond (par exemple 60) seulement si ton prochain test le demande.

## Subtasks
1. task-580-01-spawn-density-values (vault/reference/tasks/task-580-density-outside-hordes/task-580-01-spawn-density-values.md) — cpp: Measure the baseline, then set the decided spawn band, heading split, front detour filter and level 1 pauses where L_ArenaM1 takes them, last-level profile frozen.
2. task-580-02-density-capture (vault/reference/tasks/task-580-density-outside-hordes/task-580-02-density-capture.md) — capture: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video.
3. task-580-03-density-doc (vault/reference/tasks/task-580-density-outside-hordes/task-580-03-density-doc.md) — doc: Update the spawner docs with the new values and the front detour filter rule.

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-580-01-spawn-density-values]] — step 1, cpp.
- [[task-580-02-density-capture]] — step 2, capture.
- [[task-580-03-density-doc]] — step 3, doc.
