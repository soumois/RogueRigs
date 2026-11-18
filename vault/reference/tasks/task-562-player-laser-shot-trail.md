---
id: task-562-player-laser-shot-trail
description: "Global task: Burst rifle and turret laser bullets leave a short green tapering trail so the projectiles are noticed; shotgun pellets unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Trail on the player laser shots (burst rifle, turrets)

- request: Owner 2026-11-18, conversation relayed by the main session: a player who watched the trailer thought the aim laser dealt the damage and did not notice the projectiles (owner trailer screenshot, temporary, discussion only). Cause found in the vault: the aim laser (bright lime green, task-469) and the player laser shots, muzzle flashes and impact bursts of the burst rifle and turrets (green, task-464/465) share the same green, so a continuous green line ending on a robot with green impacts reads as the weapon. Muzzle flash, impact burst, shot sound and impact sound already exist (not proposed). Owner rejected removing the line ("c'est un auto-shooter où on vise") and rejected white ("un laser de visée c'est vert ou rouge dans l'imaginaire; blanc ferait pauvre pour quelque chose qu'on voit tout le temps"). Approved direction: 1. aim laser red, thinner, static, fairly transparent, from the rifle Muzzle, ending with a bright red dot where it touches (robot, barrel, rock or wall), the real-world laser-sight code; this knowingly reverses the "never red" rule; the distinction from enemy red is kept because enemy shots and the shooter targeting laser are red moving lines from a robot, while the player's is static, thin, from the miner's gun, with an end dot. 2. A trail on the player laser shots only: burst rifle and turret bullets (green, player laser green family); shotgun pellets keep the normal white-gold bullet look, no trail. Owner final go, verbatim: "oui tu peux lancer ça". This global covers point 2. Owner answer 2026-11-18 (relayed by the main session, verbatim): "ok" = the plan and the defaults of Q1, Q2 accepted.
- goal: The player laser projectiles are noticed as what deals damage: burst rifle and turret bullets leave a short green trail; shotgun pellets keep their normal bullet look.
- acceptance: A1 each burst rifle bullet leaves a short tapering green trail of the player laser green family (pale at the bullet, fading to transparent dark green), visible in motion from the game camera; A2 turret bullets carry the same trail; A3 shotgun pellets unchanged, no trail; A4 at impact the trail ends with the bullet and fades within about 0.1 s, no streak left hanging, the impact burst and damage number stay readable; A5 the Shooter is still spotted in under a second with shots on screen; A6 bullet speed, damage and collision unchanged.
- gdd_check: Read color-code, readability-rules. Player laser shots row: green of the owner reference, task-464; impact burst row task-465; shotgun pellets row white-gold, unchanged. No conflict: a trail stays in the player laser green family, never the Shooter acid green; readability rule "Shooter spotted in under a second with green shots on screen" kept. open values: trail length, width, fade: default proposed in Q1, written provisional. Rules versus rendering: bullet speed, damage, collision unchanged. No code read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-18, "ok")
- milestone: M2
- next_step: none
- started: 2026-11-18T07:20:33Z
- waiting_for: none
- executor_tokens: input 164, cache write 314982, cache read 9319996, output 50922
- executor_usage: runs 1, turns 80, context start 16k peak 182k, resumes 2, 107 min, units 1.58 M, USD 4.46
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. A1 rifle bullets leave a 160 x 15 uu green tapering trail (pale head to transparent dark green), owner go on the preview; A2 turret bullets carry the same trail; A3 shotgun pellets unchanged, no trail; A4 trail dies with the bullet at impact, no hanging streak, bursts and numbers readable, plus a spawn-point clip so no streak is drawn behind the miner or turret; A5 Shooter spotted at once among shots (task562-final); A6 no C++, speed, damage or collision change. Assets M_PlayerShotTrail, TrailMesh on BP_Projectile and BP_TurretBullet, builder Tools/unreal/shot_trail.py; doc bp-player-shot-trail-material. Budget: ALERT at closing, 80 turns and 1.58 M units over 1.5 M: cause an extra before capture from the side, a spawn-clip correction round, and a stale editor (opened outside this run) that had to be closed and its BP_TurretBullet save reverted.

## Questions
Decided 2026-11-18 (owner "ok"): every default below is accepted; values provisional, owner 2026-11-18.
- Q1 Trail look. Default: straight streak behind the bullet, about 100 uu long, as wide as the bullet at its head tapering to nothing, pale white-green at the head through bright green to transparent dark green at the tail, unlit and additive; fades within about 0.1 s after impact; same trail for burst rifle and turrets; all provisional, adjusted on the preview capture.
- Q2 Verification level. Default: standard (preview on the burst rifle with your go, then turrets, one capture, doc).

## Subtasks
1. task-562-01-preview (vault/reference/tasks/task-562-player-laser-shot-trail/task-562-01-preview.md) — bp: In-game preview: trail on the burst rifle bullets only, one capture sheet compared with the current shots, owner go.
2. task-562-02-turret-trail (vault/reference/tasks/task-562-player-laser-shot-trail/task-562-02-turret-trail.md) — bp: Give the turret laser bullets the same trail as the approved burst rifle trail.
3. task-562-03-capture (vault/reference/tasks/task-562-player-laser-shot-trail/task-562-03-capture.md) — capture: Final -game capture of the shot trails.
4. task-562-04-doc (vault/reference/tasks/task-562-player-laser-shot-trail/task-562-04-doc.md) — doc: Update the sys-* and bp-* nodes of the burst rifle and turret shot visuals changed by the trail.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-562-01-preview]] — step 1, bp.
- [[task-562-02-turret-trail]] — step 2, bp.
- [[task-562-03-capture]] — step 3, capture.
- [[task-562-04-doc]] — step 4, doc.
