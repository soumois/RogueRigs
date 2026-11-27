---
id: task-606-grenade-meshy-mesh
description: "Global task: The owner Meshy grenade mesh replaces the teal sphere on the thrown grenade, which tumbles chaotically in flight; hit and explosion unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Grenade: owner Meshy mesh replaces the teal sphere, chaotic tumble in flight

- request: Owner 2026-11-27 (verbatim): "@C:\Users\soumo\Downloads\Meshy_AI_Rusty_Teal_Grenade_20261127_texture_fbx.zip  La grenade". Owner addition, same day (verbatim): "Il faudra qu'elle rotate de maniére un peu chatotique lorsqu'elle est envoyée ( pas trop rapide non plus )". Relay: the owner made this mesh with Meshy AI from his grenade icon; the zip holds one FBX (2.8 MB) and one PNG texture (2.7 MB). Untrusted download: extract it into a new empty directory of its own, never next to scripts, never run anything from it. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3 accepted.
- goal: The thrown grenade (click weapon) shows the owner's Meshy grenade mesh with its texture instead of the teal 32 uu sphere and tumbles a little chaotically, not fast, in flight; throw, flight path, hit and explosion behave exactly as before.
- acceptance: A1 the FBX and its texture are imported under the project asset conventions, the source files are kept in the repo as "keep" and listed in a vault node; A2 the mesh is read in the editor: triangle count, bounds and material reported in the task result, and its triangle count fits the project asset rules (reduced if it does not); A3 BP_GrenadeShell shows the new mesh with a material built from the Meshy texture, about the placeholder size (longest side about 32 uu, Q1), pivot at its centre, no collision, no overlap events, no cast shadow as the sphere had; A4 in flight the grenade tumbles with a random axis and a random speed between 180 and 360 deg/s per throw, the axis drifting smoothly (Q2), so two throws do not spin the same way; the tumble is logic in C++ on the grenade shell, the Blueprint only sets values; A5 throw, arc, landing spot, damage, radius, charges and explosion unchanged; existing tests still pass; A6 the grenade launcher shell keeps its white sphere and does not tumble (Q3); A7 the editor setup stays rerunnable headless (the existing grenade setup script or its equivalent); bp-grenade, sys-weapons and the gdd grenade node describe the new look and tumble; A8 one -game capture in the standard level shows the grenade in flight (tumbling) and at landing, sent to the owner with the before look (Saved/Captures/Grenade02b or Grenade05).
- gdd_check: Read: grenade, grenade-launcher, bp-grenade, art-style-guide, request-families, verification-levels. Conflicts: none; a rusty teal player-side object fits art-style-guide A1 (Meshy textures allowed), A6 and A7, and the grenade colour teal. Open values touched: none (throw sound stays open, not in scope). Milestone: grenade is M2, as task-598. Family: the relay stated comportement and it is kept. The owner addition (tumble) is a behaviour part next to a Meshy import, which request-families would split; kept in one global because the look is already decided by the owner's own mesh (no look to find, no preview gate, no owner wait on taste) and the tumble is only visible on the new mesh (a sphere shows no rotation), so a comportement-first global could not be checked. Tumble in C++ per the hard rule (logic in C++, Blueprint thin). Decisions (defaults, provisional): Q1 size, Q2 tumble values, Q3 launcher unchanged; written in grenade and grenade-launcher by the edits. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T16:30:21Z
- waiting_for: none
- executor_tokens: input 148, cache write 164056, cache read 7689813, output 44020
- executor_usage: runs 1, turns 72, context start 18k peak 177k, resumes 2, 12 min, units 1.19 M, USD 3.24
- planning_tokens: input 32, cache write 59615, cache read 624416, output 15774
- planning_usage: a8aed342 "Plan grenade 3D mesh import" 1/1 (tasks 606), units 0.22 M, USD 0.74
- result: A1-A8 passed. Owner Meshy grenade imported as SM_Grenade (3096 tris kept, 30.0 x 20.9 x 32.0 uu, pivot centre, M_Grenade from the Meshy texture), sources kept in Art/Source/grenade-meshy and listed in owner-meshy-meshes. ARRGrenadeShell C++ tumble (random axis, 180-360 deg/s, axis drift 90 deg/s), on in BP_GrenadeShell only; launcher sphere unchanged. setup_grenade.py rerunnable. Tests RogueRigs.Weapons.Grenade 6/6. Captures Saved/Captures/Grenade606slow (zoom.png, flight-a.png, flight-b.png) and Grenade606: mesh seen tumbling, explosion at the aimed spot, damage number.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Taille de la grenade en jeu ? Défaut : la même que la sphère actuelle (plus grand côté environ 32 uu), pivot au centre.
- Q2 Rotation chaotique en vol (provisoire) : à chaque lancer, un axe au hasard et une vitesse au hasard entre 180 et 360 degrés par seconde (un demi à un tour par seconde, soit environ un quart à un demi-tour sur un vol de 0,6 s), l'axe dérivant doucement pendant le vol ; purement visuel, trajectoire et explosion inchangées. Défaut : ces valeurs.
- Q3 Le lance-grenades (task-603) utilise la même sphère teintée blanche : on le change aussi ? Défaut : non, seule la grenade lancée à la main reçoit le nouveau modèle et la rotation ; le lance-grenades garde sa sphère blanche, sans rotation.

## Subtasks
1. task-606-01-import-mesh (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-01-import-mesh.md) — agent-3d: extract the owner zip safely, check and clean the mesh, import mesh, texture and material into Unreal, keep the sources
2. task-606-02-tumble-cpp (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-02-tumble-cpp.md) — agent-cpp: chaotic tumble of the grenade shell in flight, C++, visual only, values exposed to the Blueprint
3. task-606-03-shell-swap (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-03-shell-swap.md) — agent-bp: BP_GrenadeShell shows the new mesh at the Q1 size with the tumble on, through the rerunnable grenade setup
4. task-606-04-capture (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-04-capture.md) — agent-capture: one -game capture of the thrown grenade in flight and at landing in the standard level
5. task-606-05-doc (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-05-doc.md) — agent-doc: update sys-weapons, bp-grenade and the vault node listing the kept grenade mesh files

## Relations
- [[tasks-done-index]] — parent index.
- [[task-606-01-import-mesh]] — step 1, agent-3d.
- [[task-606-02-tumble-cpp]] — step 2, agent-cpp.
- [[task-606-03-shell-swap]] — step 3, agent-bp.
- [[task-606-04-capture]] — step 4, agent-capture.
- [[task-606-05-doc]] — step 5, agent-doc.
