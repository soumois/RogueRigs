---
id: task-618-01-console-clip-slice
description: "Capture: record the console hack with horde clip end to end, from -game capture to the final MP4, to prove the capture and assembly pipeline"
parent: task-618-tiktok-mechanics-clips
kind: task
status: done
---
# Five vertical TikTok clips of current mechanics: capture

- goal: record the console hack with horde clip end to end, from -game capture to the final MP4, to prove the capture and assembly pipeline
- agent: capture
- depends_on: none
- inputs: video-vertical-social-v1 (vault/reference/communication/video/video-vertical-social-v1.md), objective-console (vault/reference/gdd/run/objective-console.md), Art/Source/marketing-captures/
- expected_output: see done_when
- done_when: one final MP4 in Art/Source/marketing-captures/ meets A2, A3, A9, A10 and C1 drone hacking the console with progress visible, C2 a horde of robots attacking the miner in the same clip, C3 no editor or debug element on any frame (checked on a contact sheet of the MP4); committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-618
- usage: included in the executor run of task-618
- runs: 2
- milestone: M2
- started: 2026-11-29T00:11:40Z
- waiting_for: none
- result: Art/Source/marketing-captures/console-hack-horde.mp4: 9.83 s, 1080x1920 H.264 yuv420p 30 fps +faststart, AAC music SW_MusicInGame.mp3 from 25 s (owner update 2026-11-29), 4.8 MB. Pipeline: capture.js -game with -benchmark -fps=30 (fixed step) and rr.Debug.Shots every frame with UI, ffmpeg assembly (16:9 frame at 1080 wide over a blurred enlarged copy, Q1: the hack zone and horde are wider than a 608 crop). C1 drone hacking with the progress disc seen, C2 chaser horde on the miner seen, C3 no editor or debug element seen on the 1 fps sheet. A first screen-recording attempt captured another desktop window and was deleted; frame capture is in-engine only.

## Relations
- [[task-618-tiktok-mechanics-clips]] — parent global task.
