---
id: task-610-flame-turret-meshy-mesh
description: "Global task: The owner Meshy flame turret mesh replaces the grey cube and orange nozzle; split into a fixed tripod base and a top that turns toward the target, flame from the nozzle tip; gameplay unchanged."
parent: tasks-to-do-index
kind: task
status: in-progress
---
# Flame turret: owner Meshy mesh replaces the placeholder, top turns toward the target

- request: Owner 2026-11-27 (verbatim): "@C:\Users\soumo\Downloads\Meshy_AI_Rusty_Paint_Cannon_20261127_texture_fbx.zip  Le lance flamme tourelle, il faudra juste faire comme la tourelle, faire que le haut puisse pivoter." Relay: the owner made this mesh with Meshy AI from the flame turret mesh reference image of task-608 (Art/Source/flame-turret-icon/mesh-reference/: the flame turret icon without its flame, fuel tank in barrel orange #FF6A00). The zip holds exactly Meshy_AI_Rusty_Paint_Cannon_20261127_texture_fbx/Meshy_AI_Rusty_Paint_Cannon_20261127_texture.fbx (4.4 MB) and .../Meshy_AI_Rusty_Paint_Cannon_20261127_texture.png (4.0 MB). Untrusted download: extract it into a new empty directory of its own, never next to scripts, never run anything from it. Relay reading of "comme la tourelle, faire que le haut puisse pivoter": like the existing turrets (the placed turret and the flame turret placeholder already turn a head), the top of the new mesh pivots toward its target while the base stays fixed. The HUD icon T_Icon_flame_turret is not replaced (it keeps its flame). The orange tank is a deliberate colour-code exception (owner 2026-11-27). Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: The placed flame turret shows the owner Meshy mesh with its texture instead of the grey cube and orange cylinder nozzle; the mesh is split into a fixed tripod base and a top (tank, pipe, nozzle) that turns in place around the vertical axis toward the locked robot; the flame puffs start at the nozzle tip of the new mesh and follow the turn; placement, 2 charges, 10 s recharge, 12 s lifetime, lock on the nearest robot within 350 and cone damage behave exactly as before.
- acceptance: A1 the FBX and its texture are imported under the project asset conventions; the source FBX and PNG are kept in the repo as "keep" under Art/Source and listed in a vault node; nothing from the zip is executed; A2 the mesh is read: triangle count, bounds, UVs, material slots reported in the task result, triangle count within the project asset rules (reduced if not); A3 the mesh is split into two static meshes (Q2): a base (tripod) with its pivot at the floor centre and a top (everything above the tripod) with its pivot on the vertical rotation axis at the junction, so the top turns in place without drifting off the tripod; both use a material built from the Meshy texture, orange tank kept; A4 BP_FlameTurret shows the base fixed and the top on the turning head, at about the placeholder visual size (Q1), upright, nozzle forward along the aim, no collision and no cast shadow as before; the grey cube and orange cylinder are gone from it; A5 the top turns smoothly toward the locked robot and follows it as today, yaw only (Q3); A6 the flame puffs (cone apex) start at the nozzle tip of the new mesh and stay there while the top turns (Q4); A7 gameplay unchanged: placement rules, charges, recharge, lifetime, lock range 350, cone ticks and damage; existing tests still pass (only expectations broken by the swap are updated); the HUD and card icon T_Icon_flame_turret is unchanged; the shared material MI_GB_ArcTurretBody is not deleted or changed by this task; A8 the editor setup stays rerunnable headless (the existing flame turret setup script or its equivalent); bp-flame-turret, sys-turret (if the C++ changes) and the gdd flame-turret node describe the new look; A9 one -game capture in the standard level shows the placed turret turning toward robots with the flame from the nozzle, sent to the owner with the before look.
- gdd_check: Read: flame-turret, bp-flame-turret (to know the placeholder size, the turning HeadPivot and the Muzzle cone apex already in place: a doc read, no code read), task-609-arc-turret-meshy-mesh (overlap check, named by the relay). Conflicts: none; the orange tank deviation is already decided in flame-turret mesh_reference (owner 2026-11-27, task-608); the head turning toward the target is already the flame-turret targeting rule, so "faire que le haut puisse pivoter" is the same rule on the new mesh, not new gameplay. Open values touched: none (sound stays open, not in scope). Milestone: M2. Family: comportement as stated by the relay; the look is the owner own mesh (no look to find, no preview gate), one global as tasks 606 and 609. Overlap: task-606 (grenade) and task-609 (arc turret) run one after the other in other executors; the only shared files are the vault node listing kept mesh files (append, never rewrite) and MI_GB_ArcTurretBody, which the placeholder flame base shares with the arc turret (this task stops using it on BP_FlameTurret and leaves it as is). Tasks 606, 608 and 609 are not modified. Decisions (defaults, provisional): Q1 size and pose, Q2 split, Q3 turning, Q4 flame origin; written in flame-turret by the edit.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: task-610-02-turret-swap
- started: 2026-11-27T17:02:14Z
- waiting_for: none
- executor_tokens: input 54, cache write 90614, cache read 1825650, output 22625
- executor_usage: runs 1, turns 27, context start 18k peak 104k, resumes 0, 4 min, units 0.41 M, USD 1.27
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: open

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Taille et pose de la tourelle en jeu ? Défaut : la même taille visuelle que le placeholder actuel (base d'environ 56 uu de large, buse vers 50 uu de haut), pivot de la base au centre posé au sol, droite, buse orientée vers l'avant de la visée ; texture Meshy telle quelle, réservoir orange gardé.
- Q2 Découpe du modèle : Défaut : le FBX est coupé (Blender en headless si besoin) en deux meshes, la base (trépied) fixe et le haut (réservoir, tuyau, buse, tout ce qui est au-dessus du trépied) qui tourne ; le pivot du haut est sur l'axe vertical à la jonction trépied/haut, pour qu'il tourne sur place ; les deux gardent la texture Meshy.
- Q3 Rotation du haut : Défaut : comme la tête du placeholder aujourd'hui, rotation horizontale seulement (pas d'inclinaison), même vitesse et même suivi de la cible verrouillée ; la base ne bouge jamais.
- Q4 Départ de la flamme : Défaut : les bouffées partent du bout de la buse du nouveau modèle (point de départ recalé sur le haut qui tourne) et suivent la rotation ; le rendu de la flamme ne change pas, l'icône HUD garde sa flamme.

## Subtasks
1. task-610-01-import-split-mesh (vault/reference/tasks/task-610-flame-turret-meshy-mesh/task-610-01-import-split-mesh.md) — agent-3d: extract the owner zip safely, read the mesh, split it into a fixed base and a turning top with their pivots (Q2), import both meshes, the texture and the body material into Unreal, keep the sources
2. task-610-02-turret-swap (vault/reference/tasks/task-610-flame-turret-meshy-mesh/task-610-02-turret-swap.md) — agent-bp: BP_FlameTurret shows the base fixed and the top on the turning head at the Q1 size, flame apex at the new nozzle tip (Q4), through the rerunnable flame turret setup
3. task-610-03-capture (vault/reference/tasks/task-610-flame-turret-meshy-mesh/task-610-03-capture.md) — agent-capture: one -game capture of the placed flame turret turning toward robots with the flame, in the standard level, with the before look
4. task-610-04-doc (vault/reference/tasks/task-610-flame-turret-meshy-mesh/task-610-04-doc.md) — agent-doc: update bp-flame-turret, sys-turret if the C++ changed, the flame-turret gdd node and the vault node listing the kept mesh files

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-610-01-import-split-mesh]] — step 1, agent-3d.
- [[task-610-02-turret-swap]] — step 2, agent-bp.
- [[task-610-03-capture]] — step 3, agent-capture.
- [[task-610-04-doc]] — step 4, agent-doc.
