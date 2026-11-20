---
id: task-573-02-doc
description: "Doc: Write the vault node of the trailer method: sources, tools, cut list, texts, sound, end card, render command"
parent: task-573-itchio-trailer-v2
kind: task
status: todo
---
# New itch.io trailer cut from the 2026-11-20 run: doc

- goal: Write the vault node of the trailer method: sources, tools, cut list, texts, sound, end card, render command
- agent: doc
- depends_on: task-573-01-cut
- inputs: pipelines-index (vault/reference/tech/pipelines/pipelines-index.md), art-prompts-itch-trailer-endcard (vault/reference/gdd/art-audio/art-prompts-itch-trailer-endcard.md), tool-capture (vault/reference/tech/pipelines/tool-capture.md)
- expected_output: see done_when
- done_when: A pipelines node for the trailer exists and is listed in pipelines-index; it names the source run, the old trailer used as example, the cut list and script paths, the texts, the sound choice, the end card image and the render command; art-prompts-itch-trailer-endcard links to it; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: open
- waiting_for: none
- result: open

## Relations
- [[task-573-itchio-trailer-v2]] — parent global task.
