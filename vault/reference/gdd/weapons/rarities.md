---
id: rarities
description: "Five upgrade rarity tiers (grey to yellow): fixed value per tier, luck-weighted draw, UI-only colors. Open for card generation or balance."
parent: weapons-index
kind: spec
status: approved
---
# Rarities

- Tiers, low to high: grey, green, blue, purple, yellow. Effects are always yellow.
- Rarity colors appear only in the interface (upgrade cards, HUD), never on an object in the arena ([[readability-rules]]).
- Each (stat, target, tier) has one fixed value, the same in every run. Values: [[upgrades]] (owner 2026-11-14, [[task-553-card-values-drgs]]).
- Draw (provisional): each tier has a base weight; luck raises the weight of higher tiers: weight = base weight × (1 + k × luck)^rank, with rank 0 (grey) to 4 (yellow), then normalized. Placeholders: base weights and k in `UpgradeRarities.csv`, columns `BaseWeight` and `LuckFactor`, one row per tier (`Grey`, `Green`, `Blue`, `Purple`, `Yellow`).
- Base weights by source (owner 2026-11-14, provisional, [[task-554-rarity-by-source]], after DRGS at luck 0; replaces the single table shared by every source and the chest's temporary luck bonus), grey / green / blue / purple / yellow: level-up 46 / 42 / 6 / 4 / 0.66 (owner 2026-11-20, provisional: yellow about 0.67 % per card, so a 3-card level-up holds a yellow card about 2 % of the time at luck 0; yellow weight was 2, about 6 % per level-up); run shop 0 / 10 / 65 / 15 / 10; bonus chest 0 / 0 / 20 / 60 / 20. High rarity comes mostly from the chest and the shop. The miner's luck raises the higher tiers on every source with the formula above, so more luck gives better cards more often; a luck gain between levels is planned later ([[wishlist]]). A reroll draws from the table of its own screen. Offer with a new-weapon card (owner 2026-11-21, provisional): the level-up table with grey and green at weight 0, drawn with the miner's luck +7 for that draw only, for every upgrade card of that offer ([[upgrades]]).
- Until 2026-11-14: a bonus chest added a temporary luck bonus to its draw ([[objective-bonus-chest]]).
- Milestone: M1 (owner 2026-10-03, moved from M2).

## Relations
- [[weapons-index]] — parent index.
- [[upgrades]] — what a tier scales.
- [[player-stats]] — the luck stat.
