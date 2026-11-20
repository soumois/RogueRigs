---
id: task-564-02-build
description: "Bp: apply the chosen colour to both elites"
parent: task-564-elite-own-colours
kind: task
status: done
---
# Elites: own main colour each: bp

- goal: apply the chosen colour to both elites
- agent: bp
- depends_on: task-564-01-preview
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), color-code (vault/reference/gdd/art-audio/color-code.md)
- expected_output: see done_when
- done_when: Both elites use the owner-picked main colour in game; eyes and stripes glow steadily; regular robots unchanged.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-564
- usage: included in the executor run of task-564
- runs: 1
- milestone: M2
- started: 2026-11-20T11:49:16Z
- waiting_for: none
- result: Commit after 8d30d5a3: M_RobotMeshy EliteTint (6b55a190) driven by EliteMainAmount 1 in OnBecameElite of BP_Heavy and BP_Shooter; MI_Heavy_Body mask (0,-1,1) bias 0.08 ref 0.152 colour bordeaux (0.16, 0.008, 0.025), MI_Shooter_Body mask (-1,1,0) bias 0.08 ref 0.357 colour copper (0.479, 0.171, 0.033), amount 0 so regular robots unchanged. Elite shooter VisualScale 1.75 (C++ config, owner 'agrandit encore un peu'), muzzle now computed from VisualScale. Heavy eyes unchanged (owner did not answer). Preview assets and script deleted. Test RogueRigs.RunFlow.EliteObjective passed; seen in game (t564_03_kind0/1).

## Relations
- [[task-564-elite-own-colours]] — parent global task.
