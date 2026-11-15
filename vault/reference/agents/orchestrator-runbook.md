---
id: orchestrator-runbook
description: "Orchestrator how-to: git, editor start and stop, delegation prompt, starting a task and closing a subtask with the vault scripts, dashboard. Open when taking over."
parent: agents-index
kind: note
---
# Orchestrator runbook

Complements [[execution-protocol]] (the rules) with the commands that worked from task-013 to task-029. Writing a plan: [[task-spec]].

## Git
- The repo path is in the global `safe.directory`: plain `git` works. The pre-commit hook is installed (`core.hooksPath = vault/scripts/hooks`) and runs the vault lint; never skip it.
- `node vault/scripts/lint.js [--write] [--all]` (task-532): every error is printed, always; by default only the warnings of vault files that differ from HEAD (modified, staged or untracked), plus the summary line, which counts all warnings and says how many are hidden (`N warning(s) (K hidden, --all shows them)`). `--all` prints every warning, the pre-commit hook warning included. Exit code (1 on any problem) and `--write` are unchanged.
- Commit only the files you edited, by name (`git commit -m "..." -- <file> <file>`): the agent also edits vault docs, and `-- vault` sweeps its unfinished work into your commit.

## Editor
- Exe: `C:\Program Files\Epic Games\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe "<repo>\RogueRigs.uproject"`.
- `node Tools/unreal/ue.js editor open | close | status` launches it, waits until `http://127.0.0.1:8000/mcp` answers and closes it ([[build-toolchain]]); no curl or sleep loop.
- Close it and handle a blocked close as in [[orchestrator-script-quirks]].
- C++ subtasks: editor closed. Blueprint subtasks: editor open.

## Delegation
The Executor launches only `style-guide` since owner 2026-11-05 ([[agent-executor]]); the specialist definitions are removed (owner 2026-11-11, task-503 Q9). The rules below apply to that call.
- One background `Agent` call per subtask; the description must start with the subtask id (cost tracking).
- Prompt: the node path (the subtask path as given by the `next:` line or the global `## Subtasks`, never rebuilt), the reading protocol, then notes: editor state, "do not modify task node status, model, tokens, runs fields", commit message `task-NNN-SS-slug: <summary>` with the session's Co-Authored-By line, and what to report.
- Resolved paths (owner 2026-10-06): the Orchestrator resolves once, through _paths.md, the path of every node a subtask needs (its inputs and the docs to update) and lists those paths in the prompt; the agent reads them directly instead of descending from root again. Re-reading these files in each new subtask is the accepted cost of independent subtasks with a small context; never merge subtasks to save that reading.
- Doc subtask ([[agent-doc]]): written by the Executor itself from its own commits ([[agent-executor]] `doc_subtask`), not delegated. Closed with `task-next.js` like any subtask.
- On "turn limit": `SendMessage` to the same agent: continue, commit what works first.
- The previous run's left-over files: tell the next agent to inspect `git diff` and finish them.

## Fields written by the status scripts
- `task-status.js` moves a global task to tasks-done-index when it is set to done.
- `started`: every node carries `- started:` (`open` at creation). Each `task-status.js status=in-progress` (so `task-start.js` and `task-next.js` too) writes the UTC time to the second (`2026-10-26T23:35:54Z`), replacing the previous value or inserting the bullet before `result` on older nodes.

- Cancelling: `node vault/scripts/task-status.js <global>.md status=cancelled [result=<why>]` moves the global to tasks-done-index (line ending `Status cancelled.`), sets each of its subtasks that is not done to `cancelled` and its `next_step` to `none`; lint and commit those files by path. Setting another status moves it back to tasks-to-do-index.
- Waiting for the owner: `node vault/scripts/task-status.js <path>.md status=wait-answers "waiting_for=<question or owner action>"` (refused without `waiting_for=`) writes `- waiting_for:` (inserted before `result` on older nodes); a global stays in tasks-to-do-index with `Status wait-answers.`. Any later status, including through `task-start.js` and `task-next.js`, resets it to `none`. Every node carries `- waiting_for: none` at creation.

## Starting a task
- `node vault/scripts/task-brief.js <global-id>` (owner 2026-11-15): the Executor's first call. Prints `git status`, runs `task-start.js` and writes `Saved/Brief/<global-id>.md` (role, protocol, level, task and role nodes, tool list), named on its last line `brief: <path>`; one read replaces the separate ones.
- `node vault/scripts/task-start.js <global-id>` (no `.md`): refuses unless `confirmed_by_owner: yes`; picks the global `next_step` subtask if not done, else the first `todo` one of `## Subtasks`; sets both `in-progress` and `next_step` through `task-status.js`, lints and commits only those vault files (`<subtask>: in-progress`). A second run changes nothing and exits 0 (it prints `<global>: already in-progress at <sub>; nothing to do.`). Output: only action lines (ALERT lines, lint problem lines and `N problem(s)`, hook and git errors, the `git log --oneline -1` line, refusals); dropped: lint `warn:` and `vault OK` lines, git LF/CRLF warnings, the record-cost summary line, Node stack traces. A failing child prints `<child> failed (exit N):` then its own text and the script exits with its code. After the commit, `left: <git status --porcelain line>` lists committed files still modified or untracked (`usage-snapshot.json` excluded). The last line is `next: <absolute path of the started subtask>` (also on the idempotent run) or `next: none`; open that path directly. Refusals and failures print no `next:` line and exit 1. Later subtasks start through `task-next.js`.

## Closing a subtask
1. Check the result against `done_when`.
2. `node vault/scripts/task-next.js <global> <subtask> <runs> "<result>" [<next-global> <next-subtask>]`: records the cost, closes the subtask (and the global when it was the last one), starts the next one, lints and commits only those vault files. Without next arguments it starts the next open subtask of the same global (owner 2026-11-15). Same filtered output and `left:` lines as `task-start.js`; the last line is `next: <absolute path of next-global/next-subtask.md>` or `next: none`. It prints an ALERT line per budget overrun (units over `token_ceiling`, large start context, turn limit, resume, executor run over the budget of the level of the global, read from the table of [[verification-levels]]; it never blocks the closing): write the cause in the subtask `result` and tell the main session. `task-status.js` refuses `status=done` on a subtask whose `tokens` is still `open`. Every refusal of `task-next.js` (missing next arguments while the global keeps an open subtask, a double-bracket link to an unknown id in the result, the closing gate, a missing node, field or index line) comes before its first write and ends with `Nothing changed.`; after a late failure (lint, hook, commit) the same command, rerun, finishes the close without a second cost row ([[orchestrator-script-quirks]]).
3. `node vault/scripts/crew-board.js "<note in French>"` writes `Saved/CrewBoard/crew-board.html`; publish it as an artifact for the owner when asked.

## Pitfalls
Script, git, editor, shell and permission pitfalls: [[orchestrator-script-quirks]]. Owner rules: [[orchestrator-lessons]].

## Relations
- [[agents-index]] — parent index.
- [[orchestration-protocol]] — the rules this runbook applies.
- [[orchestrator-lessons]] — owner rules and planning lessons.
- [[cost-log]] — filled by record-cost.js.
- [[orchestrator-script-quirks]] — defects of the scripts used here and their workarounds.
- [[agent-doc]] — rules of the doc subtask the Executor writes.
- [[verification-levels]] — the budget table the closing alert reads.
