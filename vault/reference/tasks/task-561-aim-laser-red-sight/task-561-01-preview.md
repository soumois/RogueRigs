---
id: task-561-01-preview
description: "Cpp: In-game preview: red, thinner, transparent aim laser with its end dot, one capture sheet compared with the current lime laser, owner go."
parent: task-561-aim-laser-red-sight
kind: task
status: done
---
# Aim laser becomes a thin red laser sight with an end dot: cpp

- goal: In-game preview: red, thinner, transparent aim laser with its end dot, one capture sheet compared with the current lime laser, owner go.
- agent: cpp
- depends_on: none
- inputs: aim-indicator (vault/reference/gdd/art-audio/aim-indicator.md), color-code (vault/reference/gdd/art-audio/color-code.md), readability-rules (vault/reference/gdd/art-audio/readability-rules.md), sys-aim-indicator (vault/reference/tech/systems/combat/sys-aim-indicator.md), Art/Source/aim-indicator/owner-capture-green-unlimited-2026-11-06.webp
- expected_output: see done_when
- done_when: Built and seen in a -game capture sheet next to the before look: C1 red laser from the Muzzle, thinner and more transparent than before, static; C2 red dot on a robot; C3 red dot on a barrel; C4 red dot on a rock or wall; C5 no dot in open space; C6 a frame with burst rifle fire: green shots and impacts distinct from the red laser; C7 a frame with a Shooter targeting laser or enemy shot next to the aim laser, both told apart. Values tuned within the aim-indicator defaults, any value changed written back there as provisional. Ends with the owner go on the capture.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: input 10, cache write 26659, cache read 51652, output 3598
- usage: turns 4, context start 8k peak 27k, resumes 2 (message x2), 1 min, units 0.06 M, USD 0.22
- runs: 1
- milestone: M2
- started: 2026-11-18T07:19:09Z
- waiting_for: none
- result: Built (commits 54a329e3, d9602895) and captured (Saved/Captures/task561-sheet/sheet-full.png, sheet-zoom.png, barrel-fix.png; before Saved/Captures/task561-before). Red thin laser sight: glow plane 9.5 uu sRGB(255,35,25) peak 15 %, pale core plane 1.5 uu sRGB(255,150,140) 50 %; camera-facing end dot 8 uu pale red-white + 6 uu red halo (M_BlobShadow MIDs). Owner 2026-11-18 validated C1, C2, C4-C7, line and dot look, dot blending with the chaser red eye, faint line over the orange miner light ('Corrige juste le baril, le reste est validé'); barrel stop rule changed at owner request: the line stops on the barrel body (GetBarrelBodyRadius), dot on the lid rim accepted ('Go'). Style-guide: 4 pass, 0 fail. Debug command rr.Debug.AimAtBlock added for captures. Defaults of Q1/Q2 kept, nothing written back. ALERT resumed 2 times: cause = the visuel preview gate (owner go on the capture) and the owner-requested barrel correction, both planned owner waits.

## Relations
- [[task-561-aim-laser-red-sight]] — parent global task.
