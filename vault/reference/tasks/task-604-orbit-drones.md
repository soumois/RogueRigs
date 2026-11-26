---
id: task-604-orbit-drones
description: "Global task: New passive weapon: 3 drones orbit the miner and damage the robots they touch."
parent: tasks-done-index
kind: task
status: done
---
# Orbit drones: 3 drones circling the miner and damaging robots

- request: "On va travaillé à l'ajout d'arme, on ne pourra avoir que deux armes qui demande un click souris ( click gauche/droit ). Dans cette liste que j'ai déjà en tête :. Owner answer 2026-11-26 (relayed by the main session, verbatim): "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là." = the plan and the defaults of Q1, Q2 accepted.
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
- goal: Drones d'escorte: 3 drones circle the miner and damage the robots they touch.
- acceptance: A1 once owned, 3 drones circle the miner evenly spaced at the orbit radius and speed, following him; A2 a drone touching a robot deals its Damage (crit rolled), the same drone hitting the same robot at most once per hit interval; A3 they fly over rock blocks and are never hit or blocked; they do not change the helper drone; A4 simple-shape placeholder drones; Ax1 "Drones d'escorte" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read weapons-index (no shot over rock: drones are bodies, not shots, so they fly over blocks, Q2), drone (helper drone, unchanged, name only). Depends on task-596.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T13:50:04Z
- waiting_for: none
- executor_tokens: input 190, cache write 252409, cache read 15913692, output 66362
- executor_usage: runs 1, turns 93, context start 18k peak 265k, resumes 0, 23 min, units 2.24 M, USD 5.77
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Done. Created orbit-drones (gdd, under weapons-index Children, every decided value provisional owner 2026-11-26, CSV row OrbitDrones cited) and bp-orbit-drones (under blueprints-player-index). Updated sys-weapons (ARROrbitDrones, ARRWeapon::UsesUpgradeStat, OrbitDrones row), sys-upgrades (targeted card filter, Escort drones icon), bp-miner (catalogue), wbp-weapons (Escort drones branch), text-content-events (wpn_orbit_drones), weapons-index description shortened to 25 words. Lint OK (weapons-index prose 121 words warning pre-existing). Budget: ALERT at closing of 04/05, executor run over the standard budget (84 turns, 1.93 M units at that point): cause = six subtasks in one run including a C++ weapon with a new upgrade filter, a Blueprint built headless, an image generation with critic review, a widget edit through MCP, two -game captures and the doc set.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): 3 drones (MagazineSize, upgradable by magazine-size cards), orbit radius 180 uu, one turn every 2 s, Damage 15 per touch, FireRate 2 (one hit per drone per robot every 0.5 s), touch radius 30 uu, no reload card, crit as the burst rifle row. Default: ok.
- Q2 They fly over rock blocks and hit robots behind them (bodies, not shots). Default: ok.

## Subtasks
1. task-604-01-behaviour (vault/reference/tasks/task-604-orbit-drones/task-604-01-behaviour.md) — cpp: Orbit drones weapon: orbiting bodies with touch damage per the decided values.
2. task-604-02-placeholder-blueprint (vault/reference/tasks/task-604-orbit-drones/task-604-02-placeholder-blueprint.md) — bp: Orbit drones weapon Blueprint and the simple-shape drone placeholder.
3. task-604-03-icon-image (vault/reference/tasks/task-604-orbit-drones/task-604-03-icon-image.md) — art: 2D icon of the orbit drones: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-604-04-icon-in-game (vault/reference/tasks/task-604-orbit-drones/task-604-04-icon-in-game.md) — bp: Import the orbit drones icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-604-05-capture (vault/reference/tasks/task-604-orbit-drones/task-604-05-capture.md) — capture: -game capture of the orbit drones in play.
6. task-604-06-doc (vault/reference/tasks/task-604-orbit-drones/task-604-06-doc.md) — doc: Gdd node of the orbit drones under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-604-01-behaviour]] — step 1, cpp.
- [[task-604-02-placeholder-blueprint]] — step 2, bp.
- [[task-604-03-icon-image]] — step 3, art.
- [[task-604-04-icon-in-game]] — step 4, bp.
- [[task-604-05-capture]] — step 5, capture.
- [[task-604-06-doc]] — step 6, doc.
