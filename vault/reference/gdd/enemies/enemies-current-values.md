---
id: enemies-current-values
description: "Current robot speeds, caps, spawn timings and hordes (values as of 2026-10-09). Open to know what the spawn values are now."
parent: enemies-index
kind: note
---
# Enemies — current values

Current values (2026-10-09; [[enemies-spawn-rules]] keeps the rules and [[enemies-tuning-history]] the history): robot speeds: `EnemyStats.csv` column `MoveSpeed`, one row per robot; level 1 at most 80 alive (150 kept for the last level, see [[difficulty]]); at most 3 heavies and 4 shooters alive; at most 1 heavy per pack, so heavies come from different sides (provisional, owner 2026-10-23); first robot at about 1 s, lone chaser every 2.35 s until the first pack at 15 s, then at most one lone robot every 4 s, waves every 10 → 7.5 s on level 1 (owner 2026-11-20, provisional; was 2.35 s and 7.1 → 5.5 s; 7.1 → 4.1 s in the last-level profile, unchanged); hordes at about 1:35 and 2:55 with 34–51 robots; packs 6–10 robots until 1:30, kamikazes and shooters rare (one pack in two at most one each); spawn band 400–900 uu beyond the view with the 45 / 40 / 15 heading split and the detour filter in every sector (owner 2026-11-20, provisional; was 100–500 uu, 55 / 35 / 10, no filter in front); robots left far behind are relocated into the spawn band with the same split. 

## Relations
- [[enemies-index]] — parent index.
- [[enemies-tuning-history]] — dated owner decisions behind these values.
