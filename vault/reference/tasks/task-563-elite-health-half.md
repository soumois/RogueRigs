---
id: task-563-elite-health-half
description: "Global task: Halve the health of both elites (heavy and shooter), owner play-test 2026-11-20."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Elites: health -50 %

- request: Owner 2026-11-20, verbatim: "Le boss a trop de PV : réduis-les de 50 %." ("boss" = the elites of levels 2 and 4; there is no boss entity.)
- goal: Both elites have half their current health.
- acceptance: A1 the elite heavy and the elite shooter each spawn with half the health they have before this task (about 20 s of focused fire at the owner level-2 DPS instead of 40 s); A2 the red elite health bar still starts full and empties to 0 at death; A3 nothing else of the elites changes.
- gdd_check: Read objective-variants: the "boss" of the request is the elite (an elite is not the boss; the boss entity stays undefined). No conflict. Edit by default: health half of the 40 s value, both elites.
- verification_level: light
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-563-01-cpp-health
- started: open
- waiting_for: owner answer on Q1
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Les deux élites (heavy et tireur) perdent 50 % de PV ? Défaut : oui, les deux.

## Subtasks
1. task-563-01-cpp-health (vault/reference/tasks/task-563-elite-health-half/task-563-01-cpp-health.md) — cpp: halve the health of both elites
2. task-563-02-doc (vault/reference/tasks/task-563-elite-health-half/task-563-02-doc.md) — doc: update the sys/bp nodes that state the elite health

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-563-01-cpp-health]] — step 1, cpp.
- [[task-563-02-doc]] — step 2, doc.
