---
id: task-556-02-shell-look
description: "Bp: Elite shooter shell, danger zone and impact visuals, on-screen scale"
parent: task-556-elite-shooter
kind: task
status: done
---
# Elite shooter: ground shots with a zone to leave, lobbed without line of sight: bp

- goal: Elite shooter shell, danger zone and impact visuals, on-screen scale
- agent: bp
- depends_on: task-556-01-ground-shot
- inputs: ground-telegraph (vault/reference/gdd/art-audio/ground-telegraph.md), color-code (vault/reference/gdd/art-audio/color-code.md), enemy-shooter (vault/reference/gdd/enemies/enemy-shooter.md)
- expected_output: see done_when
- done_when: Shell, zone and impact visible in a -game run; Blueprint doc nodes updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-556
- usage: included in the executor run of task-556
- runs: 1
- milestone: M2
- started: 2026-11-14T15:57:00Z
- waiting_for: none
- result: Commits 89207517 (assets, docs). BP_EliteShell created (headless Python BlueprintFactory: MCP BlueprintTools.create opened the parent-class dialog and blocked, editor closed and relaunched): ShellMesh engine Sphere 0.35 with MI_GB_Eye (red), OnImpact spawns NS_HeavySlamImpact with User.Radius. BP_Shooter: GroundShotShellClass = BP_EliteShell_C; OnBecameElite scales BodyMesh x1.5, moves MuzzlePoint to the scaled cannon tip, GlowAmount 60. Seen in -game (L_ArenaM1, rr.Elite.Force 1, rr.Elite.Kind 1, rr.Stress.Peace 1, rr.Elite.Skip): red shell, orange dotted zone with growing white disc, impact ring, ELITE SHOOTER bar (Saved/Captures/t556_02_look/el_08.png, contact_sheet.png). Docs bp-elite-shell (new), bp-shooter updated. Seen: the elite stood at the top screen edge, partly under the HUD alert bar (on-screen floor rectangle of the existing shooter rule).

## Relations
- [[task-556-elite-shooter]] — parent global task.
