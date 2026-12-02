---
id: task-620-rare-ore-vein-faces-tips
description: "Global task: Rare ore vein and shard retouch: no crystals on vein faces, top cluster only, tips and shard core far less bright; gameplay unchanged."
parent: tasks-done-index
kind: task
status: done
---
# Rare ore vein and shard: no crystals on the faces, softer tips

- request: Owner words 2026-12-02 (relayed by the main session, family visuel, after task-579-rare-ore-dig-objective was done), verbatim: "Pas de cristeaux sur les versant et pourquoi c'est aussi lumineux sur les bouts ?" With an in-game capture of the vein: C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\bc506188-a710-413f-a47a-5d5b5ae350c4\images\1.png (temp file; copy it to Saved/Scratch/ as the before frame if still present). Relay reading of the capture: a big emerald cluster on the top, but the faces (versants) of the violet block have almost nothing set in them, only a few small detached crystals floating near the edge; the crystal tips are near white and very bright. That strong tip glow came from the style-guide critic advice in task-579-03 (slices 12-14), not from the owner, who had only asked to remove the blinking light, then "Go + foncer". Planner first reading (refused by the owner answer to Q1): crystals to add on the faces. Same constraints as task-579: no Meshy, Blender by script, low-poly with visible facets, one vein mesh with a random quarter turn, deep emerald. Owner answers 2026-12-02 (relayed by the main session, verbatim): "Q1 : pas de cristaux sur le versant / Q2 : la pointe doit variée trés peu, là c'est beaucoup trop / Q3 : La pointe de ce qu'on ramasse est trop lumineux aussi". Main-session reading, adopted: Q1 no crystal at all on the four faces of the vein, the small detached crystals near the edge removed too, only the top keeps its cluster, rooted in the block (so the first message was an instruction, "no crystals on the faces"); Q2 tip colour and glow barely differ from the body; Q3 the shard is in scope, its tips far less bright, its core still findable on the floor without white or over-glow, level proposed by the Planner. These answers confirm the plan.
- goal: The rare ore vein carries its emerald crystals only on its top, rooted in the block, with nothing on its faces, and the crystal tips of vein and shard no longer glow bright.
- acceptance: A1 seen from the game camera, the four faces of the vein show plain rock (faceted violet sides, orange rim) with no crystal on them and no detached or floating crystal near the edges; the emerald cluster stays on the top, rooted in the block, readable from above (Q1); A2 vein tips barely differ from the crystal body in colour and glow: no white, no visibly lighter tip, no bloom halo; the crystals read deep emerald (Q2); A3 shard tips likewise barely differ from its body; its core stays findable on the floor as a lighter emerald glow, never white or mint-white, clearly dimmer than before, level judged by the owner at the preview (Q3); A4 still one vein mesh and one shard mesh, the vein with a random quarter turn, made by the Blender script (no Meshy, no image-to-3D), low-poly with visible facets, coherent with the rock wall and Duskite ore; gameplay unchanged: placement, 2 s dig, shard pop, pickup, RARE ORE count; A5 the owner gave his go at the preview; A6 the capture shows C1..C4.
- gdd_check: Read color-code, objective-variants, art-prompts-rare-ore, art-style-guide, and task-579-rare-ore-dig-objective (named by the request). GDD changed by owner decision (Q1 to Q3): objective-variants and color-code said crystals on the top and faces with pale mint glowing tips, and a random quarter turn chosen so crystals always face the floor (task-579 Q8); now top only, no face crystals, tips barely apart from the body, shard tips and core dimmer; both lines edited 2026-12-02. The random quarter turn is kept (owner constraint) though it no longer has to show face crystals. art-prompts-rare-ore (MI_RareOreVein_Tip and MI_RareOreShard_Tip "with the strong glow", crystals on all four faces) is rewritten by the doc subtask once the build is known. art-style-guide A1: chunky volumes with flat visible facets, kept. Shard core level: no value in the GDD; Planner proposal, provisional: lighter emerald, about half its current glow as a starting point, never white, judged by the owner at the preview. Rules versus rendering: gameplay unchanged. Milestone M2 as task-579. No code read.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-12-02, answers to Q1, Q2, Q3)
- milestone: M2
- next_step: none
- started: 2026-12-02T14:07:36Z
- waiting_for: none
- executor_tokens: input 218, cache write 247204, cache read 9380116, output 54089
- executor_usage: runs 2, turns 105, context start 18k peak 140k, resumes 2, 32 min, units 1.52 M, USD 4.19
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. art-prompts-rare-ore (vein 227 tris top cluster only, near-body tips, dimmed shard core, critic notes, captures) and sys-objectives-rare-ore (quarter turn note, task-620 captures, shard capture tips) updated in 0a36d5022; lint clean. Budget ALERT carried from 620-01/02 (preview critic rounds, owner core retouch, capture relaunches).

## Questions
Decided 2026-12-02 by the owner answers (defaults of Q1 and Q3 refused, Q2 tightened); values provisional, owner 2026-12-02.
- Q1 Cristaux sur les versants. Défaut proposé : 3 à 4 cristaux enracinés par versant. Décidé : "pas de cristaux sur le versant" : aucun cristal sur les quatre versants, petits cristaux détachés retirés, seule la grappe du dessus reste, enracinée dans le bloc.
- Q2 Lueur des pointes. Défaut proposé : pointes menthe pâle, lueur au niveau du corps. Décidé : "la pointe doit variée trés peu, là c'est beaucoup trop" : couleur et lueur des pointes presque identiques au corps, rien de blanc ni de visiblement plus clair.
- Q3 L'éclat ramassable. Défaut proposé : inchangé. Décidé : "La pointe de ce qu'on ramasse est trop lumineux aussi" : pointes de l'éclat comme celles du filon ; cœur émeraude plus clair, lueur environ moitié de l'actuelle pour commencer, jamais blanc, jugé par le owner à l'aperçu.

## Subtasks
1. task-620-01-vein-faces-tips-preview (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-01-vein-faces-tips-preview.md) — 3d: vein mesh with crystals on the top only, vein and shard tips and shard core dimmed, reimported, one in-game preview capture, owner go
2. task-620-02-vein-faces-tips-capture (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-02-vein-faces-tips-capture.md) — capture: game captures of rare ore veins and a shard after the retouch, compared with the owner before frame
3. task-620-03-vein-faces-tips-doc (vault/reference/tasks/task-620-rare-ore-vein-faces-tips/task-620-03-vein-faces-tips-doc.md) — doc: rare ore art and system nodes updated to the retouched vein

## Relations
- [[tasks-done-index]] — parent index.
- [[task-620-01-vein-faces-tips-preview]] — step 1, 3d.
- [[task-620-02-vein-faces-tips-capture]] — step 2, capture.
- [[task-620-03-vein-faces-tips-doc]] — step 3, doc.
