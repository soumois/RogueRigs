---
id: color-code
description: "Color of every element: rock, ore, heal ore, barrel, pickups, player side, shots, each robot. Open before any asset, VFX or prompt."
parent: art-audio-index
kind: spec
status: approved
---
# Color code

| Element | Color |
|---|---|
| Breakable rock | light lilac-violet top, a thin glowing orange-yellow border on a slight chamfer of the top edge with a subtle glow on the top near the edge, faceted low-poly sides of dark violet, mid violet and a few lighter facets, violet dominant (owner 2026-11-06, provisional, [[task-480-rock-slab-chamfer-facets]]; was dark sides with soft vertical shading and no dark lines, [[task-478-wall-lines-emissive-edge]]; was dark stratified sides, owner 2026-11-05, [[task-471-wall-look-reference]]; was light grey tinted violet; the orange rim is a detail, not "explodes"); intact rock has a smooth top with no cracks; cracks, then tilted plates, show damage (owner 2026-10-17, task-219, [[rock-look-reference]]) |
| Rock destruction debris | the rock's own colours: lilac top fragments and dark and mid violet side fragments, never near white, no bloom glow; amount, size and duration unchanged (owner 2026-11-13, UI batch, provisional; was near white) |
| Ore rock (Duskite) | same base + glowing violet crystals (kept, owner 2026-10-10) |
| Barrel, special barrel crate | orange (the special barrel crate: owner 2026-11-21, provisional, [[objective-variants]]) |
| Secondary objective beacon lamps | blinking white on armored crates, black boxes (lens and top cap of the pod lamp) and rare ore veins; blinking orange on the special barrel crate, on its own material (explodes); the black box data slots blink magenta, a detail (special barrel orange: owner 2026-11-21; black box white lamp and magenta slots: main-session defaults 2026-11-21 while the owner was away; provisional, [[objective-variants]]) |
| Riftstone (meta ore: deposits, chunks, HUD and Upgrades icon) | deep saturated sapphire royal blue with a lighter royal blue centre, on the Duskite crystal meshes; deposit linear Color (0.01, 0.045, 0.6), GlowColor (0.03, 0.09, 0.85), glow 0.6; chunks bright (0.03, 0.09, 0.85) and dark (0.01, 0.045, 0.6); never cyan or teal (owner 2026-11-24, "Go, Riftstone A", provisional, picked at the preview of [[task-594-meta-progression-look]]; the critic flagged it as the blue family of the heavy steel blue, which the owner accepted by picking A; icon in [[meta-progression-ui-assets]]) |
| Heal ore and heal pickups | red |
| Ore pickup (Duskite chunk) | glowing Duskite violet crystal cluster, like the HUD ore icon, with a violet trail (owner 2026-10-15, provisional until modelled, task-189); the owner judges it distinct enough from the lilac core of the big XP chip |
| Rare ore vein and shard (secondary objective) | deep emerald green crystal plates set in a seam in the rock wall and over its top, the shard an emerald tablet with a bright pale mint-white glowing core; darker and bluer than the player shot green and the Shooter acid green (owner 2026-11-21, provisional, proposal C picked knowing the critic's fail on the green family of the Shooter and the player shots, a deviation he chose; [[art-prompts-rare-ore]]) |
| XP pickups | glowing cyan, shaped as a hex nut (owner 2026-10-13, provisional until modelled; resource pickups other than ore keep this look); the big XP block (many pieces merged) is a data chip whose glowing core is bright magenta-pink with a glow of the same hue (owner 2026-10-13, was white), on a dark gunmetal board; implemented as MI_PickupXPBig: base (1, 0.15, 0.75), emissive (1, 0.2, 0.8) x 4, with magenta trail NS_XPTrailBig and sparkle NS_PickupSparkleBig; the big XP chip core now glows lilac-violet, GlowColor about (0.8, 0.25, 1.0), provisional, owner 2026-10-13, while NS_PickupSparkleBig, NS_XPTrailBig and MI_PickupXPBig stay magenta (a mismatch for the owner to decide) |
| Miner, turrets, drone | white + teal + rust |
| Drone camera eye | glows orange (1, 0.45, 0.08), a detail on a white + teal + rust element (owner 2026-10-21, "c'est juste visuel", task-279, provisional intensity) |
| Player laser shots (burst rifle, turrets), their impact sparks, the burst rifle and turret muzzle flashes | the green of the owner reference `Art/Source/muzzle-flash/owner-ref-green-laser-muzzle-2026-11-05.webp`: bright saturated green with several tones, pale white-green hot core, bright green body, darker green edge and glow, never one flat colour; never the Shooter acid green (owner 2026-11-05, "La couleur verte sur l'image semble bien pour l'instant", provisional, [[task-464-player-shot-colour]]; was white-gold); the shots (not the flashes or impacts) leave a short tapering trail of the same green, pale at the bullet, fading to transparent dark green, about 160 uu long and as wide as the bullet (15 uu) at its head, tapering to nothing, gone with the bullet at impact (owner 2026-11-18, provisional; length raised from the 100 uu default on the task-562 preview capture, where 100 uu hid inside the bullet's own streak) |
| Shotgun pellets (projectiles), their impact sparks and muzzle flash, mining laser | white-gold, the normal bullet look (shotgun: owner 2026-11-05, "ce sont des projectiles donc garde l'effet bullet normal", [[task-464-player-shot-colour]]; impact sparks: owner 2026-11-05, [[task-432-player-shot-impact-sparks]]) |
| Aim laser | laser-sight red: thin, static, fairly transparent red line from the miner rifle with a bright red dot where it touches; told from enemy red by being static, thin, from the miner and dotted (owner 2026-11-18, provisional, [[aim-indicator]]; was bright lime green, [[task-469-aim-laser-green]], which players took for the shot; before that white-gold) |
| Player shot impacts (where a player shot hits a robot, rock, barrel or ends) | flat cartoon impact burst after the owner reference `Art/Source/impact-burst/owner-ref-impact-burst-2026-11-05.png`: bright core, radial star of sharp spikes, soft glow, small solid and outlined triangles flying out; white for projectiles (shotgun pellets), keeping the warm gold-orange accents and glow of the reference; green for lasers (burst rifle, turrets), the varied green of the player laser row (pale white-green core and spikes, bright green spikes, dark green glow); small and short so the robot and the damage number stay readable (owner 2026-11-05, "blanc pour projectile, vert pour le laser", provisional, [[task-465-shot-impact-burst]]; replaces the impact sparks of [[task-432-player-shot-impact-sparks]] and [[task-464-player-shot-colour]]) |
| Ground aim marker (lobbed weapons) | the green of the owner-supplied crosshair texture (`Art/Source/aim-indicator/owner-crosshair-2026-11-27.png`), black transparent, about 72 uu across, flat on the floor at the cursor distance on the aim line, dimmer beyond range, unlit, static, semi-transparent; see the exception "ground aim marker green" (owner 2026-11-27, provisional, [[aim-indicator]]; was player-side teal, [[task-616-lob-ground-aim-marker]]; replaces the strip and landing rings of [[task-614-lob-ground-aim-zone]]) |
| Command console, shuttle | white + teal (player side) |
| Console marked rocks | pulsing white outline |
| Enemy shots, targeting laser | red (moving lines, from a robot); the miner aim laser is also red but static, thin and dotted (owner 2026-11-18) |
| All robots | red eyes + yellow logo plate (Heavy, Kamikaze, Chaser v2 and shield chaser v2: the yellow Kessler-Voss emblem as a decal on the mesh like the shield emblem, on the top surface seen by the game camera, Meshy meshes not regenerated; owner 2026-11-10, provisional, [[task-499-robot-logo-decals]]) |
| Chaser | company yellow |
| Kamikaze | dark gunmetal + pulsing orange core |
| Chaser shield | physical riot shield: charcoal #33363B plate front and back, yellow and black diagonal stripes on the cut corners and over the top edge, dark gunmetal grip and bolts, yellow Kessler-Voss logo (KV and facets only, no plate) on the front; its fragments use the same texture (owner 2026-10-17, provisional: charcoal chosen over yellow and light grey so the shield stands out from the yellow chaser and the floor, task-225, task-226; [[art-prompts-shield]]) |
| Shooter | acid green |
| Heavy | steel blue + yellow/black hazard stripes |
| Elite heavy | bordeaux, linear about (0.16, 0.008, 0.025), in place of the steel blue; yellow/black stripes kept and glowing (owner 2026-11-20, provisional, picked at the preview of [[task-564-elite-own-colours]]; the critic flagged red as the enemy-fire colour; the owner picked it after the preview) |
| Elite shooter | copper, linear about (0.479, 0.171, 0.033), in place of the acid green; red eyes and yellow logo plate kept (owner 2026-11-20, provisional, [[task-564-elite-own-colours]]; the critic flagged that it reads orange under the miner light, near the barrel orange; the owner picked it after the preview) |
| Normal / critical damage number | white / larger white-gold |
| Void space background | clouds in saturated indigo, electric violet and magenta (the floor's violet-magenta family, saturation raised), plus deep ultramarine blue as second hue, mainly in the deep layer (saturated, never grey steel blue); stars white with a slight warm or cool shift; never acid green, steel blue, red, orange, cyan, teal, salmon or pink (owner 2026-10-27, provisional, [[task-332-space-background]]; B3 of [[task-335-space-texture-layers]] replaces "low saturation"; pink cores in the brightest cloud centres tolerated by the owner 2026-10-27, deviation kept on purpose, task-335-02) |
| Background asteroids (void) | breakable rock family, light grey tinted violet, flat, no crystals, darker than the arena rocks so they read as background, not ground (owner 2026-10-27, provisional, [[task-334-near-asteroids]]) |
| Heal number ("+N" on the miner) | green, linear (0.1, 1, 0.2), the heal ring green; a small detail, so the Shooter keeps acid green as main colour (owner 2026-10-27, provisional, [[task-324-heal-numbers]], [[damage-numbers]]) |
| Level-up text and floor wave | gold, linear (1, 0.72, 0.15), a brief event, not a rarity colour (owner 2026-11-05, provisional, [[task-441-level-up-effect]]) |
| Ore number (Duskite icon + "+N" on the miner) | icon in its own violet colours (the HUD ore icon), "+N" white like a normal damage number (owner 2026-11-04, provisional, [[task-430-ore-pickup-number]], [[damage-numbers]]) |
| Actor shadows (miner, drone, robots, turrets, barrels, bonus chest) | dark desaturated purple-grey, about sRGB (45, 35, 55), never pure black (owner 2026-11-05, provisional, [[task-472-actor-blob-shadows]]) |

Exception (owner 2026-10-11): the explosion warning sign on the barrel is a yellow triangle with a black border and a black burst, chosen by the owner after a reference sign; the yellow and black hazard stripes stay reserved for the heavy ([[barrel-asset]]).

Exception "flame turret fuel tank" (owner 2026-11-27, provisional, [[task-608-flame-turret-mesh-reference]]): the fuel tank body of the flame turret mesh reference is the barrel orange, a deviation from white + teal + rust chosen by the owner ([[flame-turret]]).

Exception "ground aim marker green" (owner 2026-11-27, provisional): the ground aim marker of the lobbed weapons is the green of the crosshair texture the owner supplied, not the player-side teal; a deviation chosen by the owner, kept although green is the player shot colour and the aim laser was moved off green because players took it for a shot ([[aim-indicator]]).

Exception "console state lamps" (owner 2026-10-23, provisional): the command console orange lamps turn red (Locked), orange (Idle), green (Hacking, Complete) and its screen black or green; a small detail on a white + teal element, allowed despite red and green being enemy colours ([[objective-console]]).

- Colour principle (owner 2026-10-13): an element is coded by its main colour, the colour that dominates it, not by a detail. A small detail may reuse a colour that belongs to another element (the barrel is orange with a yellow sign, and yellow stays the chaser colour). The same colour may appear as a detail on any element.
- Not rigid (owner 2026-11-05): this table applies as [[readability-rules]] says, "Colour rules are not rigid"; it must not go against what a player expects, and explosion effects may hold red.
- Big XP block (owner 2026-10-13, replaces the white block of 2026-10-12): bright magenta-pink with a glow of the same hue, scale 1.8 unchanged; magenta is not the main colour of any other element.

## Relations
- [[art-audio-index]] — parent index.
- [[readability-rules]] — why these colors.
- [[barrel-asset]] — the barrel and its yellow and black warning sign.
- [[objective-console]] — the console state lamps exception.
- [[damage-numbers]] — damage and heal number rules.
- [[task-564-elite-own-colours]] — the task that picked the elite colours.
- [[meta-progression-ui-assets]] — the Riftstone icon.
