---
id: task-557-06-capture
description: "Capture: Armored crate objective -game capture"
parent: task-557-armored-crates
kind: task
status: in-progress
---
# Secondary objective per level, first type: armored crates opened only by explosions: capture

- goal: Armored crate objective -game capture
- agent: capture
- depends_on: task-557-05-crate-bp
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), umg-layout (vault/reference/tech/conventions/umg-layout.md)
- expected_output: see done_when
- done_when: C1 the ARMORED CRATES 0/3 counter shows at 1920x1080, 1280x720, 1920x1200 and 2560x1080 without clipping; C2 a crate with its blinking beacon sits in the arena as the mockup; C3 a barrel explosion opens a crate, Duskite pops and the counter goes up; C4 the completion banner shows; each point seen, not seen or ambiguous.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-14T17:51:15Z
- waiting_for: none
- result: open

## Relations
- [[task-557-armored-crates]] — parent global task.
