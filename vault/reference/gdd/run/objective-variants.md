---
id: objective-variants
description: "Other objective types: find X special ore (provisional) and a boss fight (deferred, entity undefined). Open for objective design."
parent: run-index
kind: spec
status: provisional
---
# Objective variants

- **Special ore:** find X special ore in a rare vein, distinct from regular ore. It replaced the endless-wave objective, which added nothing over the base loop; ore hunting uses pillar P3. X and the vein's look: open. Milestone: M2.
- **Boss:** kept as an idea, deferred. The boss entity is undefined; the heavy robot is not a boss ([[enemy-heavy]]).
- **Elite** (owner 2026-11-14, provisional, [[task-555-elite-heavy]], [[task-556-elite-shooter]], DRGS lead 4): a reinforced existing robot, heavy or shooter drawn at random, is the mandatory objective of levels 2 and 4 instead of the console (console on levels 1 and 3). It arrives when the alert bar reaches 80 %, off screen like the console, with the edge locator arrow and a letter E on the alert bar; the bar is paused until it dies. Shown 1.5 × on screen, collision unchanged (fits the 3-cell corridors), attack area 1.5 ×, damage unchanged, immune to knockback, same colours with eyes and stripes glowing steadily; health set for about 40 s of focused fire with the owner's level-2 damage per second of 2026-11-13; a red health bar at the top centre in the riveted HUD frame, named ELITE HEAVY or ELITE SHOOTER. Death: drops the bonus chest already open (5 Duskite, 3 big XP chips, 3 cards purple or yellow only, 75 / 25 before luck). An elite is not the boss.
- **Elite shooter attack** (owner 2026-11-14, provisional, [[task-556-elite-shooter]]): it aims at the miner's position; an orange danger zone of 250 uu radius shows on the ground and a second circle grows to its edge in 1.5 s ([[ground-telegraph]]), then the impact hurts the miner if still inside. Straight fast shell with line of sight, lobbed shell over the rock without; fires only on screen; one ground shot every 2.5 s; the impact breaks no rock and never hits robots.
- **Secondary objective** (owner 2026-11-14, provisional, [[task-557-armored-crates]], DRGS lead 5): each level draws one optional objective among armored crates, black boxes and special barrels, counted on the HUD (for example ARMORED CRATES 0/3); it never pauses the alert bar; finished before extraction it gives +3 luck for the rest of the run, announced by a banner; unfinished gives nothing. Every item of a secondary objective carries the same blinking white beacon.
  - Armored crates ([[task-557-armored-crates]]): 4 per level, 3 to open; a 2 × 2 grid object the drone cannot dig and shots do not damage; only an explosion (barrel, kamikaze) opens it; at least one barrel within 350 uu of each; drops 15 Duskite. Look: dark reinforced steel crate, rivets, Duskite violet glow at the seams.
  - Black boxes ([[task-558-black-boxes]]): 4 per level, 3 to recover; a 2 × 2 Rig wreck buried at least 3 cells inside a rock mass, its top showing on the wall; the drone digs it like an ore deposit (2 s) once reached, or an explosion frees it; it pops one magenta data chip (the big XP chip, 8 XP) whose pickup counts.
  - Special barrels ([[task-559-special-barrels]]): 8 per level, 6 to destroy; barrel rules (health 20, explodes 1.5 s later), in walls along paths and inside rock masses; any destruction counts, explosions included. Look: the orange barrel with a blue-white company band.
- How variants fit the alert-tier events: elite and console alternate as the mandatory objective, the secondary objective is drawn per level (owner 2026-11-14); special ore stays open.

## Relations
- [[run-index]] — parent index.
- [[objective-console]] — the mandatory objective.
- [[ore-blocks]] — regular ore, for contrast.
