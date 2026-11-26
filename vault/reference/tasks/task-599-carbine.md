---
id: task-599-carbine
description: "Global task: New auto weapon: slow heavy carbine, 5-round magazine, pierces 10 robots."
parent: tasks-done-index
kind: task
status: done
---
# Carbine: slow, 5 rounds, heavy damage, pierce 10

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
- goal: Carabine: an automatic weapon toward the aim, slow, 5-round magazine, high damage per bullet, Pierce 10.
- acceptance: A1 it fires automatically toward the aim from the shown rifle Muzzle, one bullet at a time at its slow FireRate, 5 rounds then a reload; A2 each bullet deals its high Damage and pierces up to 10 robots, stops on rock; A3 its bullet looks distinct from the burst rifle shot (longer, brighter tracer, player-shot colour rules kept); Ax1 "Carabine" is offered as a new-weapon card under the existing card rules (task-596 click-weapon card filter included) and, once taken, sits in a weapon slot with its own stats from its WeaponStats.csv row; Ax2 its HUD slot and card show its new 2D icon (GPT Image 2 / ChatGPT image, kept in Art/Source/, listed in a vault node, judged by style-guide), not the weapon name fallback; Ax3 targeted upgrades of the stats that change it and all-weapons upgrades apply to it; Ax4 a gdd node for the weapon exists under weapons-index with the decided values marked provisional, owner 2026-11-26; Ax5 the existing weapons (burst rifle, shotgun, turret launcher) behave as before.
- gdd_check: Read burst-rifle (shot origin, capsule, pierce), weapons-index. Owner values: 5 rounds, Pierce 10, slow, high damage. No 3D needed (only the burst rifle is shown in hand). Depends on task-596 (card filter only).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-26, "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là.")
- milestone: M2
- next_step: none
- started: 2026-11-26T08:44:33Z
- waiting_for: none
- executor_tokens: input 240, cache write 264539, cache read 21482854, output 77681
- executor_usage: runs 1, turns 118, context start 18k peak 278k, resumes 0, 26 min, units 2.87 M, USD 7.17
- planning_tokens: input 3, cache write 10512, cache read 63613, output 3346
- planning_usage: a17c4af5 "Plan weapons system" 1/9 (tasks 596, 597, 598, 599, 600, 601, 602, 603, 604), units 0.04 M, USD 0.13
- result: Carbine added: ARRCarbine/ARRCarbineBullet (CSV row Carbine, provisional), BP_Carbine/BP_CarbineBullet green tracer, icon T_Icon_carbine (GPT Image 2, 2 of 4 refused by provider policy, critic pick c1), HUD and card mapping, lore line, docs. A1 A2 A3 Ax1 Ax3 Ax4 Ax5 checked (tests RogueRigs.Weapons 31/31, Upgrades 16/16, Integration.StartLoadout, Text 6/6; -game captures task599-05-line). Ax2: HUD slot icon seen in game; card icon checked by test only (level-up screenshots after card picks are never written). Executor over the standard budget (118 turns, 2.87 M): extra capture launches on that screenshot failure and two critic hand-back turns.

## Questions
Decided 2026-11-26 (owner "Je te laisse utiliser chatgpt pour les images, par sur les propositions par défaut et essaye de faire tout par toi même car je ne serais pas là."): every default below is accepted; values provisional, owner 2026-11-26.
- Q1 Values (provisional): MagazineSize 5, Pierce 10 (owner), Damage 60 per bullet, FireRate 0.8 (1.25 s between shots), ReloadTime 3 s, Range 1200 uu, SpreadDeg 0, ProjectileSpeed 4000, crit chance 0.10, crit damage 2.0, aim assist as the burst rifle. Default: ok.

## Subtasks
1. task-599-01-behaviour (vault/reference/tasks/task-599-carbine/task-599-01-behaviour.md) — cpp: Carbine weapon row and class per the decided values.
2. task-599-02-placeholder-blueprint (vault/reference/tasks/task-599-carbine/task-599-02-placeholder-blueprint.md) — bp: Carbine weapon Blueprint and its bullet look (tracer placeholder).
3. task-599-03-icon-image (vault/reference/tasks/task-599-carbine/task-599-03-icon-image.md) — art: 2D icon of the carbine: candidates with GPT Image 2 from the art rules, the executor picks the best with style-guide (no owner pick, owner away), kept file in Art/Source/ and listed in a vault node.
4. task-599-04-icon-in-game (vault/reference/tasks/task-599-carbine/task-599-04-icon-in-game.md) — bp: Import the carbine icon and map it wherever weapon icons are mapped (HUD slot and cards).
5. task-599-05-capture (vault/reference/tasks/task-599-carbine/task-599-05-capture.md) — capture: -game capture of the carbine in play.
6. task-599-06-doc (vault/reference/tasks/task-599-carbine/task-599-06-doc.md) — doc: Gdd node of the carbine under weapons-index with the decided values, and the sys/bp nodes changed.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-599-01-behaviour]] — step 1, cpp.
- [[task-599-02-placeholder-blueprint]] — step 2, bp.
- [[task-599-03-icon-image]] — step 3, art.
- [[task-599-04-icon-in-game]] — step 4, bp.
- [[task-599-05-capture]] — step 5, capture.
- [[task-599-06-doc]] — step 6, doc.
