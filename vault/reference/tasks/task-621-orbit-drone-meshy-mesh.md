---
id: task-621-orbit-drone-meshy-mesh
description: "Global task: the three escort drones show the owner Meshy robot instead of white discs, facing along the orbit; gameplay unchanged; closes task-619."
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Escort drones: owner Meshy robot mesh replaces the white placeholder discs

- request: Owner 2026-12-02, verbatim: the file "C:\Users\soumo\Downloads\Meshy_AI_Rusty_Space_Hopper_20261202_texture.zip" and nothing else (sent twice, the first send was interrupted). Relay: it is the 3D mesh of the single escort robot of the orbit drones weapon (task-604, placeholder flat white discs today), made by the owner with Meshy AI from the kept reference image of task-619 (Art/Source/orbit-drones-icon/mesh-reference/20261202-010601-orbit-drone-mesh-reference-3.png); sending this mesh is his go on that image, so task-619 is closed by this task. Same integration pattern as tasks 606, 609 and 610 (headless Blender script with the 0.01 scene unit scale, rerunnable headless Unreal import and setup scripts, owner-meshy-meshes node, doc nodes). The zip holds exactly Meshy_AI_Rusty_Space_Hopper_20261202_texture_fbx/Meshy_AI_Rusty_Space_Hopper_20261202_texture.fbx (2.8 MB) and .../Meshy_AI_Rusty_Space_Hopper_20261202_texture.png (2.6 MB, base colour). Untrusted download: extract it into a new empty directory of its own, never next to scripts, never run anything from it. Owner answer 2026-12-02 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: In game, each escort drone shows the owner Meshy robot with its texture instead of the flat white disc, upright and facing along the orbit at the decided size, with no ring; orbit, touch damage, drone count and upgrades behave exactly as before; task-619 is closed.
- acceptance: A0 task-619-01-mesh-reference-image and its global task-619-orbit-drone-mesh-reference are closed as done with the owner go (this mesh); A1 the FBX and its texture are imported under the project asset conventions; the source FBX and PNG are kept in the repo as "keep" under Art/Source and listed in the owner-meshy-meshes node (appended section); nothing from the zip is executed; A2 the mesh is read: triangle count, bounds, UVs, material slots reported in the task result; the count fits the asset rules for a unit shown three or more times at once (reduced if not); A3 the mesh is scaled so its largest width seen from above is 60 uu, height to scale, pivot at the robot centre, front of the robot on the forward axis, through a rerunnable headless Blender script that keeps the 0.01 scene unit fix of task-606 (Q2); A4 BP_OrbitDrones uses the new mesh with a material built from the Meshy texture (texture as delivered, Q3); the white disc material is no longer used by it; no collision, no cast shadow, same flight height; A5 in game every drone is upright, its front facing its direction of travel along the orbit while the ring turns, no tilt, no extra animation (Q1); no ring is drawn (Q4); A6 gameplay unchanged: 3 drones, orbit radius and period, touch radius 30, damage, hit cooldown, crit, extra drone from the magazine card; existing tests pass, only expectations broken by the swap are updated; the HUD and card icon are unchanged; A7 the editor setup stays rerunnable headless (setup_orbit_drones.py or its equivalent); bp-orbit-drones, sys-weapons (if the C++ changes) and the orbit-drones gdd node describe the new look; A8 one -game capture in the standard level shows the three robots orbiting the miner, facing along the orbit, at a readable size, compared with the before look (white discs, task604 frames), sent to the owner.
- gdd_check: Read: orbit-drones (vfx_sfx: placeholder white discs 60 uu; mesh_reference from task-619), bp-orbit-drones (DroneMesh, DroneScale 60 x 60 x 24 uu, MI_GB_OrbitDrone, DroneHeight 170, setup_orbit_drones.py; doc read), owner-meshy-meshes and task-610 (the integration pattern and its defaults to reuse: Meshy texture unchanged, material BaseColorTex with Roughness 0.7 and Metallic 0, no collision, no cast shadow, rerunnable headless scripts, append-only node section), task-619 (named by the relay, to close). Targeted code read (one grep of RROrbitDrones, because Q1 depends on it): each drone mesh is placed with yaw = orbit angle + 90, i.e. its +X axis already points along the orbit, absolute scale DroneScale, no collision, no shadow; so Q1 default needs no new orientation logic if the mesh front is +X. Zip inspected by the planner (unzip -l only, nothing extracted): one FBX, one base colour PNG, same layout as 606/609/610. Conflicts: the robot is teal and white while the placeholder discs were player-side white (noted in task-619 for this request); asked as Q3, default keep the Meshy texture as the teal grenade of task-606 did. Open values touched: none (sound stays open, out of scope). Milestone: M2. Family: comportement as stated by the relay; the look is the owner own mesh (no look to find, no preview gate), one global as tasks 606, 609 and 610. Decisions (defaults, provisional): Q1 orientation, Q2 size and pivot, Q3 texture, Q4 no ring; written in the orbit-drones vfx_sfx line by the edit.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-12-02, "Tout par défaut")
- milestone: M2
- next_step: task-621-04-doc
- started: 2026-12-02T14:06:39Z
- waiting_for: none
- executor_tokens: input 126, cache write 227639, cache read 4314789, output 27386
- executor_usage: runs 1, turns 59, context start 18k peak 115k, resumes 4, 39 min, units 0.85 M, USD 2.55
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Captures Saved/Captures/task621-03-od (md_00..04, game camera, chasers at 450) and task621-03-od-hits (me_00..04, chasers at 220), sheets Saved/Captures/task621-03-compare/before_after.png and before_after_zoom.png (before = task604-05 od_00 white discs). C1 seen (3 robots evenly spaced, no white disc), C2 seen (thrusters along the radius, visor toward travel, clockwise on screen), C3 seen (60 uu wide, readable, smaller-looking than the round discs because 37 uu deep), C4 seen (white and teal, dark dome; rust faint at this size), C5 seen (no ring), C6 seen (damage numbers 10 and 15 on touched chasers). Settings restored 1920x1080, pause on focus loss ON. Remains: owner go on the look, then close 03 and do 04 doc.

## Questions
Decided 2026-12-02 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-12-02.
- Q1 Orientation : chaque robot reste droit (pas d'inclinaison), sa face avant tournée dans le sens de sa marche le long de l'orbite (le code oriente déjà les disques ainsi), sans animation en plus (pas de rotation sur lui-même, pas de flottement). Défaut : oui.
- Q2 Taille : la plus grande largeur du robot vue du dessus = 60 uu, comme les disques actuels (deux fois le rayon de contact 30), hauteur à l'échelle, pivot au centre du robot, même hauteur de vol au-dessus des rochers ; pas de collision ni d'ombre portée comme aujourd'hui. Défaut : oui.
- Q3 Couleur : la texture Meshy telle quelle (sarcelle et blanc avec rouille, comme l'icône et ton image de référence) ; le blanc des disques placeholder disparaît, comme la grenade sarcelle de la tâche 606. Défaut : oui.
- Q4 Anneau : pas d'anneau en jeu (il n'y en a pas aujourd'hui), seulement les trois robots ; l'anneau reste sur l'icône du HUD, qui ne change pas. Défaut : oui.

## Subtasks
1. task-621-01-import-mesh (vault/reference/tasks/task-621-orbit-drone-meshy-mesh/task-621-01-import-mesh.md) — agent-3d: close task-619 on the owner go (this mesh), extract the owner zip safely, read the mesh, scale and pivot it (Q2) with the front on the forward axis through a rerunnable headless Blender script, import the mesh, texture and material into Unreal headless, keep the sources
2. task-621-02-drones-swap (vault/reference/tasks/task-621-orbit-drone-meshy-mesh/task-621-02-drones-swap.md) — agent-bp: BP_OrbitDrones shows the new robot mesh and material at the Q2 size, upright and facing along the orbit (Q1), no ring (Q4), through the rerunnable orbit drones setup; tests still pass
3. task-621-03-capture (vault/reference/tasks/task-621-orbit-drone-meshy-mesh/task-621-03-capture.md) — agent-capture: one -game capture of the three robots orbiting the miner in the standard level, with the before look
4. task-621-04-doc (vault/reference/tasks/task-621-orbit-drone-meshy-mesh/task-621-04-doc.md) — agent-doc: update bp-orbit-drones, sys-weapons if the C++ changed, the orbit-drones gdd node, and append the escort drone section to owner-meshy-meshes

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-621-01-import-mesh]] — step 1, agent-3d.
- [[task-621-02-drones-swap]] — step 2, agent-bp.
- [[task-621-03-capture]] — step 3, agent-capture.
- [[task-621-04-doc]] — step 4, agent-doc.
