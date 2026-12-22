---
id: crew-board
description: "Crew board: Claude mod showing vault tasks, subtasks, running agents, tokens and cost in a pane. Open to install, use or change it."
parent: external-tools-index
kind: doc
---
# Crew board

- responsibility: follow the dev crew in real time: tasks as cards (newest number first), their subtasks, the agents running now, tokens, units and launches.
- main_files: outside this repository, in its own git repository `C:/Workspace/crew-board`, shared by every project with a task vault: `hooks/register.tsx` (the mod), `types/index.d.ts` (state contract), `scripts/` (costs, archive, icons), `README.md`. Until 2026-12-22 it lived in `Tools/crew-board` (git history).
- entry_points: the pane opens at session start (option `openAtStart`); `/crew` or the "Crew board" button above the prompt reopen it. It shows only when the conversation's folder, or one above it, holds `vault/reference/tasks`.
- data: see [[crew-board-data]]. The mod writes one file here, `vault/.crew-board/costs.json`, and never a task node.
- depends_on: Claude Code with mods enabled, `node` on the PATH, the vault task nodes.
- implements: none (dev tooling, no gdd node).
- gotchas: native buttons keep the app's own colours and the text inside a button ignores colour props, so card text sits outside buttons; the whole-card click is transparent button rows laid over the card; icons are SVG and show on desktop surfaces only (terminal shows a coloured glyph).

## Install
Set in `~/.claude/settings.json`, `env`: `CLAUDE_CODE_PLUGIN_DIRS` = absolute path of the mod's folder and `CLAUDE_CODE_PLUGIN_DIR_WATCH` = `1`, then start a new session. Options (`plugin.json`): `refreshSeconds` (5), `openAtStart`, `archive`, `archiveDir`.

## Screens
- List: status filters with their counts, keyword search, page number, task number, sort by newest or cost, one card per task. A click anywhere on a card opens it.
- Task: title, status, description, agents running, then three foldable tables with the same fields (input, cache write, cache read, output, total, units, USD, launches): total cost, cost by agent, cost by subtask; then the subtasks.

## Check
From the mod's folder, `claude plugin validate .` and `claude plugin test .`; use the `claude` build of the desktop app, the older one on the PATH knows neither the module format nor `plugin test`.

## Relations
- [[external-tools-index]] — parent index.
- [[crew-board-data]] — sources and rules behind every number.
- [[crew-board-assets]] — the mascots and the palette.
- [[orchestration-protocol]] — the task statuses the board shows are the ones its steps write.
