---
id: task-556-elite-shooter
description: "Global task: Second elite kind: a reinforced shooter firing at the ground, a timed danger zone to leave, lobbed shells over rock; runs after task-555."
parent: tasks-done-index
kind: task
status: done
---
# Elite shooter: ground shots with a zone to leave, lobbed without line of sight

- request: Owner framing (DRGS comparison, lead 4, verbatim): "Le 4 pourrait être un autre objective que le piratage ou en supplément, que proposes tu pour que ça ne soit pas trop compliqué à implémenter". Owner answer 2026-11-14 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
Main session proposal shown to him: "Je propose un heavy d'élite qui réutilise presque tout l'existant : - L'ennemi : le heavy actuel, agrandi (×1,5), teinté, avec beaucoup plus de PV. Il garde son IA et son télégraphe de frappe au sol. - Le déclenchement : au dernier palier de la barre d'alerte, comme un objectif obligatoire. La barre se met en pause, comme pour la console. - La récompense : à sa mort, il laisse tomber le coffre bonus déjà ouvert, avec un tirage violet minimum. - Ce qui est neuf : une barre de vie en haut de l'écran, un multiplicateur de taille et de PV, et le déclencheur. Je le mettrais en alternance avec le piratage (par exemple console aux niveaux 1 et 3, élite aux niveaux 2 et 4) plutôt qu'en supplément : un niveau doit durer 3 à 4 minutes, et cumuler les deux l'allongerait. Un point à trancher : le GDD dit aujourd'hui que « le heavy n'est pas un boss ». Une élite n'est pas le boss, mais il faudra l'écrire comme telle."
Owner answer (verbatim): "Piste 4 :
Tu peux aussi faire le tireur, juste il viserait au sol et on verrait une zone au sol qu'on aurait x temps pour sortir de la zone. S'il n' a pas de ligne de vue, il pourrait trier en cloche"
Owner, 2026-11-14 (verbatim): "Tu peux déjà poser les questions pour les pistes 4 et 5" — execution after task-552 to task-554.
DRGS reference (relay): the elite came when the level bar was full, health bar at the top of the screen, 33 s then 48 s of focused fire, death gave a loot crate of 3 epic cards.
- goal: The elite of levels 2 and 4 can also be a shooter whose shots land on the ground in a telegraphed zone the miner has time to leave, lobbed over rock when it has no line of sight. Runs after task-555, whose elite system it uses.
- acceptance: A1 The elite draw of levels 2 and 4 picks the heavy or the shooter at random. A2 The elite shooter aims at the miner's position: an orange danger zone of 250 uu radius shows on the ground and a second circle grows to its edge in 1.5 s, then the impact hurts the miner only if he is still inside. A3 With line of sight the shell flies straight and fast; without, it flies in an arc over the rock to the same zone with the same timing; it fires only while on screen. A4 The impact breaks no rock and never hurts robots; one ground shot every 2.5 s. A5 Same health rule, 1.5 x on-screen scale with collision unchanged, health bar named ELITE SHOOTER and reward as the elite heavy. A6 Build and existing tests pass, only expectations broken by the change updated.
- gdd_check: Read enemy-shooter, objective-variants. Conflict: enemy-shooter's shots stop on rock; the lobbed shell flies over it (elite only). Open, asked by the main session and unanswered: does the impact break rock (Q3, default no, like the shooter shots and the heavy slam). Zone radius, delay and cadence: defaults Q1 and Q4. Depends on task-555. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-14, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-14T15:43:03Z
- waiting_for: none
- executor_tokens: input 286, cache write 340724, cache read 26004565, output 96111
- executor_usage: runs 2, turns 139, context start 17k peak 313k, resumes 5, 28 min, units 3.51 M, USD 8.83
- planning_tokens: input 7, cache write 16919, cache read 242598, output 7458
- planning_usage: a6d4903c "Plan Duskite veins and card balance" 1/8 (tasks 552, 553, 554, 555, 556, 557, 558, 559), units 0.08 M, USD 0.28
- result: Done. A1 EliteKinds heavy + shooter drawn at random (RunFlow.EliteShooterKind). A2-A4 ARREliteShell: 250 uu orange zone at the miner, disc to the edge in 1.5 s, damage only inside, straight late-launched shell with sight, lobbed without, on screen only, no rock or robot damage, every 2.5 s (Shooter.EliteGroundShot; -game captures t556_02_look, t556_03_lob4). A5 6000 health, 1.5x look with capsule unchanged, ELITE SHOOTER bar, same chest. A6 build 0, RogueRigs.Shooter and RogueRigs.RunFlow pass (EliteObjective set to kind 0, two kinds). Budget overrun: 139 turns, 3.51 M units for 90 / 1.5 M; causes: MCP BlueprintTools.create blocked on the parent-class dialog (editor killed, headless Python instead), lob capture needed a new debug command rr.Elite.Place and 5 launches (layout file did not match the runtime arena), tests written for the ground shot. Observation for the owner: the elite often fires from the top screen edge partly under the HUD alert bar.

## Questions
Decided 2026-11-14 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-14.
- Q1 Tir au sol : il vise la position du mineur au moment du tir ; une zone de danger orange de 250 uu de rayon apparaît au sol et un second cercle grandit jusqu'au bord en 1,5 s ; l'impact blesse le mineur seulement s'il est encore dedans. Défaut : oui.
- Q2 Ligne de vue : avec, obus rapide en ligne droite ; sans, obus en cloche par-dessus la roche, même zone et même délai ; il ne tire que s'il est à l'écran, comme le tireur normal. Défaut : oui.
- Q3 Roche : l'impact ne détruit pas la roche (comme les tirs du tireur et la frappe du heavy) et ne touche pas les robots ; l'autre choix ferait de lui une source d'explosion qui casse aussi les filons. Défaut : ne détruit pas.
- Q4 Cadence : un tir au sol toutes les 2,5 s ; mêmes PV, taille ×1,5 à l'écran, barre de vie (ELITE SHOOTER) et récompense que le heavy d'élite. Défaut : oui.

## Subtasks
1. task-556-01-ground-shot (vault/reference/tasks/task-556-elite-shooter/task-556-01-ground-shot.md) — cpp: Elite shooter ground shot: target zone, delay, straight or lobbed shell, impact damage
2. task-556-02-shell-look (vault/reference/tasks/task-556-elite-shooter/task-556-02-shell-look.md) — bp: Elite shooter shell, danger zone and impact visuals, on-screen scale
3. task-556-03-capture (vault/reference/tasks/task-556-elite-shooter/task-556-03-capture.md) — capture: Elite shooter -game capture
4. task-556-04-doc (vault/reference/tasks/task-556-elite-shooter/task-556-04-doc.md) — doc: Document the elite shooter attack

## Relations
- [[tasks-done-index]] — parent index.
- [[task-556-01-ground-shot]] — step 1, cpp.
- [[task-556-02-shell-look]] — step 2, bp.
- [[task-556-03-capture]] — step 3, capture.
- [[task-556-04-doc]] — step 4, doc.
