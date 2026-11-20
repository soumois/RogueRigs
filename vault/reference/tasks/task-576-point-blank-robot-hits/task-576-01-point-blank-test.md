---
id: task-576-01-point-blank-test
description: "Cpp: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses"
parent: task-576-point-blank-robot-hits
kind: task
status: done
---
# Burst rifle shots must hit robots very close to the miner: cpp

- goal: Look at the owner video at the misses, then write the automated point-blank test of A2 and record, per suspect, whether it causes misses
- agent: cpp
- depends_on: none
- inputs: burst-rifle (vault/reference/gdd/weapons/burst-rifle.md), miner (vault/reference/gdd/player/miner.md), sys-weapons (vault/reference/tech/systems/combat/sys-weapons.md), C:\Users\soumo\Videos\2026-11-20 20-07-52.mp4
- expected_output: see done_when
- done_when: What the video shows at the misses is written in the subtask result; the point-blank test exists and runs, covering chaser and heavy, contact to 100 uu, on the aim line and offset each side; its hit counts per case and a verdict per suspect (Muzzle side offset, aim assist at short range, overlap at the start of the sweep) are written in the result; the test fails on the cases that miss today (or, if none miss, the result says so and how the video misses differ from the test).
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-576
- usage: included in the executor run of task-576
- runs: 1
- milestone: M2
- started: 2026-11-20T19:33:34Z
- waiting_for: none
- result: Video (owner clip, frames 0:17-0:24, 4:22-4:28, 4:39 checked in Saved/Scratch/task-576/video-misses.png): the close robots at the misses are small hovering chasers (BP_ChaserV2) hugging the miner, mostly on its right side or slightly behind it, from contact to about one body width; at those moments the aim line (laser) points up-screen or toward farther robots, not through the close chaser; one heavy reaches contact around 4:25 in a crowd; the cursor is not identifiable on the close robot in the frames checked, so the video alone does not prove where the owner aimed. Test RogueRigs.Weapons.PointBlank (commit 92206d40, Source/RogueRigs/Tests/RRPointBlankTests.cpp): BP_Miner with the rifle (Muzzle 77 uu ahead of the miner axis, 8 uu to the right, 112 uu up; miner radius 34), still BP_ChaserV2 (hit radius 24) and BP_Heavy (hit radius 48, root 24), gaps 0/25/50/100 uu, side offsets -1/-0.5/0/+0.5/+1 half-width, 6 shots per case (3 one by one, 1 burst in the world tick), aim assist off, on, and on with a decoy robot at 600 uu 3 deg off: 720/720 hits, test passes. Verdicts: Muzzle side offset: does not cause misses when the aim points at the robot (robots at contact are up to 45 uu behind the Muzzle but are hit by the miner-axis-to-Muzzle sweep, both sides alike); aim assist at short range: does not cause misses (never turned a point-blank shot, decoy never stole one); robot overlapping the start of the sweep: does not cause misses (heavy at contact contains the sweep start and is hit at spawn every time). No A2 case misses today. How the video misses differ: the test aims the shot straight at the robot; in play the mouse aim takes the cursor point on the floor plane (MouseAimPlaneHeight 0) and a cursor on a robot body is projected beyond it along the 50 deg camera ray. Measured in the same test (cursor on the robot body centre, 8 bearings around the miner, reported not asserted): the aim is 10 to 98 deg off a close robot (180 deg, shooting away, for a heavy just below the miner on screen); hits 131/192 chaser, 120/192 heavy, misses on the robots to the sides and below the miner on screen, worst at contact. That cause is in the miner's mouse aim, not one of the three suspects; its fix is not decided by Q1-Q4.

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
