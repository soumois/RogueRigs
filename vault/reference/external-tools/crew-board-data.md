---
id: crew-board-data
description: "Crew board data rules: task files read, status mapping, live agent detection from transcripts, cost attribution to agents and subtasks. Open before changing a number."
parent: external-tools-index
kind: doc
---
# Crew board: data and rules

- responsibility: say where each number comes from and how it is derived, so a wrong figure can be traced.
- main_files: in the mod's own repository (see [[crew-board]]): `hooks/register.tsx` (tasks, live agents), `scripts/costs.js` (costs), `scripts/archive.js` (transcripts).
- entry_points: a task scan every `refreshSeconds`, a live poll every 2 s, costs at most every 30 s, the archive every 10 minutes.
- data: `vault/reference/tasks/` and the git history of its `status:` lines, `vault/scripts/cost-rates.json` (weights and prices), `vault/scripts/usage-snapshot.json` (agents whose transcript is gone), transcripts under `~/.claude/projects/<project>/`.
- depends_on: [[orchestrator-runbook]] (the scripts that write statuses and the snapshot), [[cost-log]].
- implements: none.
- gotchas: an agent stopped by the owner in the middle of a tool call stays live for up to 60 minutes; the transcript archive may hold secrets, never commit it.

## Files written
- `vault/.crew-board/costs.json`: one line per ended agent. Commit it: it keeps the figures once Claude Code has deleted the transcripts.
- `crew-board-archive/` beside the mod's folder, local only: compressed transcripts without images, and working files.

## Tasks
Everything is read at start; later only unfinished tasks are re-read (a finished task, done with every subtask done, only when its own node changes), subtasks by modification time. Fields come from the frontmatter and `- key:` lines.

## Statuses shown
To do, In progress, Wait answers, Done, Cancel. Vault `blocked` reads To do (red tag), `review` In progress, `cancelled` Cancel, `wait-answers` Wait answers. Wait answers is also derived: the plan awaits owner confirmation (`confirmed_by_owner: no…`), or the vault says in progress while no live agent is on it.

## Live agents
Running = `finished` false in `agent-<id>.meta.json` and the `.jsonl` written in the last 3 minutes (working under 30 s, else waiting), or silent for up to 60 minutes while its last tool call has no result yet (a build, a capture: shown "in a long tool call"). Each main session written in the last 3 minutes is listed as `relay`, linked to no task. A worker is linked to its subtask by the node name in its prompt, an executor to its global task; a planner to the tasks it created (`created task-NNN` lines of `task-create.js`, or node files it wrote); other agents are not linked.

## Costs
Each agent turn goes to the subtask in progress when it was answered; before the first one starts, to the one that closes next. What belongs to no subtask is split by reason: Planner, Session (the main conversation), Closing (work after the last subtask closed) and, on old tasks only, Undated (agent work whose subtask is unknown). A planner or main session shared by N tasks is split equally. Launches count agents started, in the subtask where they began: 0 means an executor already running did it. An unknown figure reads "not measured", never zero. USD is the API list price, not a bill. The `tokens` lines of the nodes (`included in the executor run`) are used only for the oldest subtasks, which have no agent record.

## Relations
- [[external-tools-index]] — parent index.
- [[crew-board]] — install and screens.
- [[orchestration-protocol]] — who writes the task statuses.
- [[agent-executor]] — the agent whose cost is the executor line.
- [[agent-planner]] — the agent whose cost is the planner line.
