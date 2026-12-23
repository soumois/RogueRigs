# Rogue Rigs — instructions for AI agents

Rogue Rigs is a top-down roguelite auto-shooter built with Unreal Engine 5.8, C++ first.

## Source of truth
All design, agent definitions, technical docs, production plans and tasks live in `vault/`.
1. Read `vault/root.md`, then `vault/_navigation.md`, and follow them strictly: descend through the indexes, never search the vault.
2. Before creating or modifying anything in `vault/`, read `vault/_authoring.md`.
3. A value marked `open` is undecided. Never invent it: report it.

## Hard rules
- No AI calls at runtime. AI is a development tool only.
- Gameplay logic in C++ (`Source/RogueRigs/`). Blueprints are a thin layer: placement, events calling C++, a few visual effects.
- Every Blueprint change updates its doc node in `vault/reference/tech/blueprints/`.
- Never put secrets in the repository.
- Shared tools of `C:/Workspace/crew-kit` (README there): `wait.js` to wait for a job (never a long `sleep`, a hook refuses it; a sub-agent adds `--agent`, one wait per turn, and runs it again in the next turn while the job is not over), `shots.js` to look at or compare several frames. A lone `·` answered after a "cache refresh" reminder is that kit's doing.
- Every image or prompt is labelled "keep" (goes in the repo, `Art/Source/<asset>/`, and is listed in a vault node) or "temporary" (discussion only, e.g. the rejected variant of a pair). Temporary files go in `Saved/Scratch/` (git-ignored), never in `Art/Source/`. Never leave an unlabelled file untracked, and never delete an untracked art file before checking the vault (handovers, task `expected_output`) for references.
- After editing the vault: `node vault/scripts/lint.js --write`, fix all problems, then commit.

## Build
Unreal Engine 5.8 with the MSVC 14.50 toolchain (Visual Studio 2026). Project file: `RogueRigs.uproject`.
