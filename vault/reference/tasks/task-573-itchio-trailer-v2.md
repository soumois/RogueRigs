---
id: task-573-itchio-trailer-v2
description: "Global task: new 16:9 itch.io trailer cut from the 2026-11-20 run, after the old trailer, with the existing end-card art; method in the vault."
parent: tasks-done-index
kind: task
status: done
---
# New itch.io trailer cut from the 2026-11-20 run

- request: « Il faudrait refaire un trailer du jeu pour itch.io, peut être aussi une vidéo différente pour les instagram et tiktok. ( la run vidéo 1 ) Je te remets en vidéo 2 le trailer que tu avais fait ( en guise d'exemple ) » Vidéo 1 (run source, recorded 2026-11-20, about 452 MB): C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4. Vidéo 2 (old itch.io trailer, example, 2026-11-14, about 59 MB): C:/Users/soumo/Videos/RogueRigs_itchio_trailer.mp4. Relay: family gros morceau (two deliverables). Owner answer 2026-11-20 (relayed by the main session, verbatim): "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6, Q7 accepted.
- goal: A new 16:9 itch.io trailer of Rogue Rigs, cut from video 1 (the run of 2026-11-20) only, in the spirit of video 2 (old trailer: rhythm, structure, end card), and the way it was made written in the vault so the next trailer can be redone.
- acceptance: A1 One MP4 (H.264 + AAC) at 1920 x 1080, 16:9, frame rate of the source run, duration per Q1, delivered where Q5 says; the old trailer file is left untouched. A2 Every gameplay frame comes from video 1; no desktop, recorder overlay, cursor-only or loading black frame from the recording is visible; the in-game HUD stays as recorded. A3 Structure: a hook in the first 3 seconds (the most intense moment of the run), then a montage that rises in intensity, then the end card; texts and sound per Q3 and Q4. A4 End card: the retained key art Art/Source/itch-trailer-endcard/20261114-003551-itch-trailer-endcard-1.png with "ROGUE RIGS" and "PLAY NOW ON ITCH.IO" on its empty left side, held long enough to read (at least 3 s). A5 Audio has no clipping, and fades in and out; no audible cut click. A6 Per Q5: the plan of the video is explained to the owner and written in its own node under a new vault branch communication > video (communication-index, video-index): sources, shot list with source timestamps, texts, sound, end card, render method; only these vault nodes are committed; the video files, render script and drafts are not. One owner review round is included: a first cut is shown (file path + frame sheet), his corrections are applied, the final file needs his go.
- gdd_check: Nodes read: art-prompts-itch-trailer-endcard (the only vault trace of the old trailer: its end-card key art, Kie.ai, title "ROGUE RIGS" and "PLAY NOW ON ITCH.IO" overlaid at edit time on the empty left 40 percent), verification-levels. Git: commit f2ede9f4 holds only the end-card art; Saved/Scratch/itch-trailer holds only a rejected end-card variant. How the old video itself was cut (tool, shot list, music, texts) is NOT recorded in the vault: the Executor reads it from the old trailer file itself (duration, rhythm, texts, sound, end card). No conflict with the GDD: marketing video, not a game feature; no gdd value marked open is needed; no milestone scope issue (nothing is added to the game). No code, test or asset read by the Planner. Decisions: see questions (defaults provisional, owner 2026-11-20).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-20, "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)")
- milestone: M2
- next_step: none
- started: 2026-11-20T20:14:15Z
- waiting_for: none
- executor_tokens: input 118, cache write 265239, cache read 4788097, output 33488
- executor_usage: runs 1, turns 53, context start 17k peak 144k, resumes 6, 39 min, units 0.98 M, USD 2.95
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Commit 2f27c4eb (vault nodes only): new branch communication-index (routed from root) > video-index > video-itchio-trailer-v2 (sources, shot list with run timestamps, captions, music, end card, ffmpeg render method, final file path, open points); art-prompts-itch-trailer-endcard links to it; lint OK (root prose-length warning is pre-existing).

## Questions
Decided 2026-11-20 (owner "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Durée et format du trailer itch.io. Default: 16:9 1920 x 1080, à la cadence de la run, entre 45 et 75 s, même structure que la vidéo 2 (accroche, montage qui monte en intensité, carte de fin), son rythme relevé sur la vidéo 2.
- Q2 Vidéo verticale Instagram / TikTok ("peut être aussi"). Default: oui, faite comme seconde tâche globale (task suivante), après le trailer itch.io et en réutilisant sa liste de plans ; un seul fichier pour Instagram Reels et TikTok.
- Q3 Son. Default: même approche que la vidéo 2 (sa musique si elle en a une, sinon le son du jeu de la run), aucune musique nouvelle achetée ou générée ; si la musique de la vidéo 2 n'a pas de source connue dans le dépôt, son du jeu de la run.
- Q4 Textes à l'écran. Default: en anglais, 3 à 4 légendes courtes au maximum, même style que la vidéo 2, et seulement sur ce qu'on voit dans la run (aucune fonctionnalité inventée) ; carte de fin "ROGUE RIGS" + "PLAY NOW ON ITCH.IO".
- Q5 Où mettre les vidéos finales. Default: dans C:\Users\soumo\Videos\ (RogueRigs_itchio_trailer_v2.mp4, et pour la verticale RogueRigs_vertical_v1.mp4), non commitées (taille) ; la liste de plans et le script de montage sont commités et documentés dans le vault ; les brouillons vont dans Saved/Scratch/. Decided (owner 2026-11-20): « Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit » Read as: a new vault branch communication (new root branch communication-index) with a child index video-index, one node per video that explains its plan (shot list with source timestamps, texts, sound, end card, how it was rendered); only those vault nodes are committed. Final videos go to C:UserssoumoVideos (RogueRigs_itchio_trailer_v2.mp4, RogueRigs_vertical_v1.mp4, default kept); render script, cut files, drafts and frame sheets stay in Saved/Scratch/ (temporary, not committed).
- Q6 Validation. Default: un premier montage t'est montré (chemin du fichier + planche d'images), tes corrections sont appliquées, la version finale attend ton go ; un seul aller-retour prévu, d'autres sur demande.
- Q7 Carte de fin. Default: on réutilise l'image retenue de la carte de fin du 2026-11-14 (aucune nouvelle génération Kie.ai) ; pour la verticale, la même image recadrée en 9:16 avec le titre en haut.

## Subtasks
1. task-573-01-cut (vault/reference/tasks/task-573-itchio-trailer-v2/task-573-01-cut.md) — cpp: Cut and render the new 16:9 itch.io trailer from the run video, after the old trailer as an example, with a first cut shown to the owner
2. task-573-02-doc (vault/reference/tasks/task-573-itchio-trailer-v2/task-573-02-doc.md) — doc: Write the vault node of the trailer method: sources, tools, cut list, texts, sound, end card, render command

## Relations
- [[tasks-done-index]] — parent index.
- [[task-573-01-cut]] — step 1, cpp.
- [[task-573-02-doc]] — step 2, doc.
