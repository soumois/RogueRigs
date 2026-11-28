---
id: task-617-ground-aim-crosshair-texture
description: "Global task: the task-616 ground aim marker draws the owner green crosshair texture, black transparent, at about 72 uu instead of the teal ring."
parent: tasks-done-index
kind: task
status: done
---
# Ground aim marker: the owner crosshair texture, black transparent, at least three times larger

- request: Ok, triple au moins la taille du cercle et dans sa texture, il faut cette texture : [image attached by the owner] (Owner 2026-11-27, about the ground aim marker shipped by task-616; relayed by the main session as family visuel. The image, owner-supplied, kept as is as the texture source: C:\Users\soumo\AppData\Local\Temp\claude\5598e601faa1cb4a\e509b1a9-4e10-45c4-8ecb-c11b66de18c3\images\4.png, about 195 x 201 px: a green crosshair on pure black, small bright centre dot, four tapered bars pointing up, down, left and right, long and flared at the outer end, curved arc segments around the centre, soft green with a slight glow. No higher resolution given. Relay notes: the black must not show; the green stays as supplied; size at least tripled, default 72 uu; mouse and gamepad virtual cursor behaviour, stop rule, dimmer beyond range and visibility rule unchanged; the red laser unchanged; the miner hidden under it is not a problem but must be reported.). Owner answer 2026-11-27 (relayed by the main session, verbatim): "Tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5 accepted.
- goal: The ground aim marker (grenade, grenade launcher) shows the owner crosshair texture in its supplied green, with its black fully transparent, about 72 uu across, flat on the floor at the same place and under the same rules as the task-616 ring.
- acceptance: A1 The owner image is kept unchanged at Art/Source/aim-indicator/owner-crosshair-2026-11-27.png (provenance owner-supplied 2026-11-27) and listed in the aim-indicator node; it is imported into the project by a headless, rerunnable script under Tools/unreal/ like the other imports. A2 In game the marker draws that crosshair (centre dot, four flared bars, arc segments) in the supplied green; no black square or black fringe is visible over the floor, rocks or robots. A3 The marker is about 72 uu across (Q2), three times the 24 uu ring, fixed to the screen axes (Q3), flat on the floor, unlit, static. A4 Beyond the longest owned lobbed Range it is visibly dimmer than within range (Q4). A5 Unchanged from task-616: position at the cursor distance on the aim line, mouse and gamepad virtual cursor, stop at the first rock, ore block, wall, cliff or barrel, not stopped by robots, not capped by Range, visibility rule (alive and owning an opted-in weapon, hidden at death); the red aim laser and the throws unchanged; RogueRigs.Weapons.GroundAimZone and RogueRigs.Weapons.Grenade* still pass (expectations updated only if a requested size change breaks them). A6 One -game capture, compared with the task-616 sheet, shows A2 to A4 and the marker stopped at a wall, and the result states whether the miner is hidden under it and whether 195 px is low for the size seen on screen (report only, nothing proposed).
- gdd_check: Read: aim-indicator (Ground aim marker line: its Look part rewritten by the edits; position, stop, gamepad and visibility parts unchanged), color-code (Ground aim marker row rewritten; new exception "ground aim marker green"), task-616-lob-ground-aim-marker (named by the request: the marker it shipped, its values and checks). Conflict, reported to the owner in Q5: the supplied green departs from the player-side teal of color-code and is near the player shot green; the aim laser was moved off green on 2026-11-18 because players took a green line for the damage. The owner supplied the colour himself, so the default keeps it as an owner exception. No open value. No code read. Texture path decided provisional Art/Source/aim-indicator/ (the folder already holding the aim indicator references). Milestone M2 like task-616.
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-27, "Tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-28T11:52:00Z
- waiting_for: none
- executor_tokens: input 124, cache write 304872, cache read 5693301, output 52965
- executor_usage: runs 1, turns 58, context start 17k peak 156k, resumes 2, 732 min, units 1.22 M, USD 3.72
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. The ground aim marker is a 72 uu teal ring (9 uu wide, 0.1 fill) with the owner crosshair texture inside in the same teal (owner correction 2026-11-28 overriding Q1/Q5; teal chosen to match the ring and the player side, read on the red floor and stay off the shot green), screen-fixed, 0.6 opacity, half beyond range; position, stop, gamepad cursor, visibility and laser unchanged. Owner image kept at Art/Source/aim-indicator/owner-crosshair-2026-11-27.png, imported by Tools/unreal/import_ground_aim_crosshair.py. Tests GroundAimZone 1/1, Grenade* 6/6; owner go on Marker617e. Robot overlap not captured.

## Questions
Decided 2026-11-27 (owner "Tout par défaut"): every default below is accepted; values provisional, owner 2026-11-27.
- Q1 Noir transparent : le marqueur est translucide et la luminosité de la texture sert d'opacité (le noir disparaît, le vert reste tel que fourni, il n'éclaircit pas ce qu'il recouvre). Autre choix : additif (le noir disparaît aussi, mais le vert s'ajoute à la lumière du sol et paraît plus lumineux). Default: translucide.
- Q2 Taille : 72 uu de diamètre (le triple des 24 uu actuels ; tu as dit "au moins"). Default: 72 uu.
- Q3 Orientation : le viseur reste fixe par rapport à l'écran (branches en haut, en bas, à gauche, à droite), il ne tourne pas avec la direction de visée. Default: fixe.
- Q4 Intensité : dans la portée, les pixels les plus clairs à environ 60 % d'opacité comme le trait de l'anneau actuel (on voit encore le sol et les robots dessous) ; environ moitié au-delà de la portée, comme aujourd'hui. Autre choix : pleine opacité dans la portée. Default: environ 60 %.
- Q5 Couleur : on garde le vert de ta texture tel quel, noté comme exception choisie par toi dans le code couleur (le marqueur était sarcelle, couleur du joueur). Attention : ce vert est proche du vert des tirs joueurs, et le laser de visée avait quitté le vert le 2026-11-18 parce qu'on le prenait pour un tir ; ici c'est un viseur au sol, fixe, sans ligne. Default: garder le vert.

## Subtasks
1. task-617-01-crosshair-slice (vault/reference/tasks/task-617-ground-aim-crosshair-texture/task-617-01-crosshair-slice.md) — bp: Owner crosshair kept and imported, M_GroundAimZone draws it black-transparent at about 72 uu in place of the ring
2. task-617-02-capture (vault/reference/tasks/task-617-ground-aim-crosshair-texture/task-617-02-capture.md) — capture: One -game capture of the crosshair marker, then the owner go
3. task-617-03-doc (vault/reference/tasks/task-617-ground-aim-crosshair-texture/task-617-03-doc.md) — doc: Doc of the crosshair texture marker

## Relations
- [[tasks-done-index]] — parent index.
- [[task-617-01-crosshair-slice]] — step 1, bp.
- [[task-617-02-capture]] — step 2, capture.
- [[task-617-03-doc]] — step 3, doc.
