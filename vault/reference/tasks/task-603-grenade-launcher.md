---
id: task-603-grenade-launcher
description: "Global task: New auto weapon: fires grenades toward the aim automatically, smaller damage and radius than the grenade."
parent: tasks-done-index
kind: task
status: done
---
# Grenade launcher: automatic, a bit weaker than the grenade

- request: "On va travaillé à l'ajout d'arme, on ne pourra avoir que deux armes qui demande un click souris ( click gauche/droit ). Dans cette liste que j'ai déjà en tête :. Owner answer 2026-11-26 (relayed by the main session, verbatim): "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là." = the plan and the defaults of Q1 accepted.
* Tourelle qui fait des dégats autour d'elle ( rendu electrique, même si pour l'instant ça sera des dégats normaux )
* Grenade
* Carabine ( lent/5 balles, beaucoup de dégat, 10 de perforation )
* Mitrailette auto guidée ( 15 balles, cible les 5 cibles les plus proches et vide son chargeur en un seul coup ( il faut 3 secondes pour ajuster les cibles et elles se font en décalage, si elle meurt une autre cible et prise, si l'ordre change ( un robot qui devient plus près, on ne change pas la visée ))
* Lance flamme
* Tourelle lance flamme
* Lance grenade ( un peu moins puissant que la grenade, mais se tire auto )
* 3 drones qui tournes autour de toi et qui font des dégats
Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.
Pour ce qui demande une représentation 3D, fait un place holder en shape simple pour l'instant, mais l'image 2D doit déjà être bonne."
Owner additions relayed during planning (2026-11-26): "Découpe par arme pour l'executionner par contre" (one global per weapon, shared groundwork first) and "Et il faut rajouter la valeur \"Radius\" pour certaines armes ( pour les explosions grenade, lance grenade )".
Relay: famille gros morceau; owner away, questions answered by defaults.
- goal: Lance-grenades: an automatic weapon firing grenades toward the aim, a bit weaker than the grenade.
- acceptance: A1 it fires automatically toward the aimed spot (capped at Range) the grenade projectile and explosion of task-598, with its own lower Damage and Radius; A2 same explosion rules (robots and barrels, never the miner, no block broken, stops on rock); A3 magazine then reload; Ax1 "Lance-grenades" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Owner: "un peu moins puissant que la grenade, mais se tire auto". Depends on task-596 (Radius) and task-598 (grenade).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T13:28:55Z
- waiting_for: none
- executor_tokens: input 180, cache write 246893, cache read 14996148, output 66362
- executor_usage: runs 1, turns 88, context start 18k peak 260k, resumes 0, 20 min, units 2.14 M, USD 5.56
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Done. commit 52d9aed2: new gdd node grenade-launcher (provisional, owner 2026-11-26, values cited from WeaponStats.csv row GrenadeLauncher; shot sound open) linked from weapons-index; new bp-grenade-launcher; sys-weapons (ARRGrenadeLauncher, shared RRGrenadeThrow, CSV row, loadout), sys-upgrades, bp-miner, wbp-weapons, text-content-events, blueprints-player-index updated; grenade nodes untouched; lint clean (the weapons-index prose warning predates this task). ALERT (budget standard 90 turns / 1.5 M units exceeded at 77 turns, 1.77 M units): cause: six subtasks in one run with 4 -game captures (one to retint the placeholder, two to catch the flight and compare both blasts), two critic runs and a C++ refactor of the grenade throw.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): Damage 40 (grenade 60), Radius 150 uu (grenade 200), Range 800 uu, FireRate 0.5 (2 s between shots), MagazineSize 3, ReloadTime 3 s, crit as the burst rifle row; same placeholder sphere as the grenade, tinted to tell them apart. Default: ok.

## Subtasks
1. task-603-01-behaviour (vault/reference/tasks/task-603-grenade-launcher/task-603-01-behaviour.md) — cpp: Grenade launcher weapon reusing the grenade projectile and explosion per the decided values.
2. task-603-02-placeholder-blueprint (vault/reference/tasks/task-603-grenade-launcher/task-603-02-placeholder-blueprint.md) — bp: Grenade launcher weapon Blueprint with its tinted placeholder grenade.
3. task-603-03-icon-image (vault/reference/tasks/task-603-grenade-launcher/task-603-03-icon-image.md) — art: 2D icon of the grenade launcher: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-603-04-icon-in-game (vault/reference/tasks/task-603-grenade-launcher/task-603-04-icon-in-game.md) — bp: Import the grenade launcher icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-603-05-capture (vault/reference/tasks/task-603-grenade-launcher/task-603-05-capture.md) — capture: -game capture of the grenade launcher in play.
6. task-603-06-doc (vault/reference/tasks/task-603-grenade-launcher/task-603-06-doc.md) — doc: Gdd node of the grenade launcher under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-603-01-behaviour]] — step 1, cpp.
- [[task-603-02-placeholder-blueprint]] — step 2, bp.
- [[task-603-03-icon-image]] — step 3, art.
- [[task-603-04-icon-in-game]] — step 4, bp.
- [[task-603-05-capture]] — step 5, capture.
- [[task-603-06-doc]] — step 6, doc.
