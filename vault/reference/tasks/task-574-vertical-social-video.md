---
id: task-574-vertical-social-video
description: "Global task: separate 9:16 Instagram and TikTok video from the 2026-11-20 run, not a crop of the itch.io trailer; method in the trailer node."
parent: tasks-done-index
kind: task
status: done
---
# Vertical Instagram / TikTok video cut from the same run

- request: « Il faudrait refaire un trailer du jeu pour itch.io, peut être aussi une vidéo différente pour les instagram et tiktok. ( la run vidéo 1 ) Je te remets en vidéo 2 le trailer que tu avais fait ( en guise d'exemple ) » Vidéo 1 (run source, recorded 2026-11-20, about 452 MB): C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4. Vidéo 2 (old itch.io trailer, example, 2026-11-14, about 59 MB): C:/Users/soumo/Videos/RogueRigs_itchio_trailer.mp4. Relay: family gros morceau (two deliverables). Owner answer 2026-11-20 (relayed by the main session, verbatim): "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)" = the plan and the defaults of Q8 accepted.
- goal: A vertical 9:16 short video for Instagram Reels and TikTok, cut from video 1, different from the itch.io trailer (own order, faster hook, reframed for vertical), reproducible and documented.
- acceptance: B1 One MP4 (H.264 + AAC) at 1080 x 1920, 9:16, duration per Q8, delivered where Q5 says. B2 A separate edit, not the 16:9 trailer cropped: a hook within the first 2 s, shots reframed so the miner and the action stay in frame, no black bars. B3 Texts in English, large and inside the platform safe zone: nothing important in the bottom 20 percent or the right edge where the app buttons sit. B4 Ends on the end card of Q7 (key art reframed 9:16, "ROGUE RIGS" and "PLAY NOW ON ITCH.IO"), readable for at least 2 s. B5 Every gameplay frame comes from video 1; sound per Q3, no clipping, no cut click. B6 Per Q5: the plan of the video is explained to the owner and written in its own node under video-index (sources, shot list with source timestamps, reframing, safe zone, texts, sound, end card, render method); only that vault node is committed. One owner review round is included: a first cut is shown (file path + frame sheet), his corrections are applied, the final file needs his go.
- gdd_check: Nodes read: art-prompts-itch-trailer-endcard (the only vault trace of the old trailer: its end-card key art, Kie.ai, title "ROGUE RIGS" and "PLAY NOW ON ITCH.IO" overlaid at edit time on the empty left 40 percent), verification-levels. Git: commit f2ede9f4 holds only the end-card art; Saved/Scratch/itch-trailer holds only a rejected end-card variant. How the old video itself was cut (tool, shot list, music, texts) is NOT recorded in the vault: the Executor reads it from the old trailer file itself (duration, rhythm, texts, sound, end card). No conflict with the GDD: marketing video, not a game feature; no gdd value marked open is needed; no milestone scope issue (nothing is added to the game). No code, test or asset read by the Planner. Decisions: see questions (defaults provisional, owner 2026-11-20).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-20, "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)")
- milestone: M2
- next_step: none
- started: 2026-11-21T01:23:44Z
- waiting_for: none
- executor_tokens: input 88, cache write 189008, cache read 2585298, output 28662
- executor_usage: runs 1, turns 38, context start 17k peak 105k, resumes 6, 308 min, units 0.64 M, USD 2.04
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Vertical 9:16 clip C:/Users/soumo/Videos/RogueRigs_vertical_v1.mp4 (1080x1920, AAC, 25.83 s, not committed), owner go 2026-11-21 on cut 1 without corrections; plan node video-vertical-social-v1 under video-index. Open: clipped in-game subtitles 16.2-21.7 s (kept by the owner), Suno music licence. ALERT task-574-01: one resume, cause the planned owner review round (wait-answers for the go).

## Questions
Decided 2026-11-20 (owner "Pour le 5, tu peux commencer à faire une branche communication puis vidéo. Chaque fois tu expliqueras le plan de la vidéo. Seulement ça sera commit (owner 2026-11-20; Q1-Q4 and Q6-Q8 not mentioned: defaults kept)"): every default below is accepted; values provisional, owner 2026-11-20.
- Q8 Durée de la vidéo verticale. Default: entre 20 et 35 s, 1080 x 1920, montage propre (pas un recadrage du trailer itch.io) : accroche dans les 2 premières secondes, plans recadrés sur le mineur, textes gros dans la zone sûre (rien d'important dans le bas 20 % ni sur le bord droit), carte de fin en 9:16.

## Subtasks
1. task-574-01-cut (vault/reference/tasks/task-574-vertical-social-video/task-574-01-cut.md) — cpp: Cut and render the vertical 9:16 video from the run, reusing the trailer cut list and tooling, first cut shown to the owner
2. task-574-02-doc (vault/reference/tasks/task-574-vertical-social-video/task-574-02-doc.md) — doc: Add the vertical video to the trailer vault node: cut list, reframing, safe zone, end card, render command

## Relations
- [[tasks-done-index]] — parent index.
- [[task-574-01-cut]] — step 1, cpp.
- [[task-574-02-doc]] — step 2, doc.
