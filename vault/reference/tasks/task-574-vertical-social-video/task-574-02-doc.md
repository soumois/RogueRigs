---
id: task-574-02-doc
description: "Doc: write the plan node of the vertical Instagram and TikTok video under video-index; only this node is committed."
parent: task-574-vertical-social-video
kind: task
status: done
---
# Vertical Instagram / TikTok video cut from the same run: doc

- goal: Write the plan node of the vertical video under the video-index branch created by task-573-02-doc (Q5).
- agent: doc
- depends_on: task-574-01-cut
- inputs: _authoring (vault/_authoring.md), art-prompts-itch-trailer-endcard (vault/reference/gdd/art-audio/art-prompts-itch-trailer-endcard.md)
- expected_output: see done_when
- done_when: video-index lists a node for the vertical video that explains its plan: source run, shot list with source timestamps, reframing rule, safe zone, texts, sound, 9:16 end card, render method, final file path; lint clean; the commit holds only vault nodes.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-574
- usage: included in the executor run of task-574
- runs: 1
- milestone: M2
- started: 2026-11-21T01:23:48Z
- waiting_for: none
- result: Node video-vertical-social-v1 under video-index (source, shot list with run timestamps, reframing, safe zone, texts, music, 9:16 end card, render method, final path, open points); video-index child and video-itchio-trailer-v2 relation added; lint clean; commit 02ccf71c holds only vault nodes.

## Relations
- [[task-574-vertical-social-video]] — parent global task.
