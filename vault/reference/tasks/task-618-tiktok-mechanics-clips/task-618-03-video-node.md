---
id: task-618-03-video-node
description: "Doc: write the vault video node listing the five clips"
parent: task-618-tiktok-mechanics-clips
kind: task
status: done
---
# Five vertical TikTok clips of current mechanics: doc

- goal: write the vault video node listing the five clips
- agent: doc
- depends_on: task-618-02-other-four-clips
- inputs: video-index (vault/reference/communication/video/video-index.md), video-vertical-social-v1 (vault/reference/communication/video/video-vertical-social-v1.md)
- expected_output: see done_when
- done_when: a new node under video-index (linked from its Children) lists the five files with path, mechanic, length, source run and render method, and states that they are not published; lint clean; committed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-618
- usage: included in the executor run of task-618
- runs: 1
- milestone: M2
- started: 2026-11-29T00:40:39Z
- waiting_for: none
- result: video-tiktok-mechanics-v1 written under video-index (Children updated): five files with path, mechanic, length, source run and frames, music track per clip (SW_MusicInGame.mp3 from 25 s, licence still open per video-vertical-social-v1), render method; states not published. Lint clean.

## Relations
- [[task-618-tiktok-mechanics-clips]] — parent global task.
