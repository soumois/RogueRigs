---
id: task-573-itchio-trailer-v2
description: "Global task: new 16:9 itch.io trailer cut from the 2026-11-20 run, after the old trailer, with the existing end-card art; method in the vault."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# New itch.io trailer cut from the 2026-11-20 run

- request: « Il faudrait refaire un trailer du jeu pour itch.io, peut être aussi une vidéo différente pour les instagram et tiktok. ( la run vidéo 1 ) Je te remets en vidéo 2 le trailer que tu avais fait ( en guise d'exemple ) » Vidéo 1 (run source, recorded 2026-11-20, about 452 MB): C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4. Vidéo 2 (old itch.io trailer, example, 2026-11-14, about 59 MB): C:/Users/soumo/Videos/RogueRigs_itchio_trailer.mp4. Relay: family gros morceau (two deliverables).
- goal: A new 16:9 itch.io trailer of Rogue Rigs, cut from video 1 (the run of 2026-11-20) only, in the spirit of video 2 (old trailer: rhythm, structure, end card), and the way it was made written in the vault so the next trailer can be redone.
- acceptance: A1 One MP4 (H.264 + AAC) at 1920 x 1080, 16:9, frame rate of the source run, duration per Q1, delivered where Q5 says; the old trailer file is left untouched. A2 Every gameplay frame comes from video 1; no desktop, recorder overlay, cursor-only or loading black frame from the recording is visible; the in-game HUD stays as recorded. A3 Structure: a hook in the first 3 seconds (the most intense moment of the run), then a montage that rises in intensity, then the end card; texts and sound per Q3 and Q4. A4 End card: the retained key art Art/Source/itch-trailer-endcard/20261114-003551-itch-trailer-endcard-1.png with "ROGUE RIGS" and "PLAY NOW ON ITCH.IO" on its empty left side, held long enough to read (at least 3 s). A5 Audio has no clipping, and fades in and out; no audible cut click. A6 The montage is reproducible: the cut list and the command or script that renders it are kept in the repo (labelled keep), and a vault node describes the method, sources, cut list and end card. One owner review round is included: a first cut is shown (file path + frame sheet), his corrections are applied, the final file needs his go.
- gdd_check: Nodes read: art-prompts-itch-trailer-endcard (the only vault trace of the old trailer: its end-card key art, Kie.ai, title "ROGUE RIGS" and "PLAY NOW ON ITCH.IO" overlaid at edit time on the empty left 40 percent), verification-levels. Git: commit f2ede9f4 holds only the end-card art; Saved/Scratch/itch-trailer holds only a rejected end-card variant. How the old video itself was cut (tool, shot list, music, texts) is NOT recorded in the vault: the Executor reads it from the old trailer file itself (duration, rhythm, texts, sound, end card). No conflict with the GDD: marketing video, not a game feature; no gdd value marked open is needed; no milestone scope issue (nothing is added to the game). No code, test or asset read by the Planner. Decisions: see questions (defaults provisional, owner 2026-11-20).
- verification_level: standard
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-573-01-cut
- started: open
- waiting_for: Owner answers to Q1-Q7 (defaults accepted with "ok")
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Durée et format du trailer itch.io. Default: 16:9 1920 x 1080, à la cadence de la run, entre 45 et 75 s, même structure que la vidéo 2 (accroche, montage qui monte en intensité, carte de fin), son rythme relevé sur la vidéo 2.
- Q2 Vidéo verticale Instagram / TikTok ("peut être aussi"). Default: oui, faite comme seconde tâche globale (task suivante), après le trailer itch.io et en réutilisant sa liste de plans ; un seul fichier pour Instagram Reels et TikTok.
- Q3 Son. Default: même approche que la vidéo 2 (sa musique si elle en a une, sinon le son du jeu de la run), aucune musique nouvelle achetée ou générée ; si la musique de la vidéo 2 n'a pas de source connue dans le dépôt, son du jeu de la run.
- Q4 Textes à l'écran. Default: en anglais, 3 à 4 légendes courtes au maximum, même style que la vidéo 2, et seulement sur ce qu'on voit dans la run (aucune fonctionnalité inventée) ; carte de fin "ROGUE RIGS" + "PLAY NOW ON ITCH.IO".
- Q5 Où mettre les vidéos finales. Default: dans C:\Users\soumo\Videos\ (RogueRigs_itchio_trailer_v2.mp4, et pour la verticale RogueRigs_vertical_v1.mp4), non commitées (taille) ; la liste de plans et le script de montage sont commités et documentés dans le vault ; les brouillons vont dans Saved/Scratch/.
- Q6 Validation. Default: un premier montage t'est montré (chemin du fichier + planche d'images), tes corrections sont appliquées, la version finale attend ton go ; un seul aller-retour prévu, d'autres sur demande.
- Q7 Carte de fin. Default: on réutilise l'image retenue de la carte de fin du 2026-11-14 (aucune nouvelle génération Kie.ai) ; pour la verticale, la même image recadrée en 9:16 avec le titre en haut.

## Subtasks
1. task-573-01-cut (vault/reference/tasks/task-573-itchio-trailer-v2/task-573-01-cut.md) — cpp: Cut and render the new 16:9 itch.io trailer from the run video, after the old trailer as an example, with a first cut shown to the owner
2. task-573-02-doc (vault/reference/tasks/task-573-itchio-trailer-v2/task-573-02-doc.md) — doc: Write the vault node of the trailer method: sources, tools, cut list, texts, sound, end card, render command

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-573-01-cut]] — step 1, cpp.
- [[task-573-02-doc]] — step 2, doc.
