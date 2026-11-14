---
id: task-555-03-heavy-look
description: "Bp: Elite heavy look: on-screen scale and steady glow"
parent: task-555-elite-heavy
kind: task
status: done
---
# Elite heavy as the mandatory objective of levels 2 and 4: bp

- goal: Elite heavy look: on-screen scale and steady glow
- agent: bp
- depends_on: task-555-02-health-bar
- inputs: enemy-heavy (vault/reference/gdd/enemies/enemy-heavy.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: A3 look points hold in a -game run; Blueprint doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-555
- usage: included in the executor run of task-555
- runs: 1
- milestone: M2
- started: 2026-11-14T15:25:23Z
- waiting_for: none
- result: Done (a7212db6). BP_Heavy: new event OnBecameElite(VisualScale) scales BodyMesh x1.5 from its floor origin (capsule unchanged), sets StripeGlow 3.0 on its materials and holds the eye slot on MI_RobotEye_Heavy_Glow (the existing telegraph glow, no new colour); OnRecover only restores the plain eye on a regular heavy (IsElite branch). M_RobotMeshy: new StripeGlow parameter (default 0, other robots unchanged): emissive from the yellow texels of the base colour. A3 look seen in -game (rr.Elite.Force 1, rr.Elite.Skip, a regular heavy spawned beside): elite larger than the heavy, eyes and yellow stripes lit while it walks in the dark (Saved/Captures/t555_03_look/lk_02.png, elite-3.png). Seen limit: the bigger body overlaps rock edges since only the look grows (owner Q4). Docs: bp-heavy, bp-robot-meshy-material. Budget overrun: see subtask 01.

## Relations
- [[task-555-elite-heavy]] — parent global task.
