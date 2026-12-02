---
id: task-620-03-vein-faces-tips-doc
description: "Doc: rare ore art and system nodes updated to the retouched vein"
parent: task-620-rare-ore-vein-faces-tips
kind: task
status: done
---
# Rare ore vein: crystals on the faces, softer tips: doc

- goal: rare ore art and system nodes updated to the retouched vein
- agent: doc
- depends_on: task-620-02-vein-faces-tips-capture
- inputs: art-prompts-rare-ore (vault/reference/gdd/art-audio/art-prompts-rare-ore.md), sys-objectives-rare-ore (vault/reference/tech/systems/world/sys-objectives/sys-objectives-rare-ore.md)
- expected_output: see done_when
- done_when: art-prompts-rare-ore (crew-built meshes: vein shape, triangle count, tip material and glow, critic notes) and sys-objectives-rare-ore, where it describes the vein look, match what was built; lint clean.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-620
- usage: included in the executor run of task-620
- runs: 1
- milestone: M2
- started: 2026-12-02T14:24:40Z
- waiting_for: none
- result: art-prompts-rare-ore (vein 227 tris top cluster only, near-body tips, dimmed shard core, critic notes, captures) and sys-objectives-rare-ore (quarter turn note, task-620 captures, shard capture tips) updated in 0a36d5022; lint clean. Budget ALERT carried from 620-01/02 (preview critic rounds, owner core retouch, capture relaunches).

## Relations
- [[task-620-rare-ore-vein-faces-tips]] — parent global task.
