---
id: task-617-01-crosshair-slice
description: "Bp: Owner crosshair kept and imported, M_GroundAimZone draws it black-transparent at about 72 uu in place of the ring"
parent: task-617-ground-aim-crosshair-texture
kind: task
status: in-progress
---
# Ground aim marker: the owner crosshair texture, black transparent, at least three times larger: bp

- goal: The ground aim marker draws the owner crosshair texture instead of the procedural ring, at the size, orientation, opacity and transparency of Q1 to Q4, with its task-616 position, stop, dimming and visibility unchanged. If the size lives in C++, that one change belongs to this slice.
- agent: bp
- depends_on: none
- inputs: task-616-lob-ground-aim-marker (vault/reference/tasks/task-616-lob-ground-aim-marker.md), aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), sys-ground-aim-zone (vault/reference/tech/systems/combat/sys-ground-aim-zone.md), bp-ground-aim-zone-material (vault/reference/tech/blueprints/fx/bp-ground-aim-zone-material.md), C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\e509b1a9-4e10-45c4-8ecb-c11b66de18c3\images\4.png
- expected_output: Art/Source/aim-indicator/owner-crosshair-2026-11-27.png (the owner image copied unchanged, first thing done since the source is in a temp folder); a headless rerunnable import script under Tools/unreal/; the imported texture; M_GroundAimZone updated (Tools/unreal/ground_aim_zone_material.py rerunnable).
- done_when: A1 holds; the project builds; the import script and the material script rerun cleanly; RogueRigs.Weapons.GroundAimZone and RogueRigs.Weapons.Grenade* pass.
- editor_state: decided by the Executor
- token_ceiling: open
- model: open
- tokens: open
- usage: open
- runs: open
- milestone: M2
- started: 2026-11-27T23:40:32Z
- waiting_for: none
- result: open

## Relations
- [[task-617-ground-aim-crosshair-texture]] — parent global task.
