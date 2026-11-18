---
id: task-561-aim-laser-red-sight
description: "Global task: aim laser becomes a thin, transparent, static red laser sight with an end dot, unlike the green player shots."
parent: tasks-done-index
kind: task
status: done
---
# Aim laser becomes a thin red laser sight with an end dot

- request: Owner 2026-11-18, conversation relayed by the main session: a player who watched the trailer thought the aim laser dealt the damage and did not notice the projectiles (owner trailer screenshot, temporary, discussion only). Cause found in the vault: the aim laser (bright lime green, task-469) and the player laser shots, muzzle flashes and impact bursts of the burst rifle and turrets (green, task-464/465) share the same green, so a continuous green line ending on a robot with green impacts reads as the weapon. Muzzle flash, impact burst, shot sound and impact sound already exist (not proposed). Owner rejected removing the line ("c'est un auto-shooter où on vise") and rejected white ("un laser de visée c'est vert ou rouge dans l'imaginaire; blanc ferait pauvre pour quelque chose qu'on voit tout le temps"). Approved direction: 1. aim laser red, thinner, static, fairly transparent, from the rifle Muzzle, ending with a bright red dot where it touches (robot, barrel, rock or wall), the real-world laser-sight code; this knowingly reverses the "never red" rule; the distinction from enemy red is kept because enemy shots and the shooter targeting laser are red moving lines from a robot, while the player's is static, thin, from the miner's gun, with an end dot. 2. A trail on the player laser shots only: burst rifle and turret bullets (green, player laser green family); shotgun pellets keep the normal white-gold bullet look, no trail. Owner final go, verbatim: "oui tu peux lancer ça". This global covers point 1. Owner answer 2026-11-18 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1, Q2, Q3 accepted.
- goal: The miner aim laser reads as a laser sight, not as the weapon: thin, static, fairly transparent red line from the rifle Muzzle, ending with a bright red dot on what it touches.
- acceptance: A1 the aim laser is red (values of aim-indicator), visibly thinner and more transparent than before, static, starting at the rifle Muzzle; A2 a bright red dot shows where it touches a robot, a barrel, a breakable rock and an arena wall, round and readable from the game camera; no dot when nothing is hit; A3 length, stop rules, light mask fade, death hide and mouse and stick behaviour unchanged; A4 on one frame with a firing burst rifle the green shots, flashes and impacts and the red aim laser are told apart at a glance; A5 with a Shooter targeting laser or enemy shot on screen, the aim laser is not confused with it (static, thin, dotted, from the miner); A6 player shots, flashes and impacts unchanged; no gameplay change.
- gdd_check: Read aim-indicator, color-code, readability-rules. Conflict: aim-indicator ("never red", lime green colour, 3 uu core + 8 uu glow, "Reticle: none at the laser end"), color-code Aim laser row and readability-rules line "The miner aim laser is white-gold, never red" (stale since task-469) all contradict the request; the owner reversed them knowingly (2026-11-18), edits below rewrite the three nodes. Kept: weapon-agnostic, length and stop rules of task-468, light mask, visibility, miner only, no gameplay effect. open values: red, widths, opacity, dot size: defaults proposed in Q1/Q2, written provisional. Milestone M3 (juice) as the node says. No code read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-18, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-18T07:19:09Z
- waiting_for: none
- executor_tokens: input 134, cache write 170261, cache read 7190728, output 57166
- executor_usage: runs 1, turns 63, context start 16k peak 170k, resumes 3, 17 min, units 1.22 M, USD 3.43
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Aim laser is a thin static red laser sight with a red end dot (commits 54a329e3, d9602895, doc 7be73602). Acceptance A1-A6 validated by the owner on the captures 2026-11-18 (Saved/Captures/task561-sheet/sheet-full.png, sheet-zoom.png, barrel-fix.png); barrel stop rule changed at owner request: the line stops on the barrel body, dot on the lid rim. ALERT on task-561-01: 2 resumes for the preview gate and the barrel correction.

## Questions
Decided 2026-11-18 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-18.
- Q1 Aim laser values. Default: red body about sRGB (255, 35, 25), paler core about sRGB (255, 150, 140); core about 1.5 uu at about 50 % opacity, glow about 4 uu each side at about 15 % (was 3 uu + 8 uu); static, no pulse; all provisional, adjusted on the preview capture.
- Q2 End dot. Default: about 8 uu across, fully opaque, pale red-white centre with a soft red halo about 6 uu, camera-facing, static; on robots (shield included), barrels, rocks and walls; no dot when the line hits nothing.
- Q3 Verification level. Default: standard (one in-game preview slice with capture ending on your go, then the doc).

## Subtasks
1. task-561-01-preview (vault/reference/tasks/task-561-aim-laser-red-sight/task-561-01-preview.md) — cpp: In-game preview: red, thinner, transparent aim laser with its end dot, one capture sheet compared with the current lime laser, owner go.
2. task-561-02-doc (vault/reference/tasks/task-561-aim-laser-red-sight/task-561-02-doc.md) — doc: Update sys-aim-indicator to the red laser sight and its end dot.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-561-01-preview]] — step 1, cpp.
- [[task-561-02-doc]] — step 2, doc.
