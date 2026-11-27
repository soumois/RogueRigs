---
id: task-607-arc-turret-mesh-reference
description: "Global task: Variant of the arc turret icon with the electric arcs removed, as the image the owner turns into a mesh; the HUD icon is unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Arc turret mesh reference image without electricity

- request: Owner 2026-11-27, verbatim: "Est-ce que tu pourrais me sans l'electricité ( car ça ne sera pas dans le mesh )" (sent with the current arc turret icon `Art/UI/Icons/T_Icon_arc_turret.png`, source `Art/Source/arc-turret-icon/20261126-091506-arc-turret-icon-1.png`; relay reading: give me this image without the electricity, because the electricity will not be in the mesh; he makes the mesh himself from the image, as for the grenade with Meshy). Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4 accepted.
- goal: An image of the arc turret identical to the kept icon source except that every electric arc and spark is gone, usable by the owner as the input of an image-to-mesh generation.
- acceptance: A1 no electric arc, spark, lightning bolt or electric glow streak is left anywhere in the kept image; A2 the turret is the same as in the source: body, wide low tripod, two raised arms, white/teal/rust colours and wear, proportions and view; A3 the glowing blue orb held by the arms is still there as a solid object (only the arcs around it removed); A4 same low-poly style and framing as the source, flat magenta #FF00FF background, plus a keyed transparent PNG of the same image without pink spill; A5 the kept image and its prompt are in `Art/Source/arc-turret-icon/mesh-reference/` and listed in the arc-turret gdd node, rejected candidates only in `Saved/Scratch/`; A6 `Art/UI/Icons/T_Icon_arc_turret.png` and the Unreal texture are untouched; A7 the owner sees the kept image (markdown link) and gives his go.
- gdd_check: Read arc-turret (icon line, vfx_sfx: arcs are the pulse VFX, so removing them from a mesh reference is consistent) and placeholder-weapon-icons (source, generation method of the arc turret icon). No conflict, no open value needed. Not a HUD change, so no capture subtask. Decision written as provisional `mesh_reference` line in arc-turret (edit applied at confirmation). The mesh itself, its import and its use on BP_ArcTurret are not requested and not planned.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T16:05:48Z
- waiting_for: none
- executor_tokens: input 52, cache write 118497, cache read 975223, output 9458
- executor_usage: runs 1, turns 24, context start 17k peak 60k, resumes 1, 9 min, units 0.29 M, USD 0.98
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Owner go 2026-11-27 ("Non c'est bon, mais il faudra un traitement sur le halo bleu ( matériaux à part )."). Kept c1 of 4 image-to-image candidates (none refused, 24 credits; critic passed all four, picked c1): magenta PNG, keyed transparent PNG (0 pink spill), prompt, run log and review in Art/Source/arc-turret-icon/mesh-reference/, arc-turret mesh_reference line lists them; rejects in Saved/Scratch/task-607/; Art/UI/Icons and Content untouched. The faint blue haze on the socket under the orb stays in the image on purpose: the owner will handle it as a separate material in the 3D mesh (another task).

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 La sphère bleue lumineuse tenue par les bras : on la garde (seuls les éclairs autour disparaissent) ? Default: oui, on garde la sphère, on retire uniquement les arcs et étincelles.
- Q2 Format : même style low-poly, même vue et même cadrage que l'icône actuelle, fond magenta #FF00FF uni, plus une version PNG détourée (fond transparent) pour Meshy ? Default: oui, les deux fichiers.
- Q3 Cette image sert seulement de référence pour le mesh : l'icône du HUD garde ses éclairs et n'est pas remplacée, aucune texture réimportée ? Default: oui, le HUD ne change pas.
- Q4 Rangement et choix : image gardée dans `Art/Source/arc-turret-icon/mesh-reference/` avec son prompt, notée dans le nœud gdd de la tourelle à arc ; 4 candidats en GPT Image 2 image-to-image à partir de l'icône actuelle, le critique style-guide choisit, tu vois le résultat et donnes ton go à la fin ; si le fournisseur refuse un prompt, pas de reformulation, on t'attend. Default: oui.

## Subtasks
1. task-607-01-mesh-reference-image (vault/reference/tasks/task-607-arc-turret-mesh-reference/task-607-01-mesh-reference-image.md) — art: Arc turret icon variant without electric arcs, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go

## Relations
- [[tasks-done-index]] — parent index.
- [[task-607-01-mesh-reference-image]] — step 1, art.
