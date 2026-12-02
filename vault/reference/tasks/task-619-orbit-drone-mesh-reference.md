---
id: task-619-orbit-drone-mesh-reference
description: "Global task: one escort drone alone, without the ring, as the image the owner turns into a Meshy mesh; HUD icon unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Single escort drone mesh reference image, without the ring

- request: Owner 2026-12-02, verbatim: "Il me faudrait un modèle de ce robot tout seul, que je te donne le mesh 3D" (sent with an image of the orbit drones weapon: a thin teal ring with three identical small teal robots on it, dome head, side thrusters, rusty details; owner file `C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\e509b1a9-4e10-45c4-8ecb-c11b66de18c3\images\5.png`, not byte-identical to the kept icon source `Art/Source/orbit-drones-icon/20261126-150214-orbit-drones-icon-2.png`). Relay reading: one robot alone, as a clean reference image he feeds to Meshy AI, then he hands the mesh back; same pattern as task-607 and task-608; the image only, the mesh import is a later request. Owner answer 2026-12-02 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3 accepted.
- goal: One image of a single escort drone, the same robot as on the owner image but without the ring and without effects, framed and lit so the owner can use it as the input of an image-to-mesh generation.
- acceptance: A1 exactly one robot in the kept image, whole and uncropped, no ring, no second robot, no part of the ring left; A2 the robot matches the ones on the owner image: dome head, side thrusters, teal/white colours, rust details, proportions, same low-poly style; A3 no thruster flame or glow, motion trail, spark or shadow blob; nozzles stay as solid objects, a lit eye or visor stays as a solid coloured surface; A4 three-quarter front view seen slightly from above, robot centred and filling most of the frame, flat magenta #FF00FF background, plus a keyed transparent PNG of the same image without pink spill; A5 the owner image is copied as keep into `Art/Source/orbit-drones-icon/mesh-reference/`, and the kept image, its keyed copy, its prompt, run log and critic review are there and listed in the orbit-drones gdd node; rejected candidates only in `Saved/Scratch/`; A6 the HUD icon, its source and every Unreal asset are untouched; A7 the owner sees the kept image (markdown link) and gives his go.
- gdd_check: Read orbit-drones (look: HUD and card icon only; vfx_sfx: in-game drones are placeholder white discs), owner-meshy-meshes (the owner Meshy pattern), task-607 and task-608 (named by the request: magenta background plus keyed PNG, mesh-reference folder under the icon source folder, 4 candidates image-to-image, critic, owner go). No conflict and no open value for an image only. The owner image differs by hash from the kept icon source, so it is copied as its own keep file. Not seen in game: no capture subtask. Noted for the later import request, not decided here: the in-game drones are white discs (player-side white) today while this robot is teal. Decision written as a provisional `mesh_reference` line in orbit-drones (edit applied at confirmation). The mesh, its import and its use on the orbit drones Blueprint are not requested and not planned.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-12-02, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-12-02T00:05:30Z
- waiting_for: none
- executor_tokens: input 42, cache write 45639, cache read 888441, output 8613
- executor_usage: runs 1, turns 20, context start 18k peak 59k, resumes 0, 3 min, units 0.19 M, USD 0.58
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Kept c3 of 4 image-to-image candidates (critic: only pass, real three-quarter view): magenta PNG, keyed PNG, owner image, prompt, run log, review in Art/Source/orbit-drones-icon/mesh-reference/, listed in orbit-drones mesh_reference. Owner go 2026-12-02: he made the Meshy mesh Rusty Space Hopper from 20261202-010601-orbit-drone-mesh-reference-3.png (integrated by task-621).

## Questions
Decided 2026-12-02 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-12-02.
- Q1 Vue : un seul robot, en vue trois-quarts de face, légèrement vu du dessus, entier et centré, comme sur l'icône mais sans l'anneau ? Default: oui.
- Q2 Effets : pas de flamme ni de lueur aux propulseurs, pas de traînée ; les propulseurs restent comme objets, l'œil ou la visière lumineuse reste en couleur pleine (comme la sphère de la tourelle à arc). Format : fond magenta #FF00FF uni plus une version PNG détourée pour Meshy, comme les tourelles. Default: oui.
- Q3 Rangement et choix : ton image copiée et gardée dans `Art/Source/orbit-drones-icon/mesh-reference/` avec l'image retenue, son prompt, notée dans le nœud gdd des drones d'escorte ; 4 candidats en GPT Image 2 image-to-image depuis ton image, le critique style-guide choisit, tu vois le résultat et donnes ton go ; l'icône du HUD ne change pas ; si le fournisseur refuse un prompt, pas de reformulation, on t'attend. Default: oui.

## Subtasks
1. task-619-01-mesh-reference-image (vault/reference/tasks/task-619-orbit-drone-mesh-reference/task-619-01-mesh-reference-image.md) — art: Single escort drone without the ring, 4 candidates image-to-image from the owner image, critic pick, keyed copy, kept and listed, owner go

## Relations
- [[tasks-done-index]] — parent index.
- [[task-619-01-mesh-reference-image]] — step 1, art.
