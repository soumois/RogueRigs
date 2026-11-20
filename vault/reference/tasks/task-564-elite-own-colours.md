---
id: task-564-elite-own-colours
description: "Global task: Each elite gets a main colour different from its base robot and from the other elite, picked by the owner at a preview."
parent: tasks-done-index
kind: task
status: done
---
# Elites: own main colour each

- request: Owner 2026-11-20, verbatim: "Chaque boss doit avoir une couleur différente (ex : le boss tireur ne doit pas être vert aussi).". Preview choice 2026-11-20 (relayed by the main session, verbatim): "H2+S1 et agrandit encore un peu le tireur" = elite heavy H2 bordeaux, elite shooter S1 copper, elite shooter a bit bigger than 1.5x; elite heavy eyes not answered, left as they are. Owner answer 2026-11-20 (relayed by the main session, verbatim): "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste" = the plan and the defaults of Q1, Q2 accepted.
- goal: Each elite reads at a glance as different from its base robot and from the other elite by its main colour.
- acceptance: A1 the elite shooter main colour is not acid green and not the elite heavy colour; A2 the elite heavy main colour is not steel blue and not the elite shooter colour; A3 both colours are the ones the owner picked at the preview and break no color-code reservation (player white + teal + rust, laser green, Duskite violet, magenta, barrel orange, chaser yellow, cyan pickups) unless the owner chose otherwise; A4 eyes and stripes still glow steadily, red eyes and yellow logo plate kept; A5 regular shooter and heavy unchanged.
- gdd_check: Read objective-variants (elites: "same colours with eyes and stripes glowing steadily": conflict with the request, replaced by default edit) and color-code (one main colour per element; acid green = Shooter, steel blue = Heavy; reserved colours listed in A3). Colour values open: picked at the preview. color-code gets an elite row once picked (doc subtask).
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
- started: 2026-11-20T11:48:53Z
- waiting_for: none
- executor_tokens: input 182, cache write 335582, cache read 11874086, output 54080
- executor_usage: runs 1, turns 88, context start 16k peak 199k, resumes 3, 25 min, units 1.88 M, USD 5.14
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: A1 elite shooter copper (not green, not bordeaux); A2 elite heavy bordeaux (not steel blue, not copper); A3 owner pick H2+S1 at the preview, critic flags (red = enemy fire, copper near barrel orange) reported; A4 stripes glow, shooter eyes red, heavy elite eyes keep the amber task-555 glow (owner did not ask to change them), logo plates yellow; A5 regular shooter and heavy unchanged (seen). Elite shooter VisualScale 1.75 (owner). Budget over standard (88 turns, 1.88 M units): preview round, owner wait, added shooter scale.

## Questions
Decided 2026-11-20 (owner "566 : J'aimerais un arc en pointillé qui pointe vers le centre du cercle.
567 : Peut être que la probabilité d'une carte jaune est trop élévée ? ( sur trois carte, il faudrait que 2% ça soit par tirage ( je te laisse calculé la probabilité par carte )
568 : Piercing global ( -/-/-/+1/+2 ), le piercing par arme suit la régle ( -/-/+1/+2/+3 )
569 : Les deux
570 : les dépots sont toujours des 2x2 tuiles, je parle en terme d'entité. Ils doivent être groupé ( ça c'est déjà fait actuellement ), mais leur groupement doit être plus chaotique ( pas faire une ligne droite )

ok pour le reste"): every default below is accepted; values provisional, owner 2026-11-20.
- Q1 Je lis « couleur différente » comme : chaque élite a une couleur différente de son robot de base ET de l'autre élite (le heavy n'est plus bleu acier non plus). Défaut : oui, les deux élites changent.
- Q2 Couleurs candidates montrées en preview sur le modèle en jeu, tu choisis : élite tireur cuivre/bronze, rouge carmin sombre ou noir gunmetal + liseré blanc ; élite heavy noir gunmetal + bandes or, bordeaux, ou gris anthracite + jaune. Défaut : ces 3 candidates par élite, tu tranches sur la capture.

## Subtasks
1. task-564-01-preview (vault/reference/tasks/task-564-elite-own-colours/task-564-01-preview.md) — bp: colour candidates on both elites in game, one capture, owner go
2. task-564-02-build (vault/reference/tasks/task-564-elite-own-colours/task-564-02-build.md) — bp: apply the chosen colour to both elites
3. task-564-03-capture (vault/reference/tasks/task-564-elite-own-colours/task-564-03-capture.md) — capture: check both elite colours in game
4. task-564-04-doc (vault/reference/tasks/task-564-elite-own-colours/task-564-04-doc.md) — doc: color-code elite row and bp nodes

## Relations
- [[tasks-done-index]] — parent index.
- [[task-564-01-preview]] — step 1, bp.
- [[task-564-02-build]] — step 2, bp.
- [[task-564-03-capture]] — step 3, capture.
- [[task-564-04-doc]] — step 4, doc.
