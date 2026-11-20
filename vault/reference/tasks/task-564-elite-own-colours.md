---
id: task-564-elite-own-colours
description: "Global task: Each elite gets a main colour different from its base robot and from the other elite, picked by the owner at a preview."
parent: tasks-to-do-index
kind: task
status: wait-answers
---
# Elites: own main colour each

- request: Owner 2026-11-20, verbatim: "Chaque boss doit avoir une couleur différente (ex : le boss tireur ne doit pas être vert aussi)."
- goal: Each elite reads at a glance as different from its base robot and from the other elite by its main colour.
- acceptance: A1 the elite shooter main colour is not acid green and not the elite heavy colour; A2 the elite heavy main colour is not steel blue and not the elite shooter colour; A3 both colours are the ones the owner picked at the preview and break no color-code reservation (player white + teal + rust, laser green, Duskite violet, magenta, barrel orange, chaser yellow, cyan pickups) unless the owner chose otherwise; A4 eyes and stripes still glow steadily, red eyes and yellow logo plate kept; A5 regular shooter and heavy unchanged.
- gdd_check: Read objective-variants (elites: "same colours with eyes and stripes glowing steadily": conflict with the request, replaced by default edit) and color-code (one main colour per element; acid green = Shooter, steel blue = Heavy; reserved colours listed in A3). Colour values open: picked at the preview. color-code gets an elite row once picked (doc subtask).
- verification_level: standard
- family: gros
- confirmed_by_owner: no (plan and questions handed back 2026-11-20)
- milestone: M2
- next_step: task-564-01-preview
- started: open
- waiting_for: owner answers on Q1 and Q2
- result: open

## Questions
Asked 2026-11-20, each with a default; open until the owner answers.
- Q1 Je lis « couleur différente » comme : chaque élite a une couleur différente de son robot de base ET de l'autre élite (le heavy n'est plus bleu acier non plus). Défaut : oui, les deux élites changent.
- Q2 Couleurs candidates montrées en preview sur le modèle en jeu, tu choisis : élite tireur cuivre/bronze, rouge carmin sombre ou noir gunmetal + liseré blanc ; élite heavy noir gunmetal + bandes or, bordeaux, ou gris anthracite + jaune. Défaut : ces 3 candidates par élite, tu tranches sur la capture.

## Subtasks
1. task-564-01-preview (vault/reference/tasks/task-564-elite-own-colours/task-564-01-preview.md) — bp: colour candidates on both elites in game, one capture, owner go
2. task-564-02-build (vault/reference/tasks/task-564-elite-own-colours/task-564-02-build.md) — bp: apply the chosen colour to both elites
3. task-564-03-capture (vault/reference/tasks/task-564-elite-own-colours/task-564-03-capture.md) — capture: check both elite colours in game
4. task-564-04-doc (vault/reference/tasks/task-564-elite-own-colours/task-564-04-doc.md) — doc: color-code elite row and bp nodes

## Relations
- [[tasks-to-do-index]] — parent index.
- [[task-564-01-preview]] — step 1, bp.
- [[task-564-02-build]] — step 2, bp.
- [[task-564-03-capture]] — step 3, capture.
- [[task-564-04-doc]] — step 4, doc.
