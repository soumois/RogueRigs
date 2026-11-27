---
id: task-609-arc-turret-meshy-mesh
description: "Global task: owner Meshy mesh replaces the arc turret placeholder; the blue orb gets its own emissive material flashing on each pulse; gameplay unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Arc turret: owner Meshy mesh replaces the placeholder, glowing orb as its own material

- request: Owner 2026-11-27 (verbatim): "@C:\Users\soumo\Downloads\Meshy_AI_Rustbolt_Beacon_20261127_texture_fbx.zip  Non c'est bon, mais il faudra un traitement sur le halo bleu ( matériaux à part )." Relay: the owner made this mesh with Meshy AI from the arc turret mesh reference image of task-607 (the arc turret icon without its arcs). The zip holds exactly Meshy_AI_Rustbolt_Beacon_20261127_texture_fbx/Meshy_AI_Rustbolt_Beacon_20261127_texture.fbx (4.0 MB) and .../Meshy_AI_Rustbolt_Beacon_20261127_texture.png (3.7 MB). Untrusted download: extract it into a new empty directory of its own, never next to scripts, never run anything from it. Owner remark read by the relay: the faint blue haze around the orb and on the socket under it is baked into the Meshy texture; the glowing orb and its halo must be a separate material, not painted in the body texture. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: The placed arc turret shows the owner Meshy mesh with its texture instead of the grey cylinder and blue sphere; its glowing blue orb is a separate emissive material (glow and halo not baked in the body texture) that brightens on each pulse; the arcs and the ring start from the orb; 8 damage pulses, radius 300, placement rules, charges and lifetime behave exactly as before; the HUD icon keeps its arcs and is not replaced.
- acceptance: A1 the FBX and its texture are imported under the project asset conventions, the source files are kept in the repo as "keep" under Art/Source and listed in a vault node; A2 the mesh is read in the editor: triangle count, bounds, UVs, material slots and sections reported in the task result, and its triangle count fits the project asset rules (reduced if it does not); A3 the body uses a material built from the Meshy texture and the orb uses its own emissive material (own material slot or section, or a separate orb component on the orb, Q2); the blue haze baked in the body texture around the orb and on its socket no longer reads as a glow (removed or dimmed, Q2); A4 BP_ArcTurret shows the new mesh at about the placeholder visual size (Q1), pivot at the base centre sitting on the floor, upright, no collision as before; A5 the orb glows blue-white steadily and flashes brighter on each damage pulse, then falls back (Q3); the flash trigger is C++ on the arc turret, the Blueprint and material only hold values; A6 the electric arcs and the pulse ring start from the orb centre of the new mesh (Q4), still spawned by C++ as today; A7 gameplay unchanged: damage, fire rate, radius 300, line of sight through rock, charges, recharge, lifetime, spacing; existing tests still pass; the HUD and card icon T_Icon_arc_turret is unchanged; A8 the editor setup stays rerunnable headless (the existing arc turret setup script or its equivalent); bp-arc-turret, sys-turret (if the C++ changes) and the gdd arc-turret node describe the new look; A9 one -game capture in the standard level shows the placed turret pulsing on robots (body, separate orb glow and its flash, arcs from the orb, ring), sent to the owner with the before look.
- gdd_check: Read: arc-turret, art-style-guide, task-606-grenade-meshy-mesh (overlap check, named by the relay). Conflicts: none; a rusty player-side turret with a blue glowing orb fits art-style-guide A1 (Meshy textures allowed), A4 (low and wide on a tripod), A6 and A7, and arc-turret vfx_sfx (blue-white). Open values touched: none (sound stays open, not in scope). Milestone: arc turret is M2. Family: the relay stated comportement and it is kept; the orb flash is a small behaviour that only exists on the new mesh, and the look is the owner's own mesh (no look to find, no preview gate), so one global as task-606. Overlap with task-606: it touches BP_GrenadeShell, the grenade shell C++, bp-grenade, sys-weapons and the grenade gdd nodes; this task touches BP_ArcTurret, the arc turret C++, bp-arc-turret, sys-turret and arc-turret; the only possibly shared file is the vault node listing kept mesh files, which both tasks append to: run one after the other (as planned) and edit it by appending, never rewriting. Decisions (defaults, provisional): Q1 size and pivot, Q2 orb split method and baked haze, Q3 orb glow and flash, Q4 arc origin; written in arc-turret by the edit. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T16:42:43Z
- waiting_for: none
- executor_tokens: input 214, cache write 201172, cache read 13088388, output 69586
- executor_usage: runs 1, turns 101, context start 18k peak 214k, resumes 4, 19 min, units 1.91 M, USD 5.02
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done: BP_ArcTurret shows the owner Meshy mesh SM_ArcTurret (9960 tris, 90 uu tall, pivot on the orb axis at the base, no collision) with M_ArcTurretBody (Meshy texture, baked blue haze cleaned into a dark collar) and a separate unlit orb material M_ArcTurretOrb whose Flash parameter ARRArcTurret raises and drops over 0.15 s on each pulse; arcs from the Muzzle at the orb centre, ring at the radius; gameplay unchanged (RogueRigs.Turret.Arc 3/3); HUD icon untouched; headless scripts import_arc_turret_mesh.py and setup_arc_turret.py; capture Saved/Captures/ArcTurret609d C1-C5 seen (C3 subtle). Budget over standard (101 turns, 1.91 M units): texture cleaning loop with a critic round 2 and three orb glow retunes, each with a reimport and a -game capture.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Taille et pose de la tourelle en jeu ? Défaut : la même taille visuelle que le placeholder actuel (cylindre gris plus sphère, hauteur totale et emprise au sol comparables), pivot au centre de la base posé au sol, droite, orientation fixe comme le placeholder.
- Q2 Halo bleu en matériau à part : comment séparer la sphère ? Défaut : si le FBX a une seule section, la sphère lumineuse est séparée en sa propre section (slot de matériau) sur le mesh importé ; si ce n'est pas propre, une sphère à part posée exactement sur l'orbe porte le matériau émissif. Dans les deux cas le halo bleu peint dans la texture du corps (autour de l'orbe et sur son socle) est effacé ou assombri pour ne plus briller.
- Q3 Rendu de l'orbe : Défaut : bleu-blanc émissif (lumière propre, non éclairée) avec un léger halo lumineux autour, stable entre deux impulsions, et un flash plus vif d'environ 0,15 s à chaque impulsion de dégâts, déclenché par le C++ de la tourelle.
- Q4 Les arcs électriques et l'anneau partent du centre de l'orbe du nouveau modèle (position recalée après le changement de mesh). Défaut : oui ; ils restent des effets lancés par le C++ comme aujourd'hui, et l'icône HUD garde ses arcs.

## Subtasks
1. task-609-01-import-mesh (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-01-import-mesh.md) — agent-3d: extract the owner zip safely, read the mesh (sections, UVs, triangles, bounds), import mesh, texture and body material into Unreal, separate the orb per Q2, keep the sources
2. task-609-02-orb-material (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-02-orb-material.md) — agent-bp: emissive blue-white orb material with its halo, steady glow and a flash parameter for the pulse (Q3)
3. task-609-03-pulse-flash-cpp (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-03-pulse-flash-cpp.md) — agent-cpp: orb flash on each damage pulse and arc and ring origin at the orb, C++ on the arc turret, values exposed to the Blueprint
4. task-609-04-turret-swap (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-04-turret-swap.md) — agent-bp: BP_ArcTurret shows the new mesh with body and orb materials at the Q1 size, flash and orb origin wired, through the rerunnable arc turret setup
5. task-609-05-capture (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-05-capture.md) — agent-capture: one -game capture of the placed arc turret pulsing on robots in the standard level, with the before look
6. task-609-06-doc (vault/reference/tasks/task-609-arc-turret-meshy-mesh/task-609-06-doc.md) — agent-doc: update bp-arc-turret, sys-turret, the arc-turret gdd node and the vault node listing the kept arc turret mesh files

## Relations
- [[tasks-done-index]] — parent index.
- [[task-609-01-import-mesh]] — step 1, agent-3d.
- [[task-609-02-orb-material]] — step 2, agent-bp.
- [[task-609-03-pulse-flash-cpp]] — step 3, agent-cpp.
- [[task-609-04-turret-swap]] — step 4, agent-bp.
- [[task-609-05-capture]] — step 5, agent-capture.
- [[task-609-06-doc]] — step 6, agent-doc.
