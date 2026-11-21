---
id: art-prompts
description: "Method for generating 2D reference art: locked style phrases, the 'keep this exact image, change only X' loop, and where each verbatim prompt chain lives."
parent: art-audio-index
kind: note
---
# Art prompts — method

Reference images are generated in ChatGPT image generation. The prompts are stored verbatim in the chain nodes below. They are inputs for the art agent and for any new asset in the same style.

## Locked style phrases (reuse first)
- Look: "flat-shaded low-poly", "visible facets", "no textures", "no UI, no text".
- Scene camera: "steep top-down camera (almost vertical, slight perspective), 16:9".
- Light: "strong directional light with lifted shadows so everything stays readable".
- Floor: "large cracked faceted stone plates, painted look, fine crack lines, plate edges catching the light, dark violet-magenta, no pebbles, no rubble" (owner 2026-10-21, provisional, task-273; was "clean, flat, slightly dark, subtle large facets, no pebbles").
- Character sheets: plain light grey background, three-quarter top view. Turnaround for 3D: plain white background, even neutral lighting, no shadows.
- Rigs side: "patched, mismatched white and teal", rust, "repaired, bolted and improvised"; no yellow, green, blue or violet ([[color-code]]).
- Corporate side: "clean industrial", red eyes, small yellow logo plate, rigid mechanical parts only.

## Iteration loop
1. One full prompt describes the sheet or scene. Later prompts open with "Same art style as the previous images".
2. Every correction opens with "Keep this exact image: same X" and changes ONE thing ("Only change ...").
3. Correction prompts assume the previous image is attached. A prompt alone does not reproduce an image.
4. The validated image is the one saved in `vault/assets/`.

## Validated images
- `keyart.jpg` — full arena ([[art-prompts-arena-final]]).
- `enemies-lineup.jpg` — the four corporate robots ([[art-prompts-robots]]).
- `rigs-lineup.jpg` — miner, drone, turret ([[art-prompts-rigs]]).
- `miner-turnaround.jpg` — front, side, back T-pose sheet for 3D ([[art-prompts-rigs]]).
- `shield-turnaround.webp` — the shield chaser riot shield, front, side, back ([[art-prompts-shield]]).
- `drone-turnaround.webp` — the drone, front, side, back, source of the Meshy mesh ([[art-prompts-drone]]).
- `shooter-turnaround.webp`, `heavy-turnaround.webp`, `kamikaze-turnaround.webp`, `chaser-turnaround-v2.webp` — owner sheets for the next Meshy meshes ([[art-prompts-robots-meshy]]).
- `chest-turnaround.webp` — the bonus chest supply locker, front, side, back ([[art-prompts-chest]]).
- `loading-screen-background.png` — the loading screen illustration ([[art-prompts-loading-screen]]).
- `console-c2-turnaround.webp` — the field uplink console (C2 uplink mast), front, side, back, source of the Meshy mesh ([[art-prompts-console]]).

## Relations
- [[art-audio-index]] — parent index.
- [[art-prompts-arena-draft]] — first arena prompt and the floor cleanup.
- [[art-prompts-arena-final]] — final arena prompt and the miner pose fix.
- [[art-prompts-robots]] — corporate robot sheet and its four corrections.
- [[art-prompts-rigs]] — miner, drone, turret sheet, drone fix, T-pose.
- [[art-prompts-shield]] — shield chaser riot shield: sheet, Meshy views, raw mesh, open texture steps.
- [[art-prompts-robots-meshy]] — shooter, heavy, kamikaze, chaser v2: Meshy prompts and owner sheets, views not made yet.
- [[art-prompts-drone]] — drone turnaround prompt as used, Meshy mesh files, game meshes.
- [[art-prompts-miner]] — miner A-pose turnaround prompt for ChatGPT, images to attach; the owner makes the 3D.
- [[art-prompts-burst-rifle]] — burst rifle four-view turnaround prompt for ChatGPT, images to attach; the owner makes the sheet.
- [[art-prompts-xp-core]] — four any-angle proposals to replace the big XP chip; choice open.
- [[art-prompts-rock-top-texture]] — tileable painted rock top texture for the slab material: prompt, seam method, review.
- [[art-prompts-floor-texture]] — ChatGPT prompts for the tileable painted floor of cracked faceted plates: chain, seam method, review.
- [[art-prompts-space-background]] — ChatGPT prompts for the two tileable void space layers (deep washes, cloud wisps): chain, seam method, review.
- [[art-prompts-rock]] — rock and ore look proposals: per-cell blocks versus continuous slab; choice open.
- [[art-prompts-special-barrel]] — special barrel new explosive object: four non-barrel proposals, critic verdicts, owner pick and turnaround.
- [[art-prompts-black-box]] — black box Rig wreck: four proposals, critic verdicts, owner pick A (crashed recorder pod), turnaround for Meshy.
- [[art-prompts-rare-ore]] — rare ore vein and shard: five look proposals, critic verdicts, owner pick and turnaround.
- [[art-prompts-chest]] — bonus chest supply locker: validated turnaround sheet and its prompt.
- [[art-prompts-card-back]] — level-up card back, neutral grey candidate: prompt, delivery to 1000 x 1440.
- [[art-prompts-console]] — console C2 uplink mast: turnaround prompt, owner words, mesh decisions, Meshy files.
- [[art-prompts-turret]] — turret Meshy meshes: optimised and unoptimised zips, counts, files.
- [[art-prompts-extractor]] — extractor (shuttle) Meshy mesh: owner words, files, measures, 50,000 triangle budget.
- [[burst-rifle-mesh]] — burst rifle Meshy mesh (Aqua Wasteland Carbine): owner words, files, measures, budget.
- [[art-prompts-heal-pickup]] — heal pickup crystal variants: Kie.ai prompt, 3-up sheet, self-review.
- [[art-prompts-main-menu-background]] — main menu background: Kie.ai prompt, 3 variants, self-review.
- [[art-prompts-loading-screen]] — loading screen illustration: Kie.ai scene prompt, two corrections, style review.
- [[art-prompts-itch-trailer-endcard]] — itch.io trailer end-card key art: Kie.ai scene prompt, one correction, style review.
- [[art-prompts-shop-screen]] — ChatGPT text prompt for design and game-feel proposals of the shop screen, with screenshot.
- [[art-prompts-shop-screen-mockup]] — ChatGPT's answer: shop screen mockup and asset sheet from the owner, elements taken.
- [[art-prompts-level-end-screen]] — ChatGPT mockup prompt of the end-of-level stats screen in the Spare Parts look, one attachment.
- [[art-prompts-level-end-screen-mockup]] — ChatGPT's answer: level-end mockup and asset sheet from the owner, elements taken, 3x3 method.
- [[art-prompts-pause-menu-mockup]] — pause menu mockup, Kie.ai image-to-image from the level-end mockup: prompt, image, credits.
- [[art-prompts-death-screen-mockup]] — death screen mockup, Kie.ai image-to-image from the level-end and pause mockups: prompt, image, credits, review.
- [[art-prompts-hud-unified-mockup]] — unified in-game HUD mockups, Kie.ai image-to-image from the HUD screenshot: prompts, runs, review; owner chose A, riveted plates.
- [[art-prompts-options-screen-mockup]] — options screen mockup, Kie.ai image-to-image from the pause and level-end mockups: prompt, image, credits, go.
- [[art-style-guide]] — the general style rules derived from these prompts.
- [[visual-style]] — the style these prompts produce.
- [[asset-pipeline]] — where the images go next (Meshy, Tripo).
