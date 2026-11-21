---
id: task-581-weapon-offer-upgrade-blue-min
description: "Global task: In an offer holding a new-weapon card, every upgrade card is at least blue and its rarity is drawn with luck +7, so weapon versus upgrade is a real choice."
parent: tasks-done-index
kind: task
status: done
---
# Upgrades offered beside a new weapon are blue or higher, drawn with +7 luck

- request: Owner 2026-11-21, verbatim: "Lorsqu'on propose une arme, il faut que l'amélioration qui soit proposé à la place d'une arme soit d'une qualité bleu minimum et tu peux rajouter +7 luck ( qu'on est un vrai choix à faire entre une nouvelle arme et une bonne amélioration )". Owner answer 2026-11-21 (relayed by the main session, verbatim): "ok, tout par défaut" = the plan and the defaults of Q1, Q2, Q3 accepted.
- goal: When an offer shows a new-weapon card (level-up on levels 5, 10, 15...), the upgrade cards offered beside it are never grey or green, and their rarity is drawn as if the miner had 7 more luck, so they are good enough to compete with the weapon.
- acceptance: A1 In an offer with at least one new-weapon card, no upgrade card is grey or green (checked over many draws, e.g. 1000 offers, by an automation test). A2 The rarity of those upgrade cards follows the level-up table with grey and green at 0, weighted by the rarities formula with luck = miner luck + 7: the measured share of purple and yellow is higher than with the miner luck alone. A3 The +7 applies to that draw only: the miner's luck stat, the pause menu stats and offers without a weapon card are unchanged. A4 A reroll of an offer that again holds a weapon card follows A1 to A3; a rerolled offer without a weapon card uses the normal rule. A5 Offers without a weapon card, the bonus chest and the run shop draw as before. A6 Weapon card count and the levels that show them are unchanged. A7 Existing upgrade tests pass, updated only where this change breaks an expectation.
- gdd_check: Read upgrades, rarities, xp-level-up. No conflict: new-weapon cards appear only on level-up levels 5, 10, 15... (1 card, 2 when at least 2 weapons remain), the other cards are upgrades drawn from the level-up table 46/42/6/4/0.66 with weight = base x (1 + 0.1 x luck)^rank. Decisions taken by default (provisional, owner 2026-11-21): blue = the third of the five tiers (grey, green, blue, purple, yellow), blue minimum = grey and green weights set to 0 for those cards; +7 luck is added to the miner luck in that rarity draw only; it applies to every upgrade card of an offer holding a weapon card (2 cards with 1 weapon, 1 card with 2 weapons) and to rerolls that again hold a weapon card. Nothing open. Every pool stat has a blue value or higher (luck 5, piercing from blue targeted), so blue minimum leaves no stat without a card except global piercing at blue, which simply draws purple or yellow or another stat. No code read. GDD edits: upgrades (new-weapon cards bullet) and rarities (base weights bullet).
- verification_level: standard
- family: comportement
- confirmed_by_owner: yes (2026-11-21, "ok, tout par défaut")
- milestone: M2
- next_step: none
- started: 2026-11-21T01:48:31Z
- waiting_for: none
- executor_tokens: input 44, cache write 89053, cache read 1571995, output 16683
- executor_usage: runs 1, turns 22, context start 16k peak 102k, resumes 0, 4 min, units 0.35 M, USD 1.09
- planning_tokens: none (no planner run attributed)
- planning_usage: none
- result: Done. Upgrade cards beside a new-weapon card draw blue or higher with luck +7 for that draw (WeaponOfferMinTier Blue, WeaponOfferLuckBonus 7 on URRUpgradeComponent, commit 2a013585); test RogueRigs.Upgrades.WeaponOfferRarity proves A1-A5 (1000 offers: 0 grey/green, purple+yellow 60.1 % vs 43.7 % at luck alone; rerolls with a weapon follow the rule, rerolls without and shop/plain offers unchanged; miner luck unchanged); RogueRigs.Upgrades 16/16, RogueRigs.LevelUp 9/9 (A6, A7 with no existing test changed). Doc sys-upgrades bc6677a5.

## Questions
Decided 2026-11-21 (owner "ok, tout par défaut"): every default below is accepted; values provisional, owner 2026-11-21.
- Q1 Portée : la règle (bleu minimum, +7 luck) s'applique à toutes les cartes d'amélioration d'un écran qui contient une carte nouvelle arme (2 cartes quand il y a 1 arme, 1 carte quand il y en a 2), pas seulement à une seule. Défaut : toutes les améliorations de cet écran.
- Q2 Luck +7 : ajouté à la luck du mineur pour ce seul tirage de rareté (formule actuelle, LuckFactor 0.1), sans changer sa stat. "Bleu minimum" = gris et vert retirés du tirage de ces cartes (table level-up 46/42/6/4/0.66 devient 0/0/6/4/0.66 avant l'effet de la luck). Défaut : ok tel quel.
- Q3 Reroll : relancer un écran qui contient encore une carte arme garde la règle ; s'il n'en contient plus, tirage normal. Défaut : oui.

## Subtasks
1. task-581-01-weapon-offer-rarity-rule (vault/reference/tasks/task-581-weapon-offer-upgrade-blue-min/task-581-01-weapon-offer-rarity-rule.md) — cpp: Upgrade cards in an offer holding a new-weapon card draw blue or higher with miner luck +7 for that draw; tests prove it.
2. task-581-02-weapon-offer-rarity-doc (vault/reference/tasks/task-581-weapon-offer-upgrade-blue-min/task-581-02-weapon-offer-rarity-doc.md) — doc: sys-upgrades describes the weapon-offer rarity rule as built.

## Relations
- [[tasks-done-index]] — parent index.
- [[task-581-01-weapon-offer-rarity-rule]] — step 1, cpp.
- [[task-581-02-weapon-offer-rarity-doc]] — step 2, doc.
