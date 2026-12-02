---
id: task-620-rare-ore-vein-faces-tips
description: "Global task: Rare ore vein retouch: crystals rooted on all four faces, none floating, crystal tips far less bright; gameplay unchanged."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Rare ore vein: crystals on the faces, softer tips

- request: Owner words 2026-12-02 (relayed by the main session, family visuel, after task-579-rare-ore-dig-objective was done), verbatim: "Pas de cristeaux sur les versant et pourquoi c'est aussi lumineux sur les bouts ?" With an in-game capture of the vein: C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\bc506188-a710-413f-a47a-5d5b5ae350c4\images\1.png (temp file; copy it to Saved/Scratch/ as the before frame if still present). Relay reading of the capture: a big emerald cluster on the top, but the faces (versants) of the violet block have almost nothing set in them, only a few small detached crystals floating near the edge; the crystal tips are near white and very bright. That strong tip glow came from the style-guide critic advice in task-579-03 (slices 12-14), not from the owner, who had only asked to remove the blinking light, then "Go + foncer". Implicit request: (1) crystals set into the faces of the block, coming out of the rock like on the Duskite ore rock, not floating; (2) tips much less bright. Same constraints as task-579: no Meshy, Blender by script, low-poly with visible facets, one vein mesh with a random quarter turn, deep emerald.
- goal: The rare ore vein shows emerald crystals growing out of the rock on every face as well as the top, with tips that no longer glow near white.
- acceptance: A1 seen from the game camera, each of the four faces of the vein carries crystals rooted in the rock (base sunk in the face, no gap, none detached or floating), per Q1, so every quarter turn shows crystals on the face toward the floor; the top cluster stays; A2 the crystal tips glow softly per Q2, never near white, with no bloom halo; the crystals still read deep emerald from above and apart from Duskite violet and the player shot green; A3 still one vein mesh with a random quarter turn, made by the Blender script (no Meshy, no image-to-3D), low-poly with visible facets, coherent with the rock wall and Duskite ore; A4 shard per Q3; gameplay unchanged: placement, 2 s dig, shard pop, pickup, RARE ORE count; A5 the owner gave his go at the preview; A6 the capture shows C1..C4.
- gdd_check: Read color-code, objective-variants, art-prompts-rare-ore, art-style-guide, and task-579-rare-ore-dig-objective (named by the request). No conflict with the GDD: objective-variants and color-code already say crystals grow out of the rock on the top and faces; art-prompts-rare-ore says crystals break out of all four faces near the top edge, which the owner capture does not show (a build shortfall, not diagnosed here). Tip glow: color-code says "pale mint glowing tips", art-prompts-rare-ore records MI_RareOreVein_Tip "with the strong glow" from the critic; the owner now asks for less, so the GDD is updated by the edits (color-code rare ore row, objective-variants rare ore line); art-prompts-rare-ore is rewritten by the doc subtask once the build is known. art-style-guide A1: chunky volumes with flat visible facets, kept. Open values asked: crystals per face (Q1), tip glow level (Q2), whether the shard follows (Q3). Rules versus rendering: gameplay unchanged. Milestone M2 as task-579. No code read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: no (plan and questions handed back 2026-12-02)
- milestone: M2
- next_step: task-620-01-vein-faces-tips-preview
- started: open
- waiting_for: owner answers to Q1, Q2, Q3 and plan confirmation
- result: open

## Questions
Asked 2026-12-02, each with a default; open until the owner answers.
- Q1 Cristaux sur les versants. Défaut : sur chacun des quatre versants, 3 à 4 cristaux de tailles variées, enracinés dans la roche (la base enfoncée dans la face, aucun espace), répartis sur les deux tiers supérieurs de la face, inclinés vers l'extérieur et un peu vers le haut, comme les cristaux du Duskite ; la grappe du dessus garde sa forme ; plus aucun petit cristal détaché qui flotte ; toujours low-poly à facettes visibles.
- Q2 Lueur des pointes. Défaut : les pointes restent vert menthe pâle, un peu plus claires que le corps émeraude, mais leur lueur est ramenée à peu près au niveau de celle du corps : plus jamais blanches, pas de halo ; le corps garde son émeraude foncé actuel.
- Q3 L'éclat ramassable. Défaut : inchangé (ses pointes et son cœur menthe lumineux restent tels quels, le cœur sert à le repérer au sol) ; seul le filon est retouché.

## Subtasks
1. task-620-01-vein-faces-tips-preview (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-01-vein-faces-tips-preview.md) — 3d: vein mesh with crystals rooted on all four faces and softer tips, reimported, one in-game preview capture, owner go
2. task-620-02-vein-faces-tips-capture (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-02-vein-faces-tips-capture.md) — capture: game captures of rare ore veins after the retouch, compared with the owner before frame
3. task-620-03-vein-faces-tips-doc (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-03-vein-faces-tips-doc.md) — doc: rare ore art and system nodes updated to the retouched vein

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-620-01-vein-faces-tips-preview]] — step 1, 3d.
- [[task-620-02-vein-faces-tips-capture]] — step 2, capture.
- [[task-620-03-vein-faces-tips-doc]] — step 3, doc.
