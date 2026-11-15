---
id: task-560-02-cpp-dead-code
description: "Cpp: remove dead C++ across Source/RogueRigs (unused classes, functions, members, includes, files; Variant_TwinStick per Q3)"
parent: task-560-project-cleanup
kind: task
status: in-progress
---
# Project review: unused and duplicated resources, dead and duplicated C++: cpp

- goal: remove dead C++ across Source/RogueRigs (unused classes, functions, members, includes, files; Variant_TwinStick per Q3)
- agent: cpp
- depends_on: task-560-01-capture-before
- inputs: code-review-m1-hooks (vault/reference/tech/conventions/code-review-m1/code-review-m1-hooks.md), code-review-m1 (vault/reference/tech/conventions/code-review-m1/code-review-m1.md), cpp-standard (vault/reference/tech/conventions/cpp-standard.md), cpp-bp-split (vault/reference/tech/conventions/cpp-bp-split.md), sys-automation-tests (vault/reference/tech/systems/tools/sys-automation-tests.md)
- expected_output: see done_when
- done_when: Every removed symbol had no caller in C++, no reference in Blueprints (reflected-name check of code-review-m1), config or tools; removed reflected classes or properties used by an asset get a CoreRedirect or the asset is fixed; editor and game targets build; all automation tests pass; the result lists what was removed.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-15T05:27:36Z
- waiting_for: none
- result: open

## Relations
- [[task-560-project-cleanup]] — parent global task.
