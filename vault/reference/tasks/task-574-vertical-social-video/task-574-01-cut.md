---
id: task-574-01-cut
description: "Cpp: Cut and render the vertical 9:16 video from the run, reusing the trailer cut list and tooling, first cut shown to the owner"
parent: task-574-vertical-social-video
kind: task
status: done
---
# Vertical Instagram / TikTok video cut from the same run: cpp

- goal: Render the 9:16 short video that meets B1-B5 from video 1, reusing the itch.io trailer cut list and render tooling, with its plan explained to the owner together with the first cut (B6), his corrections applied. Nothing from this subtask is committed (Q5).
- agent: cpp
- depends_on: none
- inputs: C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4, Art/Source/itch-trailer-endcard/20261114-003551-itch-trailer-endcard-1.png, art-prompts-itch-trailer-endcard (vault/reference/gdd/art-audio/art-prompts-itch-trailer-endcard.md), tool-capture (vault/reference/tech/pipelines/tool-capture.md)
- expected_output: Final MP4 at C:/Users/soumo/Videos/RogueRigs_vertical_v1.mp4 (not committed); render script, cut files, drafts and frame sheets in Saved/Scratch/ (temporary, not committed); the video plan handed to task-574-02-doc.
- done_when: ffprobe of the final file shows 1080 x 1920, an AAC track and a duration inside Q8; a frame sheet (about one frame per second) shows a hook within 2 s, no black bars, the miner in frame on every gameplay shot, texts outside the bottom 20 percent and right edge, and the 9:16 end card readable; the video plan was explained to the owner with the first cut; the owner gave his go on the final cut.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 12, cache write 25859, cache read 72370, output 3579
- usage: turns 5, context start 7k peak 26k, resumes 1 (message x1), 1 min, units 0.06 M, USD 0.22
- runs: 1
- milestone: M2
- started: 2026-11-21T01:23:44Z
- waiting_for: none
- result: Owner go 2026-11-21 on cut 1 without corrections. C:/Users/soumo/Videos/RogueRigs_vertical_v1.mp4: 1080x1920 H.264 30 fps, AAC 48 kHz, 25.83 s, peak -3.7 dB; 11 shots on a 130 BPM beat grid, centre 608x1080 crop, captions in the safe zone, 9:16 end card 4.1 s. Style-guide: 5 texts pass; one correction (dark box behind the cyan lines). Open: in-game subtitles clipped at the frame edges 16.2-21.7 s (owner: kept), music licence.

## Relations
- [[task-574-vertical-social-video]] — parent global task.
