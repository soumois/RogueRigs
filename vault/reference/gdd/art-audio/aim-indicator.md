---
id: aim-indicator
description: "Aim indicator: thin static red laser sight from the rifle muzzle along the aim, above the floor, no length limit, ending with a red dot on the first robot, barrel or rock. Open for aim feedback."
parent: art-audio-index
kind: spec
status: provisional
---
# Aim indicator

- What (owner 2026-11-02, [[task-415-aim-laser]], replaces the chevrons of [[task-328-aim-chevrons]] to task-331): a thin straight laser line from the shown rifle Muzzle of the [[miner]] along the aim direction, horizontal at Muzzle height, above the floor and parallel to it, never piercing it (owner correction 2026-11-02).
- Why: shows where the auto-fire goes (P2) and gives a stick player, who has no cursor, an aim reference (P1, P2, [[gdd-pillars]]). The 2026-10-27 "not a laser" choice is reversed by the owner (2026-11-02). It must never read as the weapon: a player took the green line for the damage (owner 2026-11-18, trailer feedback), so it is a laser sight, red like a real one, and kept apart from the green player shots ([[readability-rules]]).
- Colour (provisional, owner 2026-11-18, "oui tu peux lancer ça"): laser-sight red, saturated red body about sRGB (255, 35, 25) with a paler red core about sRGB (255, 150, 140); never the player shot green, orange, steel blue or a rarity colour. It differs from enemy red (shots and shooter targeting laser: red moving lines from a robot, [[color-code]]) by being static, thin, from the miner gun and ending with a dot. Was bright lime green ([[task-469-aim-laser-green]]), before that white-gold.
- Weapon-agnostic (owner 2026-10-27): direction only. No spread widening, no pulse per shot, no length tied to a weapon range. Weapon-specific feedback may come later as a separate layer; not part of this node.
- Length (provisional, owner 2026-11-06, [[task-468-aim-laser-unlimited-length]], "On va arrêter de limiter la ligne d'AIM en longueur. Juste cela s'arrête lorsque cela touche un mur ou un robot."): no maximum length; from the Muzzle to the first robot (its shield included), barrel or rock on the aim line, whichever is nearer; rock means breakable blocks and the walls and cliffs of the arena border alike, and the line is never drawn over a wall; pickups, turrets, drone, console and extractor do not stop it; when nothing is hit it runs past the screen edge (was at most 600 uu, [[task-423-miner-aim-laser-range-fade]]) (miner cannot shoot through rock, [[destruction-rules]]).
- Look (provisional, owner 2026-11-18): thin and fairly transparent: core about 1.5 uu wide at about 50 % opacity plus a faint glow of the same red about 4 uu on each side at about 15 % opacity (was core 3 uu, glow 8 uu, owner 2026-11-02); static, no pulse; uniform brightness along the line; no fade at the tip: the line ends sharp on the wall, robot or barrel it touches (provisional, owner 2026-11-06, [[task-468-aim-laser-unlimited-length]]; was the last 150 uu fading, [[task-423-miner-aim-laser-range-fade]]); unlit.
- End dot (provisional, owner 2026-11-18): where the line touches a robot, barrel, rock or wall, a bright red dot about 8 uu across, fully opaque, pale red-white centre, soft red halo about 6 uu around it, camera-facing so the game camera sees it round; static, no pulse; no dot when nothing is hit and the line runs past the screen edge. No other reticle; in the reference the hex brackets are the player cursor, not part of the laser (owner 2026-11-02).
- Behaviour: pure visual, no collision, no gameplay effect; never places the [[drone]]. It shows the raw aim and follows the cursor continuously, never jumping when the cursor enters or leaves a robot: the aim assist and the robot under the cursor change only the bullets' angle, never the laser (provisional, owner 2026-11-22, [[task-588-aim-laser-raw-aim]]).
- Scope: the miner only; turrets have no aim laser (owner 2026-11-02). The chevron values and fixes (tasks 328 to 331, [[task-329-aim-chevrons-fade]], [[task-330-aim-chevrons-sharp]]) are in git history; the chevron code and M_AimChevrons are removed.
- Light mask: no compensation; the far part of the laser fades with the screen darkening around the miner ([[mpp-player-light-mask]]; owner 2026-10-27, "Laisser s'éteindre").
- Visibility: shown whenever the miner is alive, mouse and stick alike; hidden at death (owner 2026-10-27, default accepted).
- Reference images (in `Art/Source/aim-indicator/`, placed by task-328-01, owner 2026-10-27): `mockup-chevrons.png` (the chevron mockup the owner validated); `base-screenshot.png` (owner screenshot of the build the mockup was drawn on); `mockup-chevrons.ps1` (script that drew the mockup); `owner-screenshot.webp` (original owner image, source of the base screenshot); `owner-test-2026-10-27.webp` (owner screenshot of the task-328 build, 2026-10-27: five equally bright chevrons, blurry edges; source of [[task-329-aim-chevrons-fade]] and [[task-330-aim-chevrons-sharp]]); `owner-test-2026-10-27-b.webp` (owner screenshot of the task-329/330 build, 2026-10-27: sharp edges, beige chevrons, fade barely visible; source of [[task-331-aim-chevrons-fade-measured]]). The mockup values are approximate, read off a drawing, not game values. Laser reference (owner 2026-11-02): `laser-reference-2026-11-02/` (f01 to f08 at 4 fps and `sheet.png`, 00:03 to 00:05 of an owner co-op top-down video: thin bright straight lasers, one colour per player).
- Later, not in scope: turret placement preview at the aimed spot.
- Milestone: M3 (juice).

## Relations
- [[art-audio-index]] — parent index.
- [[miner]] — the aim it shows.
- [[color-code]] — colour table, aim laser row.
- [[readability-rules]] — colours it must avoid.
- [[sys-aim-indicator]] — the C++ component and material contract that implement it.
- [[ground-telegraph]] — projected-decal technique the former chevrons used.
- [[task-415-aim-laser]] — replacement of the chevrons by the aim laser (owner 2026-11-02).
- [[task-329-aim-chevrons-fade]] — fix of the missing distance fade (owner test 2026-10-27).
- [[task-330-aim-chevrons-sharp]] — fix of the blurry chevron edges (owner test 2026-10-27).
