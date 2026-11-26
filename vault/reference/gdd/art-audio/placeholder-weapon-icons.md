---
id: placeholder-weapon-icons
description: "TEMPORARY placeholder HUD weapon icons (padlock and each weapon up to the orbit drones): sources, picks and keying; replace when the final weapons are decided."
parent: art-audio-index
kind: note
---
# Placeholder weapon icons (temporary)

**Status: temporary.** These four images are placeholders for the weapon slot HUD until the weapons are decided (owner 2026-10-12). Do not treat them as final art and do not build on their design.

| Icon | File in `vault/assets/` | Candidate (run in `Art/Source/weapon-icons/`) |
|---|---|---|
| Padlock (locked slot) | `placeholder-icon-padlock.png` | `20261012-170024-weapon-icons-1.png` (owner pick) |
| Burst rifle | `placeholder-icon-burst-rifle.png` | `20261012-170141-weapon-icons-2.png` |
| Shotgun | `placeholder-icon-shotgun.png` | `20261012-170244-weapon-icons-1.png` |
| Turret launcher | `placeholder-icon-turret-launcher.png` | `20261012-170401-weapon-icons-2.png` |
| Arc turret (task-597, keep) | none (owner away, not copied) | `Art/Source/arc-turret-icon/20261126-091506-arc-turret-icon-1.png`, prompt `prompts/01-arc-turret.txt` |
| Carbine (task-599, keep) | none (owner away, not copied) | `Art/Source/carbine-icon/20261126-095320-carbine-icon-1.png`, prompt `prompts/01-carbine.txt` |
| Homing SMG (task-600, keep) | none (owner away, not copied) | `Art/Source/homing-smg-icon/20261126-133237-homing-smg-icon-1.png`, prompt `prompts/01-homing-smg.txt` |
| Flame turret (task-602, keep) | none (owner away, not copied) | `Art/Source/flame-turret-icon/20261126-142007-flame-turret-icon-1.png`, prompt `prompts/01-flame-turret.txt` |
| Grenade launcher (task-603, keep) | none (owner away, not copied) | `Art/Source/grenade-launcher-icon/20261126-143946-grenade-launcher-icon-2.png`, prompt `prompts/01-grenade-launcher.txt` |
| Escort drones (orbit drones, task-604, keep) | none (owner away, not copied) | `Art/Source/orbit-drones-icon/20261126-150214-orbit-drones-icon-2.png`, prompt `prompts/01-orbit-drones.txt` |

- Made by the art agent ([[agent-art]]) on a flat magenta background; reviewed by the critic (8 of 8 pass, `Tools/content/logs/20261012-weapon-icons.review.json`); the owner chose the padlock variant 1, the others follow the critic's picks. The Orchestrator copied them to `vault/assets/` on the owner's instruction.
- The weapon shapes are generic gun anatomy chosen by the agent: the weapon nodes give no visual detail beyond colours.
- Where to replace: textures /Game/RogueRigs/UI/Icons/T_Icon_* (imported from Art/UI/Icons/); the weapon-name to texture mapping is the function GetWeaponIcon in WBP_Weapons (the padlock is the brush of LockImage0..3). A new weapon needs a new branch in GetWeaponIcon. Since task-168-04 the same mapping also exists in C++ (`URRIconSettings` `WeaponIcons` / `LockedSlotIcon`, read by `URRIconLibrary`, [[sys-upgrades]]), meant to become the single place once WBP_Weapons calls it; until then, a change goes in both.
- Arc turret (task-597-03, 2026-11-26): GPT Image 2 image-to-image with the turret launcher candidate as style reference, 4 candidates; the critic passed c1 only (c2 to c4 fail A4, review `Art/Source/arc-turret-icon/20261126-091506.review.json`); executor pick c1 (owner away), front view where the others are side views. Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_arc_turret.png` (235 x 256, no pink spill); rejected candidates in `Saved/Scratch/` only.
- Carbine (task-599-03, 2026-11-26): GPT Image 2 image-to-image with the burst rifle candidate as style reference, side view, 4 requested; 2 were refused by the image provider (content policy, no reworded retry), 2 delivered; the critic passed both and picked c1 (review `Art/Source/carbine-icon/20261126-095320.review.json`); executor pick c1 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_carbine.png` (256 x 84, no pink spill); c2 in `Saved/Scratch/` only.
- Homing SMG (task-600-03, 2026-11-26): GPT Image 2 image-to-image with the burst rifle candidate as style reference, side view with a lock-on sensor carrying five green lamps, 4 requested; 1 refused by the image provider (content policy, no reworded retry), 3 delivered; the critic passed all three and picked c1 (review `Art/Source/homing-smg-icon/20261126-133237.review.json`); executor pick c1 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_homing_smg.png` (256 x 139, no pink spill); c2 and c3 in `Saved/Scratch/` only.
- Flamethrower (task-601-03, 2026-11-26): GPT Image 2 image-to-image with the burst rifle candidate as style reference, side view with an under-slung fuel tank, a feed hose, a flared nozzle and a small yellow-orange pilot flame, 4 requested; 2 refused by the image provider (content policy, no reworded retry), 2 delivered; the critic passed both and picked c1 (review `Art/Source/flamethrower-icon/20261126-140034.review.json`; noted the orange flame as an allowed detail and a flame absent from the other icons); executor pick c1 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_flamethrower.png` (256 x 106, no pink spill); c2 in `Saved/Scratch/` only.
- Flame turret (task-602-03, 2026-11-26): GPT Image 2 image-to-image with the turret launcher candidate as style reference, side view of a tripod post turret with a fuel canister, a feed pipe, an orange nozzle and a short yellow-orange flame, 4 requested, 4 delivered; the critic passed c1 to c3 and failed c4 (A4, slab base instead of the tripod) and picked c1 (review `Art/Source/flame-turret-icon/20261126-142007.review.json`; noted the orange nozzle as an allowed detail matching BP_FlameTurret); executor pick c1 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_flame_turret.png` (256 x 166, no pink spill); c2 to c4 in `Saved/Scratch/` only.
- Grenade launcher (task-603-03, 2026-11-26): GPT Image 2 image-to-image with the burst rifle candidate as style reference, side view with a wide barrel, a revolving drum and a white and teal grenade on top, 4 requested; 1 refused by the image provider (content policy, no reworded retry), 3 delivered; the critic passed all three and picked c2 (review `Art/Source/grenade-launcher-icon/20261126-143946.review.json`; the warm lit muzzle bevel read as lighting, not orange); executor pick c2 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_grenade_launcher.png` (256 x 134, no pink spill); c1 and c3 in `Saved/Scratch/` only.
- Escort drones (task-604-03, 2026-11-26): GPT Image 2 image-to-image with the burst rifle candidate as style reference, three puck-shaped white and teal drones evenly spaced on a teal orbit ring seen from the side and slightly above, 4 requested, 4 delivered; the critic passed all four and picked c2 (review `Art/Source/orbit-drones-icon/20261126-150214.review.json`; noted the flat 4:1 ring makes the icon shorter in the slot than the 2:1 weapon icons, a higher camera being the fix if the owner wants it); executor pick c2 (owner away). Keyed with `Tools/art/ui_icon_prepare.js --keep-aspect` to `Art/UI/Icons/T_Icon_orbit_drones.png` (256 x 81, no pink spill); c1, c3 and c4 in `Saved/Scratch/` only.
- Use: the padlock is a 256 x 256 transparent PNG (task-108-02); the three weapon icons are trimmed PNGs that keep their aspect ratio (task-109-01, longest side 256: rifle 256 x 105, shotgun 256 x 98, launcher 256 x 170), no longer square and shown in the weapon slots (task-106-02, [[wbp-weapons]]). When the final weapons exist, replace the icons in the single mapping place of WBP_Weapons and delete these files.

## Relations
- [[art-audio-index]] — parent index.
- [[agent-art]] — the agent that produced the candidates.
- [[wbp-weapons]] — the HUD widget that shows them.
- [[color-code]] — the colours the icons follow.
- [[arc-turret]] — the weapon of the arc turret icon.
- [[carbine]] — the weapon of the carbine icon.
