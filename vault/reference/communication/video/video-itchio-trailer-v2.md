---
id: video-itchio-trailer-v2
description: "itch.io trailer v2 (16:9, 53.8 s): sources, shot list with run timestamps, captions, music, end card, ffmpeg render method. Open to redo or extend it."
parent: video-index
kind: note
---
# itch.io trailer v2

Made in [[task-573-itchio-trailer-v2]], owner go 2026-11-20 on the first cut without corrections. Final file `C:/Users/soumo/Videos/RogueRigs_itchio_trailer_v2.mp4` (not committed): 1920 x 1080, H.264 30 fps, AAC 48 kHz 192k, 53.8 s, peak -1.9 dBFS.

## Sources
- Run: `C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4` (586 s, 1080p30). Every gameplay frame comes from it; HUD kept as recorded.
- Example: the v1 trailer `RogueRigs_itchio_trailer.mp4` (2026-11-14, 51 s, left untouched): hook, title card, captioned sections, level-end screen, end card; hard cuts every 2 to 4 s.

## Shot list (trailer time, run time, length)
0.0 run 5:51.0 3 s hook, horde and explosion · 3.0 title card 3.5 s · 6.5 run 1:42.5 3.5 s SHOOT · 10.0 1:51.3 2 s barrel blast · 12.0 6:41.0 2.7 s UPGRADE, card choice · 14.7 7:04.0 2.8 s turrets · 17.5 8:09.5 2 s Spare Parts shop · 19.5 8:51.5 2.5 s digging · 22.0 3:02.5 3 s console hack · 25.0 5:47.5 3.5 s SURVIVE · 28.5 6:52.0 2.5 s crowd in the zone · 31.0 9:09.0 3 s corridor · 34.0 9:23.5 2 s explosion · 36.0 7:41.0 3.5 s ESCAPE · 39.5 7:52.0 3 s fight to the shuttle · 42.5 7:56.0 2.8 s shuttle lands · 45.3 8:01.0 2.5 s LEVEL 1 CLEARED · 47.8 end card 6 s.
Avoided in the run: menus and loading (0:00-0:10, 3:18-3:25), pause screen (8:48-8:50.5), death (9:30-9:40), card fade-outs.

## Texts
- Title card: "ROGUE RIGS" / "A top-down roguelite auto-shooter" on `Art/Source/main-menu-background/20261027-173523-main-menu-background-1.png`, slow zoom.
- Captions, about 2 s with 0.2 s fades: "SHOOT." / "Your rig fires on its own. You move."; "UPGRADE." / "Pick a card. Build your run."; "SURVIVE." / "The company sends its robots." (style-guide L1 correction of "a crowd"); "ESCAPE." / "Reach the shuttle before it leaves." (kept by the owner).
- Style as v1: word in white Impact 170 px, dark outline and shadow, at x 110 y 380; line in cyan `#4FD6F2` Bahnschrift 50 px at y 565.

## Sound
`Art/Source/audio/SW_MusicInGame.mp3` from 0 s, the track of v1 (found by cross-correlation, 0.98-0.99). No run audio: it holds the same music at another offset. Fade-in 0.3 s, fade-out 2.5 s, loudnorm I -14 TP -2.

## End card
`Art/Source/itch-trailer-endcard/20261114-003551-itch-trailer-endcard-1.png`, "ROGUE RIGS" (Impact 205 px, x 100 y 120) and "PLAY NOW ON ITCH.IO" (cyan Bahnschrift 72 px), 0.4 s fade-in, 6 s, 1 s fade to black.

## Render method
ffmpeg, one clip per shot: `-ss <run time>` before the input, `-frames:v <n>`, drawtext, libx264 CRF 17 yuv420p 30 fps; stills through zoompan on a 3840 px upscale. Clips joined with the concat demuxer (`-c copy`), music muxed and encoded AAC, `+faststart`.

## Open
- Music: Suno placeholder, licence to confirm by the owner before publication.
- The UPGRADE caption sits over the left card text.

## Relations
- [[video-index]] — parent.
- [[task-573-itchio-trailer-v2]] — the task that made it.
- [[art-prompts-itch-trailer-endcard]] — the end-card key art.
- [[task-574-vertical-social-video]] — the task of the vertical clip cut from the same run.
- [[video-vertical-social-v1]] — the 9:16 social clip from the same run.
