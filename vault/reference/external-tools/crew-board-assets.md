---
id: crew-board-assets
description: "Crew board mascots and palette: one pixel-art icon per agent, how it was generated and converted, how to add one. Open to change an icon."
parent: external-tools-index
kind: doc
---
# Crew board: mascots and palette

- responsibility: give each agent type an icon and a colour on the board.
- main_files: `Art/Source/crew-icons/` (prompts, run logs, chosen sheets, 96 px icons), `Tools/art/crew_icons_cut.js`, `Tools/art/crew_icon_one.js`; in the mod's own repository (see [[crew-board]]), `scripts/build_icons.js` and `hooks/icons.ts` (the built-in icons, generated, do not edit).
- entry_points: `node C:/Workspace/crew-board/scripts/build_icons.js Art/Source/crew-icons/icons 32` rewrites `icons.ts`.
- data: eleven mascots with a colour each: cpp blue, bp green, art pink, 3d violet, level-design lime, text gold, style-guide orange, planner cyan, executor yellow, doc coral, claude grey; plus `capture` teal, a camera drawn by code (`Tools/art/crew_icon_capture.js` writes `icons/capture.png`, no image generation), to replace by a mascot when one is prompted. `relay` (main session) has a colour and no icon of its own: it shows the claude mascot.
- depends_on: the art agent and `Tools/art/kie_image.js` (GPT Image 2).
- implements: none.
- gotchas: the pane draws pictures as SVG only (the image element is terminal-only), so each icon is converted to 32x32 coloured rectangles, about 10 KB each; keep a page of cards under a few hundred KB.

## Generation
One sheet of ten mascots (prompt `01-sheet.txt`, owner screenshot as style reference), then one run for `doc` (`02-doc.txt`, the sheet as reference). Flat `#15171c` background, same body and pixel scale. The sheet is cut by `crew_icons_cut.js`, a single image by `crew_icon_one.js`, both nearest-neighbour to 96x96 with the background exactly `#15171c`.

## Add an agent
Prompt a new mascot with the same body, cut it to `icons/<agent>.png`, copy it to `vault/.crew-board/icons/<agent>.png` and give its colour in `vault/.crew-board/agents.json`: `{ "<agent>": { "color": "#38BDF8", "glyph": "⚙" } }`. The name is the exact `agent` of the task nodes. Nothing to build; these files win over the mod's built-in icons, which every project shares.

## Palette
Dark navy plates, slate edges, yellow frame; status colours: to do grey, in progress yellow, wait violet, done green, cancel red; tokens and units orange. It started from the game colours of [[color-code]].

## Relations
- [[external-tools-index]] — parent index.
- [[crew-board]] — the mod that draws them.
- [[agent-art]] — the agent that generates the images.
- [[color-code]] — the game colours the palette started from.
