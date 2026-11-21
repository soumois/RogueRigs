---
id: task-576-03-point-blank-game-check
description: "Capture: One -game run with robots against the miner, shot at contact, frames to the owner"
parent: task-576-point-blank-robot-hits
kind: task
status: done
---
# Burst rifle shots must hit robots very close to the miner: capture

- goal: One -game run with robots against the miner, shot at contact, frames to the owner
- agent: capture
- depends_on: task-576-02-point-blank-fix
- inputs: burst-rifle (vault/reference/gdd/weapons/burst-rifle.md)
- expected_output: see done_when
- done_when: C1 the cursor on a chaser in contact with the miner, shot, shows a hit (damage number or impact burst) on the frame; C2 the cursor on a heavy in contact below the miner on screen, shot, shows a hit; C3 the shot or its muzzle flash is at the rifle Muzzle, not ahead of the miner centre; C4 the aim laser points as Q7 decides while the cursor is on a robot; frames sent to the owner, unverified points said plainly.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-576
- usage: included in the executor run of task-576
- runs: 3
- milestone: M2
- started: 2026-11-21T01:32:29Z
- waiting_for: none
- result: 3 -game launches (recon task576-recon, task576-pointblank, task576-pointblank2), cursor put with rr.Debug.Cursor, miner invulnerable. First run defect: with the cursor on the lower body of a heavy below the miner the laser pointed off the heavy (Saved/Captures/task576-pointblank/pbh_00.png): the cursor ray only tested the hit capsule, much narrower than the heavy's arms and legs. One focused correction, commit 03750f47: the robot under the cursor is the one whose visible body (bounds of its visible meshes plus its hit capsule) the cursor ray crosses, candidates from a 200 uu sphere sweep (MouseAimRobotSearchRadius, technical, provisional); PointBlank gains a legs cursor case (chaser 768/768, heavy 768/768); RogueRigs.Weapons 17/17, Turret plus PlaceTurretInputKillsRobot 8/8. Second run, Saved/Captures/task576-pointblank2: C1 seen (pbc_00 rifle aimed at the chaser in contact on the right, pbc_01 three 10 damage numbers on it, killed in pbc_02); C2 seen (pbh_01 heavy in contact below the miner on screen, cursor on its legs, damage numbers and an impact flash on it, no shot or laser going elsewhere); C3 seen (muzzle flash at the rifle beside the miner hand, pbc_01); C4 consistent but not visible as a line: per Q7 the laser follows the aim and is cut at the first robot, and a robot in contact sits on the Muzzle, so no laser is drawn while the cursor is on it (pbc_00, pbh_01); after the chaser died the laser went back to the floor point under the cursor (pbc_01). Owner sheet: Saved/Captures/task576-pointblank2/owner_sheet.png. ALERT: executor run over the standard budget (88 turns, 1.84 M units at the 02 closing): counts subtask 01's earlier run (59 turns) plus the in-game body defect and its fix.

## Relations
- [[task-576-point-blank-robot-hits]] — parent global task.
