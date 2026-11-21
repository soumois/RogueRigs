---
id: task-580-02-density-capture
description: "Capture: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video."
parent: task-580-density-outside-hordes
kind: task
status: in-progress
---
# Moins de robots collés au mineur entre les hordes: capture

- goal: One after run of L_ArenaM1 and one sheet compared with the baseline run and the owner video.
- agent: capture
- depends_on: task-580-01-spawn-density-values
- inputs: C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4, C:\Users\soumo\Videos\2026-11-13 21-49-05.mp4
- expected_output: see done_when
- done_when: One sheet, frames between the first pack and the first horde at the run times of the baseline, set beside frames of the owner video around 3:15-4:00: C1 more free floor around the miner than before; C2 no robot appears inside the view (spawns come from off screen); C3 the first horde still arrives with its banner and front as before. Sheet path and verdict in result, sent to the owner.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-21T02:00:05Z
- waiting_for: none
- result: open

## Relations
- [[task-580-density-outside-hordes]] — parent global task.
