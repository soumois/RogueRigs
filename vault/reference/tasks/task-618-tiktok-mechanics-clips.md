---
id: task-618-tiktok-mechanics-clips
description: "Global task: Five 9:16 TikTok MP4 clips of current mechanics: console hack with horde, bonus chest, rock tunnel, shuttle extraction, weapon card choice. Not published."
parent: tasks-done-index
kind: task
status: done
---
# Five vertical TikTok clips of current mechanics

- request: « Capturer à jour, depuis le jeu actuel (v0.4.0), une courte vidéo verticale 9:16 (MP4, 8 à 15 s, sans audio) pour chacune de ces mécaniques : hack de la console avec horde, coffre bonus, creuser un tunnel dans la roche, extraction à la navette, choix d'une carte d'arme. Objectif : posts TikTok de @rogue.rigs. Fichiers finaux dans Art/Source/marketing-captures/ (keep), listés dans un nœud du vault. Si l'agent capture ne sort que des suites d'images, les assembler en MP4 avec ffmpeg (déjà installé). Ne pas publier : la publication TikTok reste gérée par la session principale. » Relay context: vertical TikTok posts 1080x1920, a blurred background around the capture is accepted; the old GIFs in docs/images/a4/ and devlog/week-04/media/ show an outdated game and are not sources; no tests, bot runs or other captures requested; publish nothing. Owner answer 2026-11-29 (relayed by the main session, verbatim): "Tout par défaut me convient" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6 accepted.
- goal: Five short vertical clips, one per mechanic, recorded from the game as it is now on master, ready for the main session to post on TikTok, kept in the repo and listed in a vault video node.
- acceptance: A1 five MP4 files in Art/Source/marketing-captures/, one per mechanic, each file name naming its mechanic; A2 each file is 1080x1920 (9:16), H.264 yuv420p, 30 fps, +faststart, between 8 and 15 s, with one AAC audio stream holding a project music track trimmed to the clip, short fade-out, sensible level (owner 2026-11-29 update, replaces "no audio stream"); the silent masters stay in Saved/Scratch/; A3 every frame is gameplay recorded from a -game run of the current master build: no editor UI, no debug text, no stat overlay, no old GIF material; the in-game HUD stays as the game shows it; A4 console clip: the drone hacking the command console with its progress visible while a horde of robots attacks the miner; A5 bonus chest clip: the drone hacking a bonus chest, then the chest opening with its reward (chips, ore) and the start of its upgrade choice; A6 tunnel clip: the drone cutting through rock in front of the miner, who advances into the opening, leaving a passage several cells long; A7 extraction clip: the shuttle landing or its countdown, then the miner boarding and the level ending; A8 card clip: the level-up cards arriving and flipping, a weapon card picked (a new weapon, its icon flying to a free slot), then the game resuming with that weapon firing; A9 framing per the owner answer (default in Q1): the miner and the subject of the mechanic stay in frame on every frame and nothing important is cut at the edges; A10 each file at most 20 MB and committed as a keep file; any intermediate frames or test renders stay in Saved/Scratch/ (temporary); A11 one vault video node under video-index lists the five files with length, source run, render method and the music track of each clip; A12 nothing published, no game code or content changed or committed by this task, and the unrelated working-tree changes present at planning (L_ArenaM1 external actor, Art/Source/elite-shooter-aim-arc/, HOW_TO_PLAY.md, usage-snapshot.json) are left untouched.
- owner_update: 2026-11-29, relayed by the main session, verbatim: "N'oublie pas que tu as les musiques dans le projet aussi" = add a project music track to each final clip (A2, A11 adjusted).
- gdd_check: Read: communication-index, video-index, video-vertical-social-v1 (earlier 9:16 cut: centre 608x1080 crop, 30 fps, H.264, render method; reused as the reference, not as a source), objective-bonus-chest (hack 8 s, opening, reward), xp-level-up (3-card choice, card animation, new weapon icon flies to a free slot), drone (dig arc in front of the miner, hack). Not read further: objective-console, extraction, enemies-spawn-rules (only shown, not changed). No GDD conflict, no open value needed: the clips only show existing mechanics. Scope: communication material, no milestone feature. Targeted read (one, because A10 depends on it): .gitattributes has no LFS rule, so the MP4 files go into plain git, hence the 20 MB cap per file; no git tag v0.4.0 exists, so "jeu actuel (v0.4.0)" is read as current master (Q6). Capture agent: frame sequences may be the only output; assembly by ffmpeg (on the PATH, WinGet) as the owner wrote. The Unreal editor is closed; the Executor opens it itself if needed (standing permission). Nothing is posted: publication stays with the main session.
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-29, "Tout par défaut me convient")
- milestone: M2
- next_step: none
- started: 2026-11-29T00:11:40Z
- waiting_for: none
- executor_tokens: input 214, cache write 206205, cache read 13282412, output 52885
- executor_usage: runs 1, turns 96, context start 17k peak 206k, resumes 8, 30 min, units 1.85 M, USD 4.75
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Five 9:16 clips with project music in Art/Source/marketing-captures/ (console-hack-horde 9.83 s, bonus-chest-hack 13.00 s, rock-tunnel 9.00 s, shuttle-extraction 8.67 s, weapon-card 9.07 s), 1080x1920 H.264 30 fps +faststart AAC, 2.6-6.2 MB, listed in video-tiktok-mechanics-v1; silent masters in Saved/Scratch/task-618/masters. Nothing published, no game code or content changed. ALERT: executor over the standard budget (96 turns, 1.85 M units) from 8 game runs and the probes needed by random objective placement.

## Questions
Decided 2026-11-29 (owner "Tout par défaut me convient"): every default below is accepted; values provisional, owner 2026-11-29.
- Q1 Cadrage 9:16. Default: recadrage central 9:16 qui suit le mineur (comme le clip vertical v1) quand la mécanique tient dedans ; sinon (écran des 3 cartes, horde large, navette) l'image 16:9 entière mise à 1080 de large, centrée sur un fond flou agrandi de la même image. L'executor choisit par clip.
- Q2 Textes. Default: aucun texte, aucun logo, aucune carte de fin dans les vidéos (vidéos brutes ; les légendes se mettent au moment du post TikTok).
- Q3 Atteindre les moments. Default: l'executor peut utiliser les commandes de debug/console existantes (forcer le coffre, donner de l'XP, mineur invincible, avancer l'alerte) pour atteindre chaque mécanique vite, sans modifier le code du jeu et sans rien de debug visible à l'image.
- Q4 Clip carte d'arme. Default: écran de level-up à 3 cartes avec au moins une nouvelle arme, choix de cette nouvelle arme (icône qui vole vers un slot libre), puis 2 à 3 s de la nouvelle arme qui tire.
- Q5 Encodage. Default: 1080x1920, 30 i/s, H.264 qualité haute, sans piste audio, 20 Mo max par fichier, jeu lancé en 1920x1080 qualité max.
- Q6 Version. Default: aucun tag git v0.4.0 n'existe ; on capture le master actuel (le jeu tel qu'il est aujourd'hui).

## Subtasks
1. task-618-01-console-clip-slice (vault/reference/tasks/task-618-tiktok-mechanics-clips/task-618-01-console-clip-slice.md) — capture: record the console hack with horde clip end to end, from -game capture to the final MP4, to prove the capture and assembly pipeline
2. task-618-02-other-four-clips (vault/reference/tasks/task-618-tiktok-mechanics-clips/task-618-02-other-four-clips.md) — capture: record the bonus chest, tunnel, extraction and weapon card clips with the pipeline of the slice
3. task-618-03-video-node (vault/reference/tasks/task-618-tiktok-mechanics-clips/task-618-03-video-node.md) — doc: write the vault video node listing the five clips

## Relations
- [[tasks-done-index]] — parent index.
- [[task-618-01-console-clip-slice]] — step 1, capture.
- [[task-618-02-other-four-clips]] — step 2, capture.
- [[task-618-03-video-node]] — step 3, doc.
