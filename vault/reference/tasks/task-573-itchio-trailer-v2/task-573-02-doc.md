---
id: task-573-02-doc
description: "Doc: create the vault branch communication > video and the plan node of the itch.io trailer v2; only these nodes are committed."
parent: task-573-itchio-trailer-v2
kind: task
status: done
---
# New itch.io trailer cut from the 2026-11-20 run: doc

- goal: Create the vault branch communication > video asked by the owner (Q5) and write the plan node of the itch.io trailer v2.
- agent: doc
- depends_on: task-573-01-cut
- inputs: root (vault/root.md), _authoring (vault/_authoring.md), art-prompts-itch-trailer-endcard (vault/reference/gdd/art-audio/art-prompts-itch-trailer-endcard.md)
- expected_output: see done_when
- done_when: root routes communication work to a new communication-index, whose child video-index lists one node per video; the itch.io trailer v2 node explains its plan: source run and old trailer used as example, shot list with source timestamps, texts, sound choice, end card image, render method (tools and settings, described in the node since the script is not committed), final file path; art-prompts-itch-trailer-endcard links to it; lint clean; the commit holds only vault nodes (no video, script or cut file).
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-573
- usage: included in the executor run of task-573
- runs: 1
- milestone: M2
- started: 2026-11-20T20:14:24Z
- waiting_for: none
- result: Commit 2f27c4eb (vault nodes only): new branch communication-index (routed from root) > video-index > video-itchio-trailer-v2 (sources, shot list with run timestamps, captions, music, end card, ffmpeg render method, final file path, open points); art-prompts-itch-trailer-endcard links to it; lint OK (root prose-length warning is pre-existing).

## Relations
- [[task-573-itchio-trailer-v2]] — parent global task.
