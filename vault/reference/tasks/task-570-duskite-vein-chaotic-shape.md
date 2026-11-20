---
id: task-570-duskite-vein-chaotic-shape
description: "Global task: Duskite deposits of a vein stay grouped 2 x 2 entities but form a chaotic, irregular clump instead of a straight line."
parent: tasks-done-index
kind: task
status: done
---
# Duskite veins: chaotic grouping, not a straight line

- request: Owner 2026-11-20, verbatim: "Images de cristaux (capture jointe) : éviter les lignes de cristaux, il faut des paquets plutôt qu'une belle ligne." The capture shows an even row of pink crystal formations along a vein on a violet wall top. Owner answers 2026-11-20, verbatim: "570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )". Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1 accepted.
- goal: A Duskite vein reads as a chaotic clump of deposits, never a straight line.
- acceptance: A1 each vein is a group of 2 x 2 deposits, each touching another deposit of its vein; A2 no vein is a straight line: on a logged sample of generated layouts, every vein of 3 or more deposits spans at least 2 deposits in both grid axes; A3 veins differ in shape from one another; A4 vein count (about 14), length (3 to 8 deposits), Duskite per level (about 300), deposit look, mining and dig rules unchanged; A5 crystals still show on wall tops.
- gdd_check: Read ore-blocks: veins are strips of 2 x 2 deposits in a row, straight or with one bend (task-552): conflict with the answer, replaced by edit (chaotic clump). Deposit entity and crystal look unchanged (task-234). A2 is the testable reading of "pas une ligne droite" (provisional).
- verification_level: standard
- family: gros
- confirmed_by_owner: yes (2026-11-20, "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste")
- milestone: M2
- next_step: none
- started: 2026-11-20T15:04:33Z
- waiting_for: none
- executor_tokens: input 60, cache write 91202, cache read 2175109, output 21371
- executor_usage: runs 1, turns 30, context start 16k peak 104k, resumes 0, 8 min, units 0.44 M, USD 1.32
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Veins grow as chaotic clumps of touching 2 x 2 deposits (932ecd34). A1-A4 met on the Ore.Placement sample (seed 1, 4 layouts): 14-15 veins, 75-81 deposits, 300-324 Duskite, lengths 3-8, 0 straight veins (was 6-8 per layout), every vein a distinct shape. A5 and C1-C3 seen in -game: Saved/Captures/task570_veins/crop_vein_a-veinA.png, crop_vein_b-veinB.png, before_after.png. Doc f5d5ea6a.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Dépôts 2 x 2 inchangés et toujours groupés, mais groupement chaotique, pas en ligne droite (réponse du propriétaire). Décidé.

## Subtasks
1. task-570-01-cpp-shape (vault/reference/tasks/task-570-duskite-vein-chaotic-shape/task-570-01-cpp-shape.md) — cpp: chaotic vein grouping at grid build
2. task-570-02-capture (vault/reference/tasks/task-570-duskite-vein-chaotic-shape/task-570-02-capture.md) — capture: check the veins in game
3. task-570-03-doc (vault/reference/tasks/task-570-duskite-vein-chaotic-shape/task-570-03-doc.md) — doc: sys-grid-deposits vein shape

## Relations
- [[tasks-done-index]] — parent index.
- [[task-570-01-cpp-shape]] — step 1, cpp.
- [[task-570-02-capture]] — step 2, capture.
- [[task-570-03-doc]] — step 3, doc.
