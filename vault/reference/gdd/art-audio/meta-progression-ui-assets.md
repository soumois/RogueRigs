---
id: meta-progression-ui-assets
description: "ROGUE RIGS game logo (in use) and the meta-progression UI art of task-594, unused since 2026-12-23: frames, plates, icons, sources, cut script."
parent: art-audio-index
kind: spec
status: provisional
---
# Game logo and meta-progression UI assets

Made in [[task-594-meta-progression-look]] (task-594-02, owner go on the mockups 2026-11-24, "Go, Riftstone A"), provisional. Cut from Kie.ai images drawn after the validated mockups in `Art/Source/meta-progression-look/` (title -173556, saves -173722, modal -173846, upgrades -174012).

- In use since 2026-12-23: T_Meta_Logo only. The owner preferred the trial screens, built from the shared pieces ([[ui-shared-pieces]]) and the T_Icon_Stat_* icons. The other textures below and the MI_Riftstone* materials stay in the project without a user; deleting them is the owner's call.

## Files
Sources and run logs in `Art/Source/meta-progression-ui/` (prompts in `prompts/`, run ids in `scripts/runs.json`); textures in `Art/UI/Meta/`, made by `node Art/Source/meta-progression-ui/scripts/cut_ui.js` (magenta key through `Tools/art/ui_icon_prepare.js`), imported in `/Game/RogueRigs/UI/Meta/` (UI group, no mips, EditorIcon compression).

| Texture | Size | Use | 9-slice margins (L, T, R, B) |
|---|---|---|---|
| T_Meta_Logo | 1024 x 289 | ROGUE RIGS game logo, title screen and main menu (task-595) | none |
| T_Meta_PanelFrame | 377 x 512 | save cards, delete modal, upgrades detail panel | 0.19, 0.13, 0.19, 0.13 |
| T_Meta_TileFrame | 229 x 232 | upgrade tiles, trash button | 0.24 each |
| T_Meta_HeaderPlate | 640 x 119 | title plates (screen titles, slot numbers, modal and detail headers) | 0.08, 0, 0.08, 0 |
| T_Meta_ButtonDelete | 640 x 126 | "Delete save data" plate, red ends as on the validated modal | 0.13, 0, 0.13, 0 |
| T_Meta_Icon_* (12) | 256 x 256 | Luck, MaxHealth, Damage, ReloadSpeed, MiningSpeed, FireRate, PickupRadius, XPGain, CritChance, CritDamage, MoveSpeed, Trash | none |
| T_Meta_Icon_Riftstone | 256 x 256 | Riftstone currency icon, sapphire (owner pick A) | none |

- Frame textures are cut at the size their corners are drawn at: a Box brush on a plain texture takes its corner size from the texture (task-594-03, [[wbp-save-card]]).
- Reused, not redrawn: the cream plate T_Shop_ButtonContinue (Create Save, Upgrade, Refund All, Cancel) and the Duskite icon T_Icon_Ore (Starting Duskite tile).
- Critic (task-594-02): 9 pass, 0 fail (`Art/Source/meta-progression-ui/task-594-02-logo-and-ui-elements.review.json`); notes: the tile frame has teal plates mid-side (fine at near-square sizes), the red ends of the delete plate are a detail on a cream plate, the Reload Speed magazine reads close to a notepad.
- Credits: 54 (9 images of 6).

## Relations
- [[art-audio-index]] — parent index.
- [[color-code]] — colour rows.
- [[main-menu]] — the screens that use the logo.
- [[kessler-voss-logo]] — the company logo, a different mark.
- [[task-594-meta-progression-look]] — the task that made them.
