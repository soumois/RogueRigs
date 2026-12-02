---
id: task-579-04-rare-ore-mesh-wire
description: "Bp: vein and shard actors use the new meshes with beacon and pickup working"
parent: task-579-rare-ore-dig-objective
kind: task
status: done
---
# New secondary objective: rare ore veins dug and picked up: bp

- goal: vein and shard actors use the new meshes with dig and pickup working (beacon removed by the owner 2026-12-02)
- agent: bp
- depends_on: task-579-03-rare-ore-mesh-import
- inputs: objective-variants (vault/reference/gdd/run/objective-variants.md), Art/Source/rare-ore/
- expected_output: see done_when
- done_when: In a game run all veins and shards show the crew-built meshes approved in task-579-03 (with the per-vein variation it decided); dig, pop and pickup work (no beacon: removed by the owner 2026-12-02, "retire juste la light qui clignote") as in the logic subtask; RareOre is back in the draw (`GetBuiltTypes` in `Objectives/RRSecondaryObjectiveSubsystem.cpp`, taken out by [[task-583-oui-retire-retirer-minerai]], owner 2026-11-22) with the draw checks of `RRArmoredCrateTests` (4 built types) and `RRRareOreTests` (built type, drawn at least once; drop the unforced no-vein check) and the sample test list restored.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-579
- usage: included in the executor run of task-579
- runs: 1
- milestone: M2
- started: 2026-12-02T11:41:46Z
- waiting_for: none
- result: RareOre back in GetBuiltTypes (task-583 source revert), quarter turn per vein from a hash of its cell (RRArenaGridRareOre.cpp BeginRareVeins); tests RogueRigs.RareOre 2/2, ArmoredCrate 3/3, SecondaryObjective.Sample 1/1; game run Saved/Captures/t579_04_veins: veins 0-3 show the crew mesh, vein 0 dug by the drone, shard picked up, RARE ORE 0/5 -> 1/5. Beacon void (owner). Run over budget: cause in the global (long owner preview loop on 03).

## Relations
- [[task-579-rare-ore-dig-objective]] — parent global task.
- [[task-583-oui-retire-retirer-minerai]] — took rare ore out of the draw; this subtask puts it back.
