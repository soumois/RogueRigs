---
id: task-573-01-cut
description: "Cpp: cut and render the new 16:9 itch.io trailer from the run video, after the old one, first cut shown to the owner."
parent: task-573-itchio-trailer-v2
kind: task
status: done
---
# New itch.io trailer cut from the 2026-11-20 run: cpp

- goal: Analyse video 2 (duration, rhythm, structure, texts, sound, end card) and video 1 (the strongest moments), then render the 16:9 trailer that meets A1-A5 with its plan (shot list with source timestamps, texts, sound, end card) explained to the owner together with the first cut, his corrections applied. Nothing from this subtask is committed (Q5).
- agent: cpp
- depends_on: none
- inputs: C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4, C:/Users/soumo/Videos/RogueRigs_itchio_trailer.mp4, Art/Source/itch-trailer-endcard/20261114-003551-itch-trailer-endcard-1.png, art-prompts-itch-trailer-endcard (vault/reference/gdd/art-audio/art-prompts-itch-trailer-endcard.md), tool-capture (vault/reference/tech/pipelines/tool-capture.md)
- expected_output: Final MP4 at C:/Users/soumo/Videos/RogueRigs_itchio_trailer_v2.mp4 (not committed); render script, cut files, drafts and frame sheets in Saved/Scratch/ (temporary, not committed); the video plan handed to task-573-02-doc.
- done_when: ffprobe of the final file shows 1920 x 1080, the run frame rate, an AAC track and a duration inside Q1; a frame sheet of the final file (about one frame per 2 s) shows a hook in the first 3 s, no desktop or recorder frame, and the end card of A4 readable; the video plan was explained to the owner with the first cut; the owner gave his go on the final cut (Q6).
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 6, cache write 19787, cache read 24495, output 2075
- usage: turns 3, context start 8k peak 20k, resumes 0, 0 min, units 0.04 M, USD 0.15
- runs: 1
- milestone: M2
- started: 2026-11-20T20:14:15Z
- waiting_for: none
- result: Final trailer C:/Users/soumo/Videos/RogueRigs_itchio_trailer_v2.mp4 (not committed): 1920x1080 16:9, H.264 30 fps, AAC 48 kHz, 53.8 s, peak -1.9 dBFS; 18 shots from the 2026-11-20 run, 4 captions (SHOOT, UPGRADE, SURVIVE, ESCAPE), music SW_MusicInGame.mp3 as in the old trailer, end card 20261114-003551-1 held 6 s; frame sheet checked (hook in 3 s, no desktop/menu/pause frame); style-guide: SURVIVE line corrected to 'The company sends its robots.'; owner go 2026-11-20 on cut 1 without corrections. Open, not blocking: Suno music licence and placeholder status; UPGRADE caption over the card text. Render script and drafts in Saved/Scratch/itch-trailer-v2 (temporary).

## Relations
- [[task-573-itchio-trailer-v2]] — parent global task.
