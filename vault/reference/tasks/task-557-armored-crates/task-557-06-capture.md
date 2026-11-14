---
id: task-557-06-capture
description: "Capture: Armored crate objective -game capture"
parent: task-557-armored-crates
kind: task
status: done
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
- model: opus
- tokens: included in the executor run of task-557
- usage: included in the executor run of task-557
- runs: 1
- milestone: M2
- started: 2026-11-14T17:51:15Z
- waiting_for: none
- result: C1 seen: counter at 1920x1080 (Saved/Captures/t557_crate2), 1280x720, 1920x1200, 2560x1080 (Saved/Captures/t557_06_counter.png), no clipping (the 3/3 digits come close to the right plate cap at 1920x1200 and 2560x1080). C2 seen: gunmetal crate, violet seams, white beacon blinking (Saved/Captures/t557_beacon2/beacon.png). C3 seen: rr.Crate.Blast lights the nearest barrel, its explosion opens the crate, Duskite pops, counter 0/3 to 1/3 (Saved/Captures/t557_crate2/contact_sheet.png). C4 seen: gold banner at 3/3 at all four resolutions (Saved/Captures/t557_06_sheet.png). 5 launches in this subtask and the bp checks.

## Relations
- [[task-557-armored-crates]] — parent global task.
