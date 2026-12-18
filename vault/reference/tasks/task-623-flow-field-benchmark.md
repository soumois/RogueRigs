---
id: task-623-flow-field-benchmark
description: "Same-conditions flow field benchmark: A 827fc8e08, B e0f9d26df, C HEAD Async 1, HEAD controls; perf node left uncommitted."
parent: tasks-done-index
kind: task
status: done
---
# Flow field benchmark: before slicing, sliced, worker thread

- request: Owner (2026-12-18, away for the whole run): "Deux test à faire de performance pour garder un historique, je ne serais pas là. Je te laisse faire au mieux.". Owner answer 2026-12-18 (relayed by the main session, verbatim): "Deux test à faire de performance pour garder un historique, je ne serais pas là. Je te laisse faire au mieux." = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6, Q7, Q8, Q9 accepted.

Brief, verbatim:
# Brief : benchmark avant/après du flow field de Rogue Rigs
## Ce que je veux
Un benchmark propre et reproductible de mes trois décisions sur le flow field des robots, mesurées dans les mêmes conditions :
| État | Ce que fait le flow field | Commit de référence |
|---|---|---|
| **A. Avant le découpage** | reconstruction complète (BFS) sur le game thread à chaque changement de la grille | `827fc8e08` (task-029-01, grille fine de 67 uu, juste avant l'incrémental) |
| **B. Après le découpage sur plusieurs frames** | ouvertures relâchées en incrémental, reconstruction du but découpée en tranches (budget 0,3 ms par frame) | `e0f9d26df` (juste avant le passage sur thread ; contient task-029-02, `6f0ed7c77`) |
| **C. Après le passage sur un autre thread** | calcul sur un worker thread, double buffer : le game thread lit un tableau pendant que le worker en remplit un autre, puis échange | `HEAD` avec `rr.FlowField.Async 1` (introduit par `131d67a70`, task-066-01) |
Contrôle de dérive du code : `HEAD` avec `rr.FlowField.Async 0` (repli découpé). Si `HEAD Async 0` est très loin de B, le reste du code a changé entre-temps et il faut le dire dans le rapport.
## Ce qui existe déjà (à lire avant de mesurer)
- `tech-index` → `performance-index` → `perf-stress-grid-cells` et ses enfants :
  - `perf-stress-grid-fine-grid` (task-029-02) : BFS complet 2,7–2,8 ms par reconstruction à 67 uu, puis incrémental avec travail max 0,31 ms par frame ;
  - `perf-stress-grid-perf-session` (task-066-02) : comparaison Async 1 / Async 0 à 400 robots. Les écarts y sont dans le bruit, et la charge du PC différait de task-063 (CPU au repos 0–23 % contre 53–61 %), donc rien ne peut être attribué au worker. **C'est la raison de ce nouveau benchmark : mêmes conditions pour les trois états.**
- `sys-flow-field` (commandes `rr.FlowField.Async`, `rr.FlowField.BudgetMs`, `rr.FlowField.Debug`) et `sys-stress` (`rr.Stress.Run`, `rr.Stress.Spawn`, `rr.Stress.Clear`, mode game).
- `perf-stress-test-m1` : la procédure de stress, la machine cible et les seuils.
## Protocole
1. **Un worktree par état** (A, B, HEAD), sans toucher à la copie de travail principale. Compiler chacun (même moteur 5.8, configuration Development). Si un vieil état n'a pas une commande de stress utilisée ici (par exemple le mode de creusage arrivé avec task-029-02), reporter **seulement l'outillage de stress** dans ce worktree, jamais le code du flow field, et le noter.
2. **Mêmes conditions** pour tous les runs : même PC, mêmes applications fermées (lister ce qui tourne, comme dans les nœuds existants), éditeur en `-game`, 1920 × 1080, même niveau (`L_ArenaM1`), grille 67 uu, 60 Hz plafonné ou non mais identique partout. Noter la charge CPU au repos avant chaque série.
3. **Scénarios** (ceux des nœuds existants, pour rester comparable) :
   - S0 : régime établi, 100 puis 400 robots, aucune modification de la grille ;
   - Chaîne : 30 explosions de barils aux mêmes points, 100 robots ;
   - Creusage : 72 cellules/s (environ 1 425 blocs), 100 puis 400 robots ;
   - Partie réelle : `rr.Stress.Run` en mode game, paliers jusqu'à 400 robots (si l'état le permet).
4. **Répétitions** : 3 runs par scénario et par état, dans un ordre mélangé (pas A puis B puis C), 5 s de stabilisation et 20 s de mesure comme avant.
5. **Mesures** :
   - frame : moyenne, p99, max ;
   - game thread : moyenne, p99, max ;
   - flow field sur le game thread : nombre de frames avec du travail, ms moyenne et max par frame ;
   - durée d'une reconstruction complète du but (A) et âge maximal du champ en frames (B, C : combien de frames un robot suit un champ périmé) ;
   - pour C : temps de calcul côté worker par passe ;
   - une trace Unreal Insights par état sur le scénario Creusage 400, pour confirmer où va le temps.
6. **Contrôles** : `HEAD Async 0` sur les mêmes scénarios, et `HEAD Async 0` avec un `rr.FlowField.BudgetMs` très élevé pour approcher A sans changer de commit. Lancer les tests `RogueRigs.FlowField.*` sur chaque état et noter pass/fail.
## Livrables
- Un nœud de performance dans le vault du projet (sous `perf-stress-grid-cells`, selon `_authoring.md`) : conditions, tableau A / B / C / contrôles, médianes des 3 runs, et verdict.
- Un résumé de 3 lignes pour moi, avec **le chiffre utilisable sur un CV** : le pic de coût du flow field sur le game thread en A, B et C, et l'âge maximal du champ. Seulement des chiffres mesurés ; si l'écart est dans le bruit, le dire tel quel.
- Ne rien commiter sans mon accord ; ne pas pousser.
## Contexte de mes décisions (pour expliquer les résultats, pas pour les supposer)
J'ai choisi le flow field, puis le découpage sur plusieurs frames : c'est sûr parce que la destruction de blocs ne fait qu'ouvrir des chemins, jamais en fermer, donc un robot qui suit un champ légèrement périmé ne fonce jamais dans un mur. Après des tests de performance, j'ai fait passer le calcul sur un worker thread avec double buffer. Le champ côté jeu peut avoir plusieurs frames de retard, ce qui est acceptable et paraît naturel : les robots ne changent pas de direction instantanément. Les robots ont aussi leur propre composant de déplacement, plus léger que celui d'Unreal, puisqu'ils ne sautent ni ne tombent jamais.
- goal: Measure the three flow-field states (full BFS on the game thread, time-sliced incremental, worker thread with double buffer) and two HEAD controls in the same session and conditions, so the owner gets comparable medians, a drift verdict and a measured CV figure.
- acceptance: A1 Three git worktrees outside the main working copy, at 827fc8e08 (A), e0f9d26df (B) and 5664cc6b8 (HEAD, frozen for the whole task), each built RogueRigsEditor Development with UE 5.8; the main working copy is not built, run or modified by the benchmark (its unrelated uncommitted files stay as they are). Any backport into A or B is stress or measurement tooling only, never flow-field code, and is listed (files, source commit, why). A2 `RogueRigs.FlowField.*` run headless on A, B and HEAD; pass or fail per test recorded, with the known wall-clock sensitivity of `BudgetAt67uu` noted if it fails. A3 Five configurations: A; B; C = HEAD Async 1; D = HEAD Async 0 (drift control); E = HEAD Async 0 with no slice budget (Q4). Each runs S0 100, S0 400, Chain 30 at 100, Dig 72 cells/s at 100 and at 400, 3 runs each, 5 s settle, 20 s measure, in an interleaved order that is recorded; Real game per Q3. Same launcher arguments, map L_ArenaM1, 67 uu grid, 1920 x 1080 `-game`, frame pacing per Q2, identical in every run. Running processes and idle CPU load recorded before each series (Q1). A4 Per run: frame avg / p99 / max; game thread avg / p99 / max; flow-field game-thread work frames and ms avg / max per work frame; for A the duration of one full rebuild; for B to E the maximum field age in frames (Q5); for C the worker compute ms per pass. A metric a state cannot give without touching flow-field code is written `not measured` with the reason, never estimated. A5 One Unreal Insights trace of Dig 400 for A, B and C (Q7), and one sentence per trace on where the game-thread time goes and where the flow-field work shows. A6 One new perf node, child of `perf-stress-grid-cells` and listed in its Relations, written per `_authoring`: conditions (PC, processes, idle CPU, pacing, worktree commits, backports), a table A / B / C / D / E with the median of the 3 runs and the run spread, the FlowField test results, the drift verdict (D against B flagged as drift when the gap between their game-thread medians exceeds the larger of their two 3-run spreads), and a verdict that credits a gain to a state only when it exceeds the spreads. A7 The Executor's final report holds the 3-line summary for the owner, in French: the peak game-thread flow-field cost in A, B and C and the maximum field age, measured values only, and says plainly when a gap is within noise. A8 Nothing of the benchmark is committed or pushed (Q9): the perf node, the hub link and the worktree changes stay uncommitted for the owner's review; only the crew scripts' task-node status commits happen.
- gdd_check: No gdd node touched: measurement only, no game rule, asset or system change; within scope (it re-measures existing systems). Read (tech, because the questions depend on them): perf-stress-grid-cells, perf-stress-grid-fine-grid, perf-stress-grid-perf-session, sys-flow-field, sys-stress, perf-stress-test-m1, verification-levels. No code read. Points found: (1) brief asks for the same apps closed, orchestrator-lessons says do not close the owner's apps, his everyday profile is the reference: Q1. (2) Frame pacing at 60 Hz happened unpredictably in task-063 and not in task-066: Q2. (3) Real-game stress mode came with task-067, after B (e0f9d26df) and A; porting it needs the pacing bot, not only stress tooling: Q3. (4) 'BudgetMs très élevé': sys-flow-field says <= 0 means no budget, already used as 'budget 0' in task-029-02: Q4. (5) The stress tooling does not log the field age (perf-stress-grid-perf-session): Q5, Q6. (6) Traces and worktree place: Q7, Q8. (7) No-commit rule against the usual per-subtask commits: Q9. No open value needed. Owner away: every question carries a safe default, confirmed through task-confirm.js by the main session. Out of this task: the pasted brief also held a second request (replay of an earlier session's cost, step 1 report then owner go); it was not handed to the Planner and is not planned here.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-12-18, "Deux test à faire de performance pour garder un historique, je ne serais pas là. Je te laisse faire au mieux.")
- milestone: M2
- next_step: none
- started: 2026-12-18T01:24:55Z
- waiting_for: none
- executor_tokens: input 136, cache write 409357, cache read 9676263, output 68310
- executor_usage: runs 1, turns 67, context start 21k peak 223k, resumes 0, 121 min, units 1.82 M, USD 5.35
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Five configurations measured in one session (87 interleaved runs, all ok) plus 3 Dig 400 Insights traces; worktrees C:/Workspace/RogueRigs-bench/A, B, HEAD with uncommitted probe and tooling; perf node perf-flow-field-benchmark and its hub link left uncommitted for owner review (Q9). Peak game-thread flow cost per work frame: A 2.7 ms (full BFS 1.5 ms avg), B 0.31 ms, C 0.20-0.23 ms in dig and 0.06 ms in real game; max field age: dig cells A/B/D/E 1 frame, C 2 frames; real-game goal lag C 2, D 9-14, E 0 frames. B/D to C game-thread averages within noise; code drift between B and HEAD flagged. ALERT: run over the standard budget (about 1.8 M units, 67+ turns): three code states, probe, 87-run campaign, traces.

## Questions
Decided 2026-12-18 (owner "Deux test à faire de performance pour garder un historique, je ne serais pas là. Je te laisse faire au mieux."): every default below is accepted; values provisional, owner 2026-12-18.
- Q1 Applications : ta règle habituelle dit de ne rien fermer (ton profil de tous les jours est la référence), le brief dit « mêmes applications fermées ». Default: ne rien fermer ; lister les processus qui tournent et la charge CPU au repos avant chaque série ; les cinq configurations sont mesurées dans la même session en ordre mélangé, ce qui donne les mêmes conditions.
- Q2 Cadence : 60 Hz plafonné ou non ? Default: non plafonné (`t.MaxFPS 0`, `r.VSync 0`) partout ; si l'écran impose quand même 60 Hz à la fenêtre (comme task-063), le game thread devient la valeur comparée et c'est écrit.
- Q3 Partie réelle : le mode game de `rr.Stress.Run` est arrivé avec task-067, après A et B, et il dépend du bot de pacing (pas seulement de l'outillage de stress). Default: Partie réelle seulement sur HEAD (C, D, E), A et B notés « non disponible » ; paliers 150, 250, 400, stabilisation 30 s, mesure 60 s comme task-067-01, graines 1, 2, 3 pour les trois runs.
- Q4 « BudgetMs très élevé » : Default: `rr.FlowField.BudgetMs 0` (sans limite, reconstruction du but en une frame, comme la ligne « Walk, budget 0 » de task-029-02).
- Q5 Âge maximal du champ : le stress ne le mesure pas aujourd'hui et le mineur est immobile dans S0, Chaîne et Creusage. Default: mesuré sur Chaîne et Creusage comme le nombre de frames entre l'ouverture d'une cellule (ou un changement de but) et la première frame où le jeu lit un champ qui l'inclut ; plus l'âge du but donné par le test headless `BudgetAt67uu` de chaque état ; pas de scénario supplémentaire.
- Q6 Instrumentation : pour sortir les mêmes mesures partout, on peut ajouter des compteurs de mesure. Default: autorisé seulement dans l'outillage de stress et de mesure, identique dans les trois worktrees, jamais dans l'algorithme du flow field ; tout ajout listé dans le nœud ; une mesure impossible sans toucher au flow field est notée « non mesuré ».
- Q7 Traces Insights : Default: une trace Creusage 400 pour A, B et C seulement (pas pour les contrôles), gardées dans `Saved/Traces/` de chaque worktree, non commitées, chemins dans le nœud.
- Q8 Worktrees : Default: `C:\Workspace\RogueRigs-bench\A`, `...\B`, `...\HEAD` (HEAD figé à 5664cc6b8), en HEAD détaché, rien commité dedans, laissés en place après la tâche pour ta revue.
- Q9 Commits : Default: le nœud de perf, le lien dans `perf-stress-grid-cells` et les changements des worktrees restent non commités et listés pour ta revue ; seuls les commits de statut des nœuds de tâche faits par les scripts du crew passent ; aucun push.

## Subtasks
1. task-623-01-bench-setup (vault/reference/tasks/task-623-flow-field-benchmark/task-623-01-bench-setup.md) — cpp: Three worktrees built, stress tooling and measurement aligned in every state, FlowField tests run on each.
2. task-623-02-bench-runs (vault/reference/tasks/task-623-flow-field-benchmark/task-623-02-bench-runs.md) — cpp: Full interleaved campaign: five configurations, all scenarios, 3 runs each, plus the Dig 400 Insights traces.
3. task-623-03-bench-node (vault/reference/tasks/task-623-flow-field-benchmark/task-623-03-bench-node.md) — doc: Perf node under perf-stress-grid-cells with conditions, medians, controls, drift verdict and verdict; 3-line owner summary.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-623-01-bench-setup]] — step 1, cpp.
- [[task-623-02-bench-runs]] — step 2, cpp.
- [[task-623-03-bench-node]] — step 3, doc.
