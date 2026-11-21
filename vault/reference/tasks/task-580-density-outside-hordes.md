---
id: task-580-density-outside-hordes
description: "Global task: level 1 robots spawn further off screen, less ahead, with longer pauses, so the miner reaches the zone between hordes."
parent: tasks-done-index
kind: task
status: done
---
# Moins de robots collés au mineur entre les hordes

- request: Owner 2026-11-20, verbatim, first message: "Regarde le nombre de monstre aussi, tu peux comparer avec la vidéo de ma run de deeprock, j'avais l'impression que même en dehors de la vague, c'était compliqué pour moi d'aller sur la zone ( lors de ma deuxiéme vie )". Second message, approving three proposals of the main session: "ok pour les trois". The proposal of this task, as the main session wrote it (no values given): "Densité, famille réglage : éloigner la distance minimum d'apparition, réduire la part d'apparitions devant toi et étirer les pauses entre les groupes." Videos: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4 (Rogue Rigs run, second life from about 3:15, first death about 3:00 during the console hack in a swarm) and C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4 (Deep Rock Survivor, packs from further away, calm moments between). First routed as réglage task-575, cancelled by its executor as wrong family (no values named, pacing choice). Owner answer 2026-11-20, verbatim: "Q2, Il n'y a jamais de robot devant ? Quand je te parlais de probléme de la zone, c'est à 5:40 à 6:10, les robots ne me bloquaient pas vraiment de devant, juste ils étaient nombreux pour une non vague. ( je pense que dans deeprock , il y a des monstres qui viennent de devant aussi, il faut peut être juste revoir le pourcentage ) ok pour le reste". Q1, Q3, Q4, Q5 decided at their defaults; Q2 asked again with a new default; Q6 added. Main session frames of the owner video 5:35-6:15: marked-rocks objective in the dashed circle, then the banner "Security response escalated. Additional units assigned to the claim." with Vesna "Company sent a crowd. Rude.", then the hack zone fills with chasers and heavies. Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q2, Q6 accepted.
- goal: Between hordes on level 1, the robots no longer stay packed on the miner's path: they spawn further off screen, less often in front of where he runs, and the pauses between groups are longer, so he can walk to the objective zone; hordes and the last-level profile stay as they are.
- acceptance: A1 the decided values (spawn band, heading split, front detour filter, wave and lone-robot intervals) are the ones in effect in L_ArenaM1 at run time on every level of the run that uses the level 1 values today (the owner's problem was on level 2 of 4; the result says which levels take them), read back from the C++ defaults or the placed spawner, whichever applies, and the last-level profile, hordes, pack sizes, the 80 cap and robot stats are unchanged; A2 in a -game run of L_ArenaM1 every non-horde spawn and every relocation is logged inside the new band, and the robots within about 1500 uu of the miner between the first pack and the first horde lull, averaged over the same window, are fewer after than before (both numbers in result); A3 one sheet of the after run at the same run times as the before (owner video around 3:15-4:00 and the baseline run) shows more free floor around the miner between hordes; A4 existing spawner and director tests whose expectations the change breaks are updated and all pass, docs updated, lint clean, committed.
- gdd_check: Read: enemies-spawn-rules, enemies-current-values, enemies-tuning-history, sys-spawner-director (tech: the pauses between groups live in the director phases, needed for Q3), task-575 (cancelled réglage, its executor findings: band 100-500 cm, split 55/35/10 with front cells accepted whatever the path, relocation >1800 uu into the spawn band, MaxAlive 80, director on by default). No code read. Conflicts with earlier owner decisions, all provisional, which this request reverses: spawn band 100-500 uu "keep" (2026-10-06, first contact within 2 s); 55/35/10 split so running does not escape (2026-10-06); no detour filter in front (2026-10-07, digging toward robots); director "no calm phase" (DRGS analysis) stays true at the start, only gaps between groups grow. No value marked open. All new values are proposed below as defaults; the edits write them, provisional, into enemies-current-values, enemies-spawn-rules and enemies-tuning-history. Relocation follows the spawn band and split, so it changes with them (Q2). Milestone M2. Second pass (after the owner answer): read level-flow, objective-console, difficulty, and one targeted search of the two on-screen lines in Content (a question to the owner depends on which system sent the 5:40-6:10 crowd): the banner is `kv_horde_incoming_01` (Content/RogueRigs/Data/Text/alerts.json) and the bark `vesna_horde_incoming_01` has trigger `horde_incoming` (barks.json), so that crowd was a horde from the horde gauge (level-flow M1), not the ambient pacing and not an objective spawn; the console objective spawns no robots of its own in the gdd. Hordes are out of this task (Q5 decided); Q6 asks whether a separate task should handle them. The difficulty node says the level profiles are not wired, so the level 1 values are expected to apply on every level of the run, including level 2 where the owner had the problem; A1 checks it.
- verification_level: light
- family: comportement
- confirmed_by_owner: yes (2026-11-21, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-21T01:45:24Z
- waiting_for: none
- executor_tokens: input 120, cache write 141207, cache read 6158406, output 37082
- executor_usage: runs 1, turns 58, context start 16k peak 154k, resumes 1, 17 min, units 0.98 M, USD 2.68
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Commit 0cbd3073: sys-spawner (band 400-900 uu, split 45 / 40 / 15, detour ratio in every sector, rr.Spawner.LogBand, rr.Pacing.NearRadius and the 9.08 -> 6.17 measure), sys-spawner-cells-heading (front detour exemption removed 2026-11-20, new measured split), sys-spawner-director-defaults (Flow 10 -> 7.5 s, no lone robot after the first pack, values apply on every level, MakeLastLevel frozen). bp-enemy-spawner unchanged: no Blueprint or map value changed. Lint clean. Executor run over the light budget (see 01, 02).

## Questions
Decided 2026-11-21 (owner "ok"): the defaults of Q2, Q6 are accepted; values provisional, owner 2026-11-21.
- Q1 (decided: default) Distance d'apparition : 400-900 uu au-delà du bord de l'écran (était 100-500).
- Q2 Part devant toi quand tu cours (devant / côtés / derrière, aujourd'hui 55 / 35 / 10). Il y a toujours des robots devant : la proposition précédente 35 / 45 / 20 en gardait 35 %, plus qu'un tirage égal (25 %). Comme tu dis que le problème était le nombre et pas le blocage de face, on garde plus de face. Les robots replacés suivent la même répartition. Default: 45 / 40 / 15.
- Q3 (decided: default) Pauses au niveau 1 : vagues toutes les 10 -> 7,5 s, robot isolé au plus toutes les 4 s après le premier paquet ; début de partie, tailles de paquets, hordes et profil du dernier niveau inchangés.
- Q4 (decided: default) Le filtre de détour s'applique aussi devant : plus de robots qui t'attendent derrière la roche que tu creuses.
- Q5 (decided: default) Plafond de 80 vivants et hordes inchangés.
- Q6 La foule de 5:40 à 6:10 était une horde : le bandeau "Security response escalated. Additional units assigned to the claim." et la phrase de Vesna "Company sent a crowd. Rude." sont l'annonce de horde (jauge de horde pleine), pas des robots de l'objectif ni le flux entre les vagues. Cette tâche ne touche pas aux hordes (Q5). Default: rien de plus maintenant, tu rejoues après cette tâche ; si la horde pendant la console reste trop dure, on ouvre une tâche séparée (par exemple retarder la horde tant que la console n'est pas piratée, ou rendre l'annonce de horde plus visible).

## Subtasks
1. task-580-01-spawn-density-values (vault/reference/tasks/task-580-density-outside-hordes/task-580-01-spawn-density-values.md) — cpp: Measure the baseline, then set the decided spawn band, heading split, front detour filter and level 1 pauses where L_ArenaM1 takes them, last-level profile frozen.
2. task-580-02-density-capture (vault/reference/tasks/task-580-density-outside-hordes/task-580-02-density-capture.md) — capture: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video.
3. task-580-03-density-doc (vault/reference/tasks/task-580-density-outside-hordes/task-580-03-density-doc.md) — doc: Update the spawner docs with the new values and the front detour filter rule.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-580-01-spawn-density-values]] — step 1, cpp.
- [[task-580-02-density-capture]] — step 2, capture.
- [[task-580-03-density-doc]] — step 3, doc.
