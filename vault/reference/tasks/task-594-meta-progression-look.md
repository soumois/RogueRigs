---
id: task-594-meta-progression-look
description: "Global task: visual pass after task-593: logo, look of title, saves, modal and upgrades screens, 12 upgrade icons, Riftstone colour, after one mockup round."
parent: tasks-done-index
kind: task
status: done
---
# Meta-progression look: game logo, title, saves, modal and upgrades screen look, upgrade icons, Riftstone look

- request: Owner 2026-11-24, verbatim: "Il faudrait maintenant faire l'évolution entre les différentes run et donc aussi une sauvegarde. Owner answer 2026-11-24 (relayed by the main session, verbatim): "Ok, tout par défaut" = the plan and the defaults of Q1 accepted.
Pour le main menu, il faudra lorsqu'on lance le jeu arrivé sur un avec le titre du jeu, un bel écran de fond et juste un texte "Appuyez sur n'importe Quelle touche pour continuer" ( mais en anglais ), tu peux voir un exemple sur l'image 1 ( ne t'occupe du coin en haut à droite ) . Puis tu arrives sur un écran qui floute l'ancien écran et vient se poser par dessus avec 3 bloc de sauvegardes, tu peux voir un exemple sur l'image 2 et tu peux même voir que je maintiens le bouton pour supprimer la sauvegarde du milieu ( le bouton est train de remplir une barre ). Lorsque je veux supprimer une sauvegarde ( aprés avoir maintenu le bouton , j'ai l'écran de l'image 3. Pour l'écran qui affiche les sauvegardes, il faut que tu adaptes les informations ( dernières sauvegarde, temps de jeu, nombre run lancé ). Aussi, si un slot n'a pas de sauvegarde, il faut un bouton ( peut être quelque chose comme "Create Save" ou autre chose ) et pas un bloc avec des données vides.

Une fois la sauvegarde selectionnée, on arriverait au main menu où il faudrait rajouter l'écran "Amélioration" ( mais en anglais ) ou on aurait des améliorations possible. Voilà un exemple en image 4, sauf que nous on a pour l'instant qu'une seule ressource et pas de possibilité d'acheter. ( donc retire les catégories et le marchés ). Pour donner un exemple, les améliorations coutent 2/5/10/15/20 ( augmentation de 5 à chaque fois ).

Voici les améliorations et de combien il augmente, regarde si je n'oublie rien :
* Luck ( +1 )
* Pv ( +10 )
* Dégat ( +2% )
* Rechargement ( +1% )
* Vitesse minage ( +1 % )
* Cadence de tir ( +1% )
* Radius ( +2% )
* XP ( +2% )
* Critique ( +1% )
* Dégats critique ( +2% )
* Minerai mauve de base ( +3 )
* Vitesse de déplacement ( +1% )

Pour l'instant, ils peuvent être améliorer 15 fois max chacun ( possiblement ça changera, donc prévoir que ça soit adaptable ).

Il faut prévoir un nouveau minerai qu'on ramassera in game qui lui se garderait pour les amélioration. La régle, si dans un niveau je meurs, je perds les minerais que j'aurais ramassé mais je garde 80%. Si je finis les 4 run, j'ai un bonus de 120% sur le stock que j'ai pris sur les 4 niveaux."
Owner reference images (DRG Survivor screenshots, layout references only, all texts to be in English): Saved/Planner/refs-task-593/1.webp title screen (ignore the top-right overlay), 2.webp saves screen with the middle trash button held (fill bar), 3.webp delete confirmation modal, 4.webp upgrades screen (categories and mineral market to remove).
- goal: The screens built by task-593 get their final look in the house style of the pause and death screens, after the owner images 1 to 4: a ROGUE RIGS logo on the title screen, styled slot cards, trash and fill bar, modal, upgrade tiles with 12 icons, and a Riftstone colour distinct from every other pickup. Starts after task-593 is done.
- acceptance: A1 One mockup round (title with logo, saves screen, delete modal, upgrades screen) and 3 Riftstone colour proposals are shown to the owner; nothing is built before his go. A2 The logo is a kept image in Art/Source listed in a vault node and replaces the text title on the title screen (and the main menu title if the owner says so at the go). A3 Saves screen, modal and upgrades screen match the validated mockup; layouts follow umg-layout at the four resolutions; behaviour of task-593 unchanged. A4 12 upgrade icons, kept, replace the temporary ones. A5 Riftstone deposits, pickups and HUD icon take the chosen colour on the Duskite meshes; color-code has a Riftstone row.
- gdd_check: Same check and questions as task-593 (Q1, Q16 concern this global). Nodes read for the look: color-code (colours taken: Duskite violet, rare ore emerald, XP cyan, big XP magenta, heal red, level-up gold), death-screen and pause-menu (house style and Kie.ai mockup process), main-menu (no game logo yet).
- verification_level: standard
- family: visuel
- confirmed_by_owner: yes (2026-11-24, "Ok, tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-24T17:07:07Z
- waiting_for: none
- executor_tokens: input 434, cache write 834088, cache read 36047310, output 128009
- executor_usage: runs 2, turns 205, context start 17k peak 316k, resumes 9, 115 min, units 5.29 M, USD 13.94
- planning_tokens: input 16, cache write 49094, cache read 538097, output 16418
- planning_usage: a15a2793 "Plan meta-progression and save" 1/2 (tasks 593, 594), units 0.20 M, USD 0.68
- result: Built after the owner go ("Go, Riftstone A"): ROGUE RIGS logo on the title screen (main menu title unchanged, not asked), saves screen, delete modal and upgrades screen in the validated mockup look, 12 kept upgrade icons plus trash and Riftstone icons, Riftstone sapphire on deposits, chunks and HUD icon, color-code row. A1-A5 met; checked -game at the four umg-layout resolutions; tests Riftstone and MetaUpgrade pass. Budget over standard (205 turns, 5.29 M units): preview round of the first executor plus this run's 9 generations, 4 screens rebuilt and an investigation of Box brushes on plain textures (corners sized from the texture), about 10 extra captures.

## Questions
Decided 2026-11-24 (owner "Ok, tout par défaut"): every default below is accepted; values provisional, owner 2026-11-24.
- Q1 and Q16: see task-593. Default: as written there.

## Subtasks
1. task-594-01-look-preview (vault/reference/tasks/task-594-meta-progression-look/task-594-01-look-preview.md) — art: Preview: one Kie.ai mockup round of the title (with a ROGUE RIGS logo), saves, delete modal and upgrades screens, plus 3 Riftstone colour proposals, ending on the owner go.
2. task-594-02-logo-and-ui-elements (vault/reference/tasks/task-594-meta-progression-look/task-594-02-logo-and-ui-elements.md) — art: Kept assets from the validated mockups: the logo, slot card, trash button and bar, modal frame, upgrade tile, the 12 upgrade icons and the Riftstone icon.
3. task-594-03-title-and-saves-look (vault/reference/tasks/task-594-meta-progression-look/task-594-03-title-and-saves-look.md) — bp: Apply the validated look to the title screen and the saves screen.
4. task-594-04-delete-modal-look (vault/reference/tasks/task-594-meta-progression-look/task-594-04-delete-modal-look.md) — bp: Apply the validated look to the delete modal.
5. task-594-05-upgrades-screen-look (vault/reference/tasks/task-594-meta-progression-look/task-594-05-upgrades-screen-look.md) — bp: Apply the validated look and the 12 icons to the Upgrades screen.
6. task-594-06-riftstone-look (vault/reference/tasks/task-594-meta-progression-look/task-594-06-riftstone-look.md) — bp: Riftstone deposits, pickups and HUD icon in the chosen colour on the Duskite meshes.
7. task-594-07-look-capture (vault/reference/tasks/task-594-meta-progression-look/task-594-07-look-capture.md) — capture: Visual check against the validated mockups, sent to the owner.
8. task-594-08-look-doc (vault/reference/tasks/task-594-meta-progression-look/task-594-08-look-doc.md) — doc: Record the kept assets, the logo and the Riftstone colour.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-594-01-look-preview]] — step 1, art.
- [[task-594-02-logo-and-ui-elements]] — step 2, art.
- [[task-594-03-title-and-saves-look]] — step 3, bp.
- [[task-594-04-delete-modal-look]] — step 4, bp.
- [[task-594-05-upgrades-screen-look]] — step 5, bp.
- [[task-594-06-riftstone-look]] — step 6, bp.
- [[task-594-07-look-capture]] — step 7, capture.
- [[task-594-08-look-doc]] — step 8, doc.
