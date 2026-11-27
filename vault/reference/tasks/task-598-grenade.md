---
id: task-598-grenade
description: "Global task: New click weapon: throws a grenade at the aimed spot that explodes, damaging robots in Radius."
parent: tasks-done-index
kind: task
status: done
---
# Grenade: click-thrown grenade exploding in a radius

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
- goal: Grenade: a click weapon throwing a grenade toward the aimed spot; it explodes and damages robots in its Radius.
- acceptance: A1 its click throws a grenade on a visible arc toward the aimed spot, capped at Range; it explodes on landing, or on the first rock block in its path (no shot passes over a rock block); A2 the explosion damages every robot and barrel within Radius (crit rolled), never the miner, breaks no block, with the cartoon explosion look sized to Radius; A3 charges recharge one at a time; A4 simple-shape placeholder grenade (small sphere); Ax1 "Grenade" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read explosions (radius, look; block destruction exception decided in task-596 Q7), weapons-index (no shot over rock). Depends on task-596. Values proposed below.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-27T13:53:35Z
- waiting_for: none
- executor_tokens: input 292, cache write 390522, cache read 20641737, output 91181
- executor_usage: runs 2, turns 144, context start 17k peak 261k, resumes 0, 26 min, units 3.01 M, USD 7.91
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Done. Docs: new gdd node grenade (weapons-index Children, values cited from WeaponStats.csv row Grenade, provisional owner 2026-11-26) and bp-grenade (blueprints-player-index); updated sys-weapons (ARRGrenadeWeapon, ARRGrenadeShell, rr.Debug.UseClick, HUD charges for every click weapon), sys-hud (click-weapon charges), bp-miner (catalogue entry), wbp-weapons (Grenade branch), text-content-events (wpn_grenade). Lint clean (one pre-existing weapons-index prose warning). Budget ALERT: run over standard (two classes with tests at 01, provider refusal and owner icon round trip at 03).

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): Damage 60, Radius 200 uu, Range 900 uu, flight about 0.6 s, charges 3, ReloadTime 4 s per charge, crit as the burst rifle row. Default: ok.
- Q2 Path: the grenade stops and explodes on the first rock block in its path, keeping the rule that no shot passes over a rock block. Alternative: it flies over blocks. Default: stops on rock.

## Subtasks
1. task-598-01-behaviour (vault/reference/tasks/task-598-grenade/task-598-01-behaviour.md) — cpp: Grenade weapon and its thrown projectile with the radius explosion per the decided values and task-596 Q7.
2. task-598-02-placeholder-blueprint (vault/reference/tasks/task-598-grenade/task-598-02-placeholder-blueprint.md) — bp: Weapon and grenade projectile Blueprints with the simple-shape placeholder and the sized cartoon explosion.
3. task-598-03-icon-image (vault/reference/tasks/task-598-grenade/task-598-03-icon-image.md) — art: 2D icon of the grenade: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-598-04-icon-in-game (vault/reference/tasks/task-598-grenade/task-598-04-icon-in-game.md) — bp: Import the grenade icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-598-05-capture (vault/reference/tasks/task-598-grenade/task-598-05-capture.md) — capture: -game capture of the grenade in play.
6. task-598-06-doc (vault/reference/tasks/task-598-grenade/task-598-06-doc.md) — doc: Gdd node of the grenade under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-598-01-behaviour]] — step 1, cpp.
- [[task-598-02-placeholder-blueprint]] — step 2, bp.
- [[task-598-03-icon-image]] — step 3, art.
- [[task-598-04-icon-in-game]] — step 4, bp.
- [[task-598-05-capture]] — step 5, capture.
- [[task-598-06-doc]] — step 6, doc.
