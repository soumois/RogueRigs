---
id: task-591-01-miner-stuck-backing-dig-fix
description: "Cpp: Watch the video at 2:21-2:24, reproduce in a test, make backing into rock dig it per Q5"
parent: task-591-miner-stuck-backing-dig
kind: task
status: done
---
# Miner backing into rock gets it dug, never stuck: cpp

- goal: Watch the video at 2:21-2:24, reproduce in a test, make backing into rock dig it per Q5
- agent: cpp
- depends_on: none
- inputs: C:/Users/soumo/Videos/2026-11-22 04-57-39.mp4, drone (vault/reference/gdd/player/drone.md), miner (vault/reference/gdd/player/miner.md), sys-drone-dig (vault/reference/tech/systems/combat/sys-drone/sys-drone-dig.md)
- expected_output: see done_when
- done_when: A1 to A3 pass; drone dig tests green.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-591
- usage: included in the executor run of task-591
- runs: 1
- milestone: M2
- started: 2026-11-22T05:23:37Z
- waiting_for: none
- result: A1 video 2:21-2:24: miner inside the console hack zone (Hack the console), aiming west at the horde, backing east into the rock; the drone hovers by the console on its hack link, no beam on the wall, no block breaks, miner stuck. Cause: ARRDrone::RequestArcDig was refused in Hack and the console re-linked the drone every tick. Fix ae5b80c4: ARRMiner::IsPushingIntoRock (contact + move input into the wall, any aim); RequestArcDig ends the hack on a push, StartHack refused while it lasts; contact without push keeps the hack. A2 RogueRigs.Dig.PushIntoRockAnyAim (backward, both sides, forward, backward and sideways during a hack): dig from the first pushed frame, longest stop 30 frames (40 in hack) <= 0.65 s dig, miner walks through. A3 RogueRigs.Dig 20/20, RogueRigs.Console 6/6.

## Relations
- [[task-591-miner-stuck-backing-dig]] — parent global task.
