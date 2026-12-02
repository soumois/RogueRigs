---
id: task-619-01-mesh-reference-image
description: "Art: Single escort drone without the ring, 4 candidates image-to-image from the owner image, critic pick, keyed copy, kept and listed, owner go"
parent: task-619-orbit-drone-mesh-reference
kind: task
status: done
---
# Single escort drone mesh reference image, without the ring: art

- goal: Single escort drone without the ring, 4 candidates image-to-image from the owner image, critic pick, keyed copy, kept and listed, owner go
- agent: art
- depends_on: none
- inputs: orbit-drones (vault/reference/gdd/weapons/orbit-drones.md), task-607-arc-turret-mesh-reference (vault/reference/tasks/task-607-arc-turret-mesh-reference.md), Art/Source/arc-turret-icon/mesh-reference/, Art/Source/orbit-drones-icon/20261126-150214-orbit-drones-icon-2.png, C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\e509b1a9-4e10-45c4-8ecb-c11b66de18c3\images\5.png, Tools/art/kie_image.js
- expected_output: Art/Source/orbit-drones-icon/mesh-reference/: the owner image (keep), the kept image, its keyed transparent PNG, prompt, run log, critic review; orbit-drones mesh_reference line updated with the file names.
- done_when: A1 to A6 of the global hold; the style-guide critic picked the kept candidate among 4; the owner saw the kept image as a markdown link and gave his go.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 8, cache write 33043, cache read 64470, output 4099
- usage: turns 4, context start 9k peak 33k, resumes 1 (message x1), 1 min, units 0.07 M, USD 0.26
- runs: 1
- milestone: M2
- started: 2026-12-02T00:05:30Z
- waiting_for: none
- result: Kept c3 of 4 image-to-image candidates (critic: only pass, real three-quarter view): magenta PNG, keyed PNG, owner image, prompt, run log, review in Art/Source/orbit-drones-icon/mesh-reference/, listed in orbit-drones mesh_reference. Owner go 2026-12-02: he made the Meshy mesh Rusty Space Hopper from 20261202-010601-orbit-drone-mesh-reference-3.png (integrated by task-621).

## Relations
- [[task-619-orbit-drone-mesh-reference]] — parent global task.
