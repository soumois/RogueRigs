---
id: task-606-grenade-meshy-mesh
description: "Global task: the owner Meshy grenade mesh replaces the teal sphere on the thrown grenade; hit and explosion unchanged."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Grenade: owner Meshy mesh replaces the teal sphere

- request: Owner 2026-11-27 (verbatim): "@C:\Users\soumo\Downloads\Meshy_AI_Rusty_Teal_Grenade_20261127_texture_fbx.zip  La grenade". Relay: the owner made this mesh with Meshy AI from his grenade icon; the zip holds one FBX (2.8 MB) and one PNG texture (2.7 MB). Untrusted download: extract it into a new empty directory of its own, never next to scripts, never run anything from it.
- goal: The thrown grenade (click weapon) shows the owner's Meshy grenade mesh with its texture instead of the teal 32 uu sphere, in flight and up to the explosion; throw, flight, hit and explosion behave exactly as before.
- acceptance: A1 the FBX and its texture are imported under the project asset conventions, the source files are kept in the repo as "keep" and listed in a vault node; A2 the mesh is read in the editor: triangle count, bounds and material reported in the task result, and its triangle count fits the project asset rules (reduced if it does not); A3 BP_GrenadeShell shows the new mesh with a material built from the Meshy texture, about the placeholder size (longest side about 32 uu), pivot at its centre, no collision, no overlap events, no cast shadow as the sphere had; A4 the grenade tumbles in flight about 2 turns per second as a visual only (Q2); A5 throw, arc, landing spot, damage, radius, charges and explosion unchanged (no C++ gameplay change); A6 the grenade launcher shell keeps its white sphere (Q3); A7 the editor setup stays rerunnable headless (the existing grenade setup script or its equivalent) and bp-grenade plus the gdd grenade node describe the new look; A8 one -game capture in the standard level shows the grenade in flight and at landing, sent to the owner with the before look (Saved/Captures/Grenade02b or Grenade05).
- gdd_check: Read: grenade, grenade-launcher, bp-grenade, art-style-guide, color-code (by gloss, not opened), request-families, verification-levels. Conflicts: none; a rusty teal player-side object fits art-style-guide A1 (Meshy textures allowed), A6 and A7, and the grenade colour teal. Open values touched: none (throw sound stays open, not in scope). Milestone: grenade is M2, same as task-598. Family: the relay stated comportement; request-families counts a Meshy mesh import as a visual part, but the request holds no behaviour change (only a cosmetic tumble), so there is no split and the stated family is kept; the look is decided by the owner's own mesh, so no preview gate, the final capture goes to the owner. Decisions (defaults): Q1 size, Q2 tumble, Q3 launcher unchanged; written in grenade and grenade-launcher by the edits. No code read.
- verification_level: standard
- family: comportement
- confirmed_by_owner: no (plan and questions handed back 2026-11-27)
- milestone: M2
- next_step: task-606-01-import-mesh
- started: open
- waiting_for: Owner answers to Q1-Q3 (size, tumble in flight, grenade launcher shell).
- result: open

## Questions
Asked 2026-11-27, each with a default; open until the owner answers.
- Q1 Taille de la grenade en jeu ? Défaut : la même que la sphère actuelle (plus grand côté environ 32 uu), pivot au centre.
- Q2 Rotation en vol ? Défaut : oui, la grenade tourne sur elle-même en vol (environ 2 tours par seconde), purement visuel, sans changer la trajectoire ni l'explosion.
- Q3 Le lance-grenades (task-603) utilise la même sphère teintée blanche : on le change aussi ? Défaut : non, seul la grenade lancée à la main reçoit le nouveau modèle ; le lance-grenades garde sa sphère blanche.

## Subtasks
1. task-606-01-import-mesh (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-01-import-mesh.md) — agent-3d: extract the owner zip safely, check and clean the mesh (scale, pivot, orientation, triangle count), import mesh, texture and material into Unreal, keep the sources in Art/Source
2. task-606-02-shell-swap (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-02-shell-swap.md) — agent-bp: BP_GrenadeShell shows the new mesh at the Q1 size with the Q2 tumble in flight, through the rerunnable grenade setup
3. task-606-03-capture (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-03-capture.md) — agent-capture: one -game capture of the thrown grenade in flight and at landing in the standard level
4. task-606-04-doc (vault/reference/tasks/task-606-grenade-meshy-mesh/task-606-04-doc.md) — agent-doc: update bp-grenade and the vault node listing the kept grenade mesh files

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-606-01-import-mesh]] — step 1, agent-3d.
- [[task-606-02-shell-swap]] — step 2, agent-bp.
- [[task-606-03-capture]] — step 3, agent-capture.
- [[task-606-04-doc]] — step 4, agent-doc.
