---
id: task-593-meta-progression-save
description: "Global task: 3 save slots, title and saves screens with hold-to-delete, Riftstone kept between runs (80 % lost run, x1.2 won), 12 meta upgrades."
parent: tasks-done-index
kind: task
status: done
---
# Meta-progression: 3 save slots, title and saves screens, Riftstone kept between runs, Upgrades screen

- request: Owner 2026-11-24, verbatim: "Il faudrait maintenant faire l'évolution entre les différentes run et donc aussi une sauvegarde. Owner answer 2026-11-24 (relayed by the main session, verbatim): "Ok, tout par défaut" = the plan and the defaults of Q1, Q2, Q3, Q4, Q5, Q6, Q7, Q8, Q9, Q10, Q11, Q12, Q13, Q14, Q15, Q16 accepted.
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
- goal: Progress carries between runs through a save slot: the game opens on a title screen, then a saves screen with 3 slots (create, load, hold-to-delete with confirmation), then the main menu with a new Upgrades screen where Riftstone, a new ore picked up in runs and kept by the slot rules, buys 12 permanent upgrades that apply to every following run. Built in the current house style; the final look is task-594.
- acceptance: A1 A launch outside the editor shows the title screen (menu background, "ROGUE RIGS", pulsing "Press any key to continue"); any key, mouse or gamepad button opens the saves screen; editor and PIE still start a run directly. A2 Saves screen over the blurred, darkened title screen: title "SAVES", 3 slots; a used slot shows Last Save (dd-mm-yyyy HH:MM:SS), Play Time (h:mm), Runs Started and a trash button; an empty slot is a "Create Save" button with no trash and no empty data block. A3 Create Save or a card click opens the main menu with that slot loaded; Escape returns to the title screen. A4 Holding the trash fills a bar over 1.5 s, an early release empties it; a full bar opens the modal with the Q10 texts and buttons; Cancel or Escape closes it and keeps the slot; Delete save data empties the slot (Create Save shown) and the data is gone after a relaunch. A5 Slot data survives a relaunch, per Windows user, outside the repository; runs started rises by 1 per New Run or Retry; play time grows while the slot is loaded; Last Save matches the last write (creation, upgrade, run start, run end, quit). A6 Main menu buttons New Run, Upgrades, Options, Exit. A7 Upgrades screen: "UPGRADES", Riftstone balance, 12 tiles with level n/15, detail panel (name, description, current => next, cost), Upgrade greyed when short and "MAX" at the max level, Refund All gives back every Riftstone spent; balance and levels are saved; Back and Escape return to the main menu. A8 Costs follow 2, 5, 10 ... 70 and max levels come from a data table: changing the max level of one upgrade in the table changes the screen and the purchase cap without code. A9 Each bought level changes the next run as written in ore-economy Meta-progression: e.g. Max Health level 2 gives +20 max health, Starting Duskite level 2 starts the run with 6 Duskite, Luck level 3 gives +3 luck; bonuses stack with level-up cards and show in the pause menu stats. A10 Riftstone deposits appear in generated levels (about 20 Riftstone per layout), mined and picked up like Duskite, counted on the HUD beside Duskite as the run stock. A11 Run lost (death, missed shuttle, pause Exit): floor(0.8 x stock) is added to the slot, shown as "Riftstone kept: N (80 %)" on the run-lost recap; run won: floor(1.2 x stock) added, shown on the run-won screen; closing the game mid-run adds nothing. A12 Duskite rules unchanged otherwise (reset per run, shop, rerolls). A13 All texts English; layout follows umg-layout at the four resolutions.
- gdd_check: Nodes read: ore-economy, run-structure, main-menu, player-stats, upgrades, ore-blocks, color-code, options-screen, death-screen, pause-menu, milestones, wishlist, umg-layout. No code read.
Conflicts: (1) ore-economy says the meta shop is deferred (cut from the capstone, currency open) and the wishlist holds "Meta-progression shop spending ore"; run-structure says nothing carries between runs. The request takes it into scope now (Q14). (2) main-menu: start-up opens the menu directly; the request puts a title screen and a saves screen before it, and adds an Upgrades button (written in the edits). (3) family split: the request mixes behaviour (save, meta ore, upgrades) with looks to find (logo, screen look, upgrade icons, new ore look): request-families rule of owner 2026-11-22 gives two globals, comportement first (Q1).
Upgrade list check ("regarde si je n'oublie rien"): the 11 existing stats of player-stats and upgrades are all covered (max health, move speed, pickup radius, XP gain, mining speed, luck; damage, fire rate, reload speed, crit chance, crit damage) plus Starting Duskite. Not in the list: magazine size and piercing (weapon stats of the level-up pool), heal received (candidate only), armor (deferred) (Q2).
Open or ambiguous values the work needs: "Radius" (only miner radius stat is pickup radius, Q2); "Minerai mauve de base" read as Duskite at run start (Q3); cost after 20 (Q4); stacking with cards (Q5); new ore name, source and amount per level (Q6); "bonus de 120%" x1.2 or x2.2, and what counts as dying (Q7); slot fields and save moments (Q8); title, saves, modal, main menu, upgrades screen details (Q9 to Q12); meta ore on HUD and end screens (Q13); capture resolutions (Q15); look work of the visuel global (Q16).
Scope: milestones end at M3 (2026-11-09 submission); meta-progression was on the wishlist (Q14).
Unrelated: task-579 (rare ore objective) waits for owner answers; the new ore is kept distinct from its emerald rare ore (Q6).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-24, "Ok, tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-24T15:15:49Z
- waiting_for: none
- executor_tokens: input 456, cache write 569170, cache read 73106648, output 241590
- executor_usage: runs 1, turns 225, context start 17k peak 569k, resumes 2, 77 min, units 9.23 M, USD 22.30
- planning_tokens: input 16, cache write 49094, cache read 538097, output 16418
- planning_usage: a15a2793 "Plan meta-progression and save" 1/2 (tasks 593, 594), units 0.20 M, USD 0.68
- result: Done. New sys-save, sys-meta-upgrades, sys-riftstone (systems-core-index); sys-main-menu (start-up screens, flow, menu settings, rr.Menu.* and rr.Debug.SlateKey), sys-upgrades (meta cards), sys-automation-tests (Save, MetaUpgrades, Riftstone families), build-toolchain (Save/ folder) updated; bp nodes wbp-title, wbp-saves, wbp-save-card, wbp-delete-save, wbp-ui-trash-icon, wbp-upgrades, wbp-upgrade-tile linked from blueprints-ui-index (written at subtasks 04-08). gdd ore-economy and main-menu already match what was built (no edit). Lint clean. Budget overrun: see 04.

## Questions
Decided 2026-11-24 (owner "Ok, tout par défaut"): every default below is accepted; values provisional, owner 2026-11-24.
- Q1 Two globals: task-593 comportement (save system, new ore, rules, upgrades, all screens working, built in the current house style: existing menu background, text title "ROGUE RIGS", cream plates, temporary upgrade icons) then task-594 visuel (game logo, mockups and final look of the 4 screens, 12 upgrade icons, new ore look), started after 593. Default: yes, this split and order.
- Q2 Upgrade list: nothing missing among the existing stats; magazine size and piercing (weapon stats of the level-up cards) are not in your list. "Radius" = pickup radius (XP, ore, heal pickups); "Critique +1%" = +1 crit chance point; "Dégats critique +2%" = +2 % crit damage. Default: the 12 upgrades exactly as you listed, magazine and piercing not added, these readings.
- Q3 "Minerai mauve de base (+3)" = the run starts with 3 Duskite (the violet run ore) per upgrade level, 45 at level 15. Default: yes.
- Q4 Cost: level 1 costs 2, then +5 per level: 2, 5, 10, 15, 20, 25 ... 70 at level 15 (527 per upgrade, 6 324 for all 12). Same curve for every upgrade; per-level costs and the max level of each upgrade in a data table, so 15 can change without code. Default: yes.
- Q5 Level n gives n times the step (Damage level 3 = +6 %); the bonus adds to the base like a level-up card of the same stat (percentages add, they do not multiply; damage, fire rate, reload, crits are global bonuses on every weapon, turret included); the pause menu stats include it. Default: yes.
- Q6 New ore: provisional name "Riftstone" (on screen everywhere, renamable), distinct from Duskite and from the emerald rare ore of task-579. It comes from its own deposits in the rock, 2 x 2 deposits mined like Duskite, own row in OreTypes.csv, about 5 deposits = 20 Riftstone per level layout (about 80 per run before the bonus). In 593 it uses the Duskite deposit and chunk meshes with a temporary colour; its look is chosen in 594. Default: yes.
- Q7 Rules: the Riftstone picked up during a run is a run stock. Run lost on any level (death, missed shuttle, or pause menu Exit): 80 % of the whole run stock, rounded down, goes to the save slot. Run won (level 4 extraction): "bonus de 120%" read as the stock x 1.2 (you receive 120 %, symmetric with the 80 %); the other reading is x 2.2 (+120 %). Closing the game during a run credits nothing for that run. Default: x 1.2 and these rules.
- Q8 Save slot: per Windows user, outside the repository, like the options. Stores Riftstone balance, upgrade levels, runs started (each New Run and Retry), play time (time with the slot loaded, menus and runs), last save date and time. The card shows only "Last Save" (dd-mm-yyyy HH:MM:SS as image 2), "Play Time" (h:mm) and "Runs Started". Written at slot creation, each upgrade bought or refunded, each run start and run end, and on quitting the game. Default: yes.
- Q9 Title screen: at a launch outside the editor, the current main menu background image (no new image), the title "ROGUE RIGS" as text until the logo of 594, "Press any key to continue" at the bottom centre, slowly pulsing; any key, mouse button or gamepad button goes on. Editor and PIE still start a run directly. Default: yes.
- Q10 Saves screen: over the title screen, blurred and darkened; title "SAVES"; 3 cards numbered 1 to 3; an empty slot is one "Create Save" button in the card place, without trash; clicking a card or Create Save loads or creates the slot and opens the main menu; Escape goes back to the title screen. Hold the trash 1.5 s to fill its bar, an early release empties it; then the modal: "Delete save slot?", trash icon, "Are you sure you want to delete this save?", "This action is irreversible!", buttons "Delete save data" and "Cancel", focus and Escape on Cancel. Default: yes.
- Q11 Main menu: buttons New Run, Upgrades, Options, Exit (Upgrades second); no button to change slot (you did not ask: changing slot means restarting the game). Default: yes, no change-slot button.
- Q12 Upgrades screen: title "UPGRADES", back arrow, Riftstone balance at the top; a grid of the 12 upgrade tiles (4 x 3), each with its level "n/15"; the selected tile fills a right panel: name, one-line description, current => next value, cost, an "Upgrade" button (greyed when the balance is short, "MAX" at the max level); "Refund All" kept, gives back every Riftstone spent, no confirmation; Back or Escape returns to the main menu. Default: yes.
- Q13 Riftstone in run: a counter (icon + run stock) beside the Duskite counter on the HUD; one line on the run-lost recap "Riftstone kept: N (80 %)" and one on the run-won screen "Riftstone earned: N (+20 %)". Default: yes.
- Q14 Scope: meta-progression was on the wishlist (cut after M3); it is taken into scope now and its wishlist line points to these tasks. Default: yes.
- Q15 Captures of the new screens at the four resolutions of umg-layout (1920x1080, 1280x720, 1920x1200, 2560x1080). Default: the four.
- Q16 Look (594): one Kie.ai mockup round in the house style of the pause and death screens, your images 1 to 4 as layout references: title screen with a "ROGUE RIGS" logo, saves screen, delete modal, upgrades screen; plus 3 colour proposals for Riftstone (deposit, pickup, icon) distinct from Duskite violet, rare ore emerald, XP cyan, heal red. Nothing built before your go. The logo is a kept image in Art/Source; Riftstone keeps the Duskite meshes with its own material (no Meshy). Default: yes.

## Subtasks
1. task-593-01-save-slots-core (vault/reference/tasks/task-593-meta-progression-save/task-593-01-save-slots-core.md) — cpp: Save system: 3 slots per Windows user with create, load, delete, the slot data and the save moments of ore-economy Meta-progression.
2. task-593-02-meta-upgrades-core (vault/reference/tasks/task-593-meta-progression-save/task-593-02-meta-upgrades-core.md) — cpp: The 12 meta upgrades: data table of steps, max levels and costs, buy and refund against the slot balance, bonuses applied at run start.
3. task-593-03-riftstone-ore-and-rules (vault/reference/tasks/task-593-meta-progression-save/task-593-03-riftstone-ore-and-rules.md) — cpp: Riftstone in runs: its deposits in generated levels, pickup into a run stock, credit to the slot at run end with 80 % on a loss and x1.2 on a win.
4. task-593-04-title-screen (vault/reference/tasks/task-593-meta-progression-save/task-593-04-title-screen.md) — bp: Title screen at a launch outside the editor: menu background, "ROGUE RIGS", pulsing "Press any key to continue", any input opens the saves screen.
5. task-593-05-saves-screen (vault/reference/tasks/task-593-meta-progression-save/task-593-05-saves-screen.md) — bp: Saves screen over the blurred title screen: 3 cards or Create Save buttons, load or create, hold-to-delete trash with its fill bar.
6. task-593-06-delete-save-modal (vault/reference/tasks/task-593-meta-progression-save/task-593-06-delete-save-modal.md) — bp: Delete confirmation modal with the Q10 texts, "Delete save data" and "Cancel".
7. task-593-07-upgrades-screen (vault/reference/tasks/task-593-meta-progression-save/task-593-07-upgrades-screen.md) — bp: Main menu Upgrades button and the Upgrades screen: balance, 12 tiles with levels, detail panel, Upgrade and Refund All, temporary icons.
8. task-593-08-riftstone-hud-and-end-lines (vault/reference/tasks/task-593-meta-progression-save/task-593-08-riftstone-hud-and-end-lines.md) — bp: Riftstone run stock on the HUD beside Duskite, and the kept or earned line on the run-lost and run-won screens.
9. task-593-09-meta-progression-capture (vault/reference/tasks/task-593-meta-progression-save/task-593-09-meta-progression-capture.md) — capture: Visual check of the new screens and Riftstone in a -game run, sent to the owner.
10. task-593-10-meta-progression-doc (vault/reference/tasks/task-593-meta-progression-save/task-593-10-meta-progression-doc.md) — doc: Document the save system, meta upgrades, Riftstone rules and the new widgets.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-593-01-save-slots-core]] — step 1, cpp.
- [[task-593-02-meta-upgrades-core]] — step 2, cpp.
- [[task-593-03-riftstone-ore-and-rules]] — step 3, cpp.
- [[task-593-04-title-screen]] — step 4, bp.
- [[task-593-05-saves-screen]] — step 5, bp.
- [[task-593-06-delete-save-modal]] — step 6, bp.
- [[task-593-07-upgrades-screen]] — step 7, bp.
- [[task-593-08-riftstone-hud-and-end-lines]] — step 8, bp.
- [[task-593-09-meta-progression-capture]] — step 9, capture.
- [[task-593-10-meta-progression-doc]] — step 10, doc.
