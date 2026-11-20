---
id: ore-blocks
description: "Ore blocks: tougher than rock, always drop ore whatever broke them, explosions destroy them like any block. Look and values."
parent: terrain-index
kind: spec
status: approved
---
# Ore blocks

- Tougher than plain rock blocks: drone dig time 2 s per 67 uu block at mining speed 1, against 0.65 s for rock (rock was 0.5 s until [[task-260-rock-dig-time-065]]) (owner 2026-10-20, provisional, [[task-259-ore-dig-time-2s]]; was 1.5 s, owner after handover-2026-10-06).
- Each broken ore block pops one ore chunk (DRGS-like arc then suction, [[xp-level-up]]); ore value per chunk: `OreTypes.csv` row `Duskite`, column `ChunkValue` (owner 2026-10-10, provisional).
- The chunk drops whatever destroyed the block, drone or explosion; no extra bundle ([[ore-economy]]; owner, after handover-2026-10-06).
- The chunk lands within about one cell of the broken block, so it never rests over unbroken rock (provisional, task-027-01, owner to judge). Replaced 2026-10-15 (owner, provisional, task-195): chunks fly the long floaty pop up to 300 uu ([[xp-level-up]]) and may land on unbroken rock, accepted for now.
- Any explosion destroys every block in its radius ([[explosions]]): luring a kamikaze onto a vein is a valid tactic. A deposit is never left partly destroyed: when an explosion (any source) destroys one of its blocks, the whole deposit breaks and pops all its chunks; heal veins too (owner 2026-10-15, provisional).
- Look (owner 2026-10-10, validated): same base as breakable rock, with glowing violet crystals, kept as built. The ore is called Duskite (provisional name, replaces "gold"; the owner wanted a name apart from the gold colour); Duskite is the only ore for now ([[color-code]]). On screen the ore is always called "Duskite", never "Ore" (owner 2026-10-30, [[task-392-duskite-on-screen]]); the name stays provisional, so renaming it later means changing every on-screen text again. Code identifiers and vault ids keep "ore".
- Values above are provisional, set by the owner on 2026-10-01; ore value per pickup: `ChunkValue` (owner 2026-10-10).
- Milestone: M1.

- Deposits (owner 2026-10-10, replaces the 3 × 3 veins): ore comes in groups of 2 × 2 blocks, never isolated; touching any block mines the whole deposit at once, its 4 blocks break together after one block dig time (2 s since owner 2026-10-20, provisional, was 1.5 s); the 4 chunks pop one by one during that dig, evenly spread (one every 0.5 s, was 0.375 s; owner 2026-10-19, [[task-235-ore-loot-over-dig]]), an explosion pops the remaining ones at once. A 2 x 2 deposit is one entity, also in its look: one crystal formation per deposit, at least 3 variants per ore type (owner 2026-10-19, [[task-234-ore-deposit-look]]). A deposit is identified by its own id, not by neighbouring blocks: deposits may touch.
- Duskite spawn rate (owner 2026-10-10): the share of rock blocks that are Duskite and the group size are `OreTypes.csv` row `Duskite`, columns `RockShare` and `GroupSize` (2 × 2 groups), placed at grid build. Each ore type has its own row in that table (share of rock, group size, value, colour); only Duskite exists for now. A deposit may not overlap heal veins or barrels; since 2026-10-13 console-marked rocks include ore deposits ([[objective-console]]); the start zone needs no protection: if a block of a deposit is destroyed there (for example by the arrival capsule), its chunks are thrown to the ground like any explosion drop.

- Veins (owner 2026-11-14, provisional, [[task-552-duskite-veins]], after the DRGS video of 2026-11-13; replaces the uniform scatter of single deposits set by `RockShare`): Duskite deposits are laid in veins, a strip 2 cells wide made of 2 × 2 deposits in a row, each deposit mined as above. A vein starts at a floor face and runs across the rock mass, through to the other side when the mass is thin enough, straight or with one bend; its crystals show on the wall tops. About 14 veins and about 300 Duskite per level layout (was about 1 400 Duskite in about 370 single deposits); placement fully random, nothing computed from the miner's spawn (owner 2026-11-14: in DRGS the extractor sometimes broke deposits and they only had to be collected; the start zone keeps no protection); vein length random from 3 to 8 deposits (12 to 32 Duskite). Values in `OreTypes.csv`, provisional.
- Vein shape (owner 2026-11-20, provisional, "leur groupement doit être plus chaotique (pas faire une ligne droite)"; replaces "2 × 2 deposits in a row ... straight or with one bend" above): a vein stays a group of 2 × 2 deposit entities, each touching another deposit of its vein, but the group is a chaotic, irregular clump, never a straight line; vein count, length (3 to 8 deposits), Duskite per level, crystals per deposit and mining rules unchanged.
- Vein shake (owner 2026-10-07 fifth test): all blocks of a vein being mined shake together.

- Pulse desync (owner 2026-10-20, provisional): Duskite crystals and pickups do not pulse together: each gets a seeded random phase and a pulse rate within +-20 percent ([[sys-grid-deposits]]).

## Relations
- [[terrain-index]] — parent index.
- [[explosions]] — destroy every block in the radius, ore included.
- [[sys-grid-deposits]] — crystal pulse data (seeded phase and rate).
