---
id: task-605-turret-launcher-icon-redo
description: "Global task: Redo the turret launcher HUD icon in the style and proportions of the arc turret and flame turret icons, same asset name."
parent: tasks-done-index
kind: task
status: done
---
# Redo the turret launcher icon

- request: Au passage, il faudrait refaire l'icone de la turret launcher, les proportions sont bizzares et les nouvelles icones de tourelles rendent bien par contre. Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2 accepted.
- goal: Replace the turret launcher icon (Art/UI/Icons/T_Icon_turret_launcher.png, texture /Game/RogueRigs/UI/Icons/T_Icon_turret_launcher) with a new one whose proportions and look match the arc turret and flame turret icons the owner likes, keeping the asset name and import so the HUD weapon slot and the new-weapon card keep showing it without any mapping change.
- acceptance: A1 the new icon is made with the same pipeline as the arc and flame turret icons (GPT Image 2 image-to-image, those two icons or their kept candidates as style and proportion reference, magenta background, 4 candidates requested) and the style-guide agent passes and picks one; A2 the picked candidate, its prompt and its review are kept in Art/Source/turret-launcher-icon/, the rejected ones only in Saved/Scratch/; A3 it is keyed and sized like the other icons (keep aspect, longest side 256, no pink spill) to Art/UI/Icons/T_Icon_turret_launcher.png and reimported over the same texture asset, so no change to GetWeaponIcon in WBP_Weapons nor to URRIconSettings; A4 it shows the placed turret in side view with the proportions of the arc and flame turret icons and the turret colours (white, teal, rust, small green barrel accent), side by side with those two icons on a sheet; A5 one in-game frame shows the new icon in its HUD weapon slot, read and not distorted; A6 placeholder-weapon-icons records the redo (source, review, pick, size) and the old 2026-10-12 candidate stays in Art/Source/weapon-icons/ since the arc turret record cites it; A7 a refused prompt from the image provider is never reworded to get around the filter: the executor stops on an owner wait instead.
- gdd_check: Read turret (the weapon: placed laser turret, white + teal + rust, green shots; no icon look recorded) and placeholder-weapon-icons (launcher icon from 2026-10-12, 256 x 170; arc turret 235 x 256 and flame turret 256 x 166 made by GPT Image 2 image-to-image, critic pick, owner away; texture mapping in WBP_Weapons GetWeaponIcon and URRIconSettings). No conflict, no `open` value needed, within the current work. Visuel preview gate (orchestration-protocol step 3): the preview is the candidate set; the owner is away, so Q1 asks whether the style-guide pick stands in for his go, as on the icon tasks 597 to 604. Q2 fixes the subject, written as provisional in turret (edit). No code read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-27T14:10:28Z
- waiting_for: none
- executor_tokens: input 52, cache write 79491, cache read 1421352, output 10927
- executor_usage: runs 1, turns 25, context start 17k peak 79k, resumes 0, 5 min, units 0.30 M, USD 0.90
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. One -game run (L_ArenaM1, 1920x1080, rr.Debug.AddWeapon BP_TurretLauncher then BP_FlameTurretLauncher), 1 launch: C1 seen, new icon in HUD slot 2, not stretched or cropped (Saved/Captures/task-605-launcher-icon/hud_00.png, crop slot-crop-hud.png); C2 seen, same scale as the flame turret icon in slot 3, slightly taller. Comparison with old icon: Saved/Captures/task-605-launcher-icon/compare.png.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Porte d'aperçu : tu es absent, donc le choix du critique style-guide parmi les 4 candidats vaut ton feu vert (comme pour les icônes des tâches 597 à 604), et tu vois l'icône retenue et la planche des candidats dans le rapport final. Default: oui, choix du critique, pas d'attente de ton feu vert.
- Q2 Sujet de l'icône : la tourelle posée (tourelle laser vue de profil sur son pied, blanc + teal + rouille, petit accent vert au canon, sans tir dessiné), dans les proportions des icônes arc turret et flame turret, plutôt que l'arme lanceur elle-même. Default: la tourelle posée, comme décrit.

## Subtasks
1. task-605-01-candidates (vault/reference/tasks/task-605-turret-launcher-icon-redo/task-605-01-candidates.md) — art: Preview: 4 GPT Image 2 candidates of the new turret launcher icon, style-guide pass and pick
2. task-605-02-icon-in-game (vault/reference/tasks/task-605-turret-launcher-icon-redo/task-605-02-icon-in-game.md) — art: Key, size and reimport the picked icon over T_Icon_turret_launcher, record it in placeholder-weapon-icons
3. task-605-03-capture (vault/reference/tasks/task-605-turret-launcher-icon-redo/task-605-03-capture.md) — capture: One -game frame of the HUD weapon slot holding the turret launcher, compared with the old icon

## Relations
- [[tasks-done-index]] — parent index.
- [[task-605-01-candidates]] — step 1, art.
- [[task-605-02-icon-in-game]] — step 2, art.
- [[task-605-03-capture]] — step 3, capture.
