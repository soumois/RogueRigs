---
id: task-608-flame-turret-mesh-reference
description: "Global task: Variant of the flame turret icon with the flame jet removed and the fuel tank in barrel orange, as the image the owner turns into a mesh; the HUD icon is unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Flame turret mesh reference image without flame, barrel-orange fuel tank

- request: Owner 2026-11-27, verbatim, after the arc turret request ("Est-ce que tu pourrais me sans l'electricité ( car ça ne sera pas dans le mesh )", [[task-607-arc-turret-mesh-reference]]), sent with the flame turret icon `Art/UI/Icons/T_Icon_flame_turret.png` (source `Art/Source/flame-turret-icon/20261126-142007-flame-turret-icon-1.png`): "Même chose, sauf que je voudrais la même couleur que le barils pour la partie où il y a l'essence". Relay reading: same variant (remove the effect, here the flame jet from the nozzle, keep the rest, mesh-reference image, no HUD change), except the part holding the fuel recoloured to the explosive barrel colour. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q5, Q6 accepted.
- goal: An image of the flame turret identical to the kept icon source except that the flame is gone and the fuel tank body is the explosive barrel orange, usable by the owner as the input of an image-to-mesh generation.
- acceptance: A1 no flame, flame puff, spark or heat glow is left anywhere in the kept image, the orange nozzle stays as an object; A2 the rounded fuel tank body is the barrel orange (the base colour of `MI_Barrel_body`, the in-game barrel), with its bolts, rust chips and white plates kept; A3 everything else is the same as in the source: tripod, body, white/teal/rust parts, feed pipe, nozzle, proportions and view; A4 same low-poly style and framing as the source, flat magenta #FF00FF background, plus a keyed transparent PNG of the same image without pink spill; A5 the kept image and its prompt (naming the barrel colour value and its source) are in `Art/Source/flame-turret-icon/mesh-reference/` and listed in the flame-turret gdd node, rejected candidates only in `Saved/Scratch/`; A6 `Art/UI/Icons/T_Icon_flame_turret.png` and the Unreal texture are untouched; A7 the owner sees the kept image (markdown link) and gives his go.
- gdd_check: Read flame-turret, barrel, color-code, barrel-asset. Barrel colour: the vault says only "orange" (color-code, barrel); no base colour value of `MI_Barrel_body` is recorded (barrel-asset gives only the fuse blink emissive), so the executor reads it from the barrel material (least invasive way) or the validated source image and records it in the flame-turret mesh_reference line and the prompt. Conflict reported as Q6: turrets are white + teal + rust in color-code and orange means "explodes" (readability-rules); a barrel-orange tank is a deviation, default accepted as owner choice and written as a color-code exception (edits applied at confirmation). No open value needed. Not a HUD change, no capture subtask; the mesh itself, its import and its use on BP_FlameTurret are not requested.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T16:26:18Z
- waiting_for: none
- executor_tokens: input 52, cache write 127313, cache read 1187852, output 11528
- executor_usage: runs 1, turns 24, context start 17k peak 71k, resumes 1, 18 min, units 0.34 M, USD 1.10
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Owner go 2026-11-27 (implied: he built his Meshy mesh from this image and asked only for the top to pivot like the turret). Kept c1 of 4 image-to-image candidates (none refused; critic passed all four, picked c1): magenta PNG, keyed PNG (0 pink spill), prompt, run log and review in Art/Source/flame-turret-icon/mesh-reference/; flame-turret mesh_reference lists them with barrel orange #FF6A00 read read-only from MI_Barrel_body (linear 1.0/0.1441/0.0); rejects in Saved/Scratch/task-608/; Art/UI/Icons and Content untouched.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q5 « La partie où il y a l'essence » = le gros réservoir arrondi à gauche (aujourd'hui teal), qui passe en orange baril ; on garde dessus ses boulons, éclats de rouille et plaques blanches ; la buse orange, le tuyau et le reste ne changent pas ; la flamme disparaît. Mêmes règles que Q2 à Q4 de la tourelle à arc (format, HUD inchangé, rangement dans `Art/Source/flame-turret-icon/mesh-reference/`, 4 candidats, critique, ton go). Default: oui.
- Q6 Le code couleur réserve l'orange à « explose » (baril) et met les tourelles en blanc + teal + rouille : un réservoir orange baril est un écart, logique pour de l'essence. On le note comme exception voulue dans le code couleur ? Default: oui, exception notée.

## Subtasks
1. task-608-01-mesh-reference-image (vault/reference/tasks/task-608-flame-turret-mesh-reference/task-608-01-mesh-reference-image.md) — art: Flame turret icon variant without flame, fuel tank in barrel orange, 4 candidates image-to-image, critic pick, keyed copy, kept and listed, owner go

## Relations
- [[tasks-done-index]] — parent index.
- [[task-608-01-mesh-reference-image]] — step 1, art.
