---
id: task-595-01-oui-logo-menu-logo
description: "Executor: Apply the setting change of the request and check it at light size."
parent: task-595-oui-logo-menu-logo
kind: task
status: done
---
# Réglage: Oui, logo au menu (le logo T_Meta_Logo remplace le titre texte ROGUE RIGS du menu principal, ...: executor

- goal: Apply the setting change of the request and check it at light size.
- agent: executor
- depends_on: none
- inputs: request-families (vault/reference/agents/request-families.md), verification-levels (vault/reference/agents/verification-levels.md)
- expected_output: see done_when
- done_when: A1 to A3 of the global pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-595
- usage: included in the executor run of task-595
- runs: 1
- milestone: M2
- started: 2026-11-24T23:13:39Z
- waiting_for: none
- result: WBP_MainMenu: TitleText removed, LogoImage (T_Meta_Logo at 640 x 181, left, bottom padding 40) first in MenuColumn (c2412e02); docs wbp-main-menu, main-menu, meta-progression-ui-assets updated. A1 seen -game slot 2 at 1920 x 1080, before/after sheet Saved/Captures/T595_Menu/before_after.png, nothing clipped; A2 no new asset or system, existing texture; A3 lint clean. Not captured: other resolutions (light level).

## Relations
- [[task-595-oui-logo-menu-logo]] — parent global task.
