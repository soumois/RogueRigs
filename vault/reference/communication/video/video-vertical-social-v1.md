---
id: video-vertical-social-v1
description: "Vertical 9:16 Instagram and TikTok clip v1 (25.8 s): shot list with run timestamps, reframing, safe zone, captions, music, end card, render method."
parent: video-index
kind: note
---
# Vertical social clip v1 (Instagram Reels, TikTok)

Made in [[task-574-vertical-social-video]]. The owner gave his go on 2026-11-21 to the first cut, with no corrections. Final file `C:/Users/soumo/Videos/RogueRigs_vertical_v1.mp4` (not committed): 1080 x 1920, H.264 30 fps, AAC 48 kHz 192k, 25.83 s, peak -3.7 dBFS. It is a separate edit, not a crop of [[video-itchio-trailer-v2]]: the hook comes first, there is no title card and no level-end screen.

## Source
Same run as the trailer, `C:/Users/soumo/Videos/2026-11-20 20-07-52.mp4`. Every gameplay frame comes from it, with the HUD kept as recorded.

## Shot list (clip time, run time, length)
0.00 run 5:42.0, 2.8 s, hook: rock blast and robots · 2.77 1:42.5, 2.3 s, SHOOT · 5.07 1:51.3, 1.4 s, barrel blast · 6.47 6:42.7, 1.4 s, upgrade cards · 7.83 7:04.0, 2.8 s, UPGRADE, turrets firing · 10.60 3:02.5, 1.9 s, console hack · 12.47 9:09.0, 1.8 s, corridor · 14.30 9:23.5, 1.9 s, explosion · 16.17 7:45.5, 2.8 s, ESCAPE, shuttle countdown · 18.93 7:56.0, 2.8 s, shuttle lands · 21.70 end card, 4.1 s.
Cuts fall on the music beat grid (0.4615 s, about 130 BPM). Each shot is 3 to 6 beats long; the end card is 9 beats.

## Reframing and safe zone
- Gameplay: a centre 608 x 1080 crop of the 1920 x 1080 frame, scaled to 1080 x 1920. There are no bars. The camera follows the miner, so the miner stays in frame on every gameplay shot.
- The card shot is centred at x 425 so the full Turret launcher card is in frame. It has no caption, so no caption sits on card text.
- Captions are left-aligned from x 80, with the word at y 370 (530 for ESCAPE, below the shuttle timer). They stay clear of the top bar, the bottom 20 percent and the right quarter.

## Texts
"ONE MINER." / "The company sends its robots." (hook, from the first frame); "SHOOT." / "Your rig fires on its own."; "UPGRADE." / "Pick a card. Build your run."; "ESCAPE." / "Reach the shuttle before it leaves." The word is white Impact 160 px. The line under it is cyan `#4FD6F2` Bahnschrift 66 px on two lines, over a dark box at 55 percent opacity. All five texts passed style-guide.

## Sound
`Art/Source/audio/SW_MusicInGame.mp3`, starting at 25.0 s (a downbeat at the start of the louder section). There is no run audio. Fade-in 0.02 s, fade-out 1.5 s, loudnorm I -14 TP -2.

## End card
The key art of [[art-prompts-itch-trailer-endcard]], cropped to 529 x 941 from x 880 (miner, turret, robots) with a slow zoom. "ROGUE RIGS" (Impact 190 px) and "PLAY NOW ON ITCH.IO" (cyan) sit centred in the sky at y 270 and 490. It fades in over 0.3 s and fades to black over 0.8 s.

## Render method
ffmpeg, one clip per shot: `-ss <run time>`, then crop, a lanczos scale and drawtext, encoded with libx264 CRF 17. Cut frames are rounded on the beat grid with no drift. The clips are joined with the concat demuxer, then the music is muxed as AAC with `+faststart`. The render script was temporary (`Saved/Scratch/vertical-v1/render.js`).

## Open
- In-game dialogue subtitles are clipped at both frame edges from 16.2 to 21.7 s. The owner kept them as they are.
- The music is a Suno placeholder. The owner must confirm its licence before publication.

## Relations
- [[video-index]]: parent.
- [[task-574-vertical-social-video]]: the task that made it.
- [[video-itchio-trailer-v2]]: the 16:9 trailer cut from the same run.
- [[art-prompts-itch-trailer-endcard]]: the end-card key art.
