---
id: video-tiktok-mechanics-v1
description: "Five raw 9:16 TikTok clips, one per mechanic (console hack, bonus chest, tunnel, extraction, weapon card): files, length, source run, music, render method. Not published."
parent: video-index
kind: note
---
# TikTok mechanic clips v1

Made in [[task-618-tiktok-mechanics-clips]] on 2026-11-29 from the current master build (no v0.4.0 tag exists, owner Q6). Raw clips: no caption, logo or end card (owner Q2); captions are added when posting. Posting stays with the main session: the five clips are scheduled on TikTok for 2026-12-01 to 2026-12-09, see [[tiktok-studio-publishing]].

## Files (`Art/Source/marketing-captures/`, keep)
| File | Mechanic | Length | Source run |
|---|---|---|---|
| `console-hack-horde.mp4` | drone hacks the command console while a chaser horde rushes the miner, hack completes | 9.83 s | `t618_console2`, frames 6-300 |
| `bonus-chest-hack.mp4` | drone hacks the bonus chest, lid opens with its ore burst, the upgrade cards arrive and flip | 13.00 s | `t618_chest`, frames 0-389 |
| `rock-tunnel.mp4` | drone cuts through a rock slab in front of the miner, who walks through the passage it leaves | 9.00 s | `t618_tunnel_cards2`, frames 0-269 |
| `shuttle-extraction.mp4` | shuttle lands with its countdown, miner walks in and boards, LEVEL 1 CLEARED | 8.67 s | `t618_ext2`, frames 0-259 |
| `weapon-card.mp4` | level-up cards deal and flip, the Grenade new-weapon card is clicked, its icon flies to slot 2, grenades blast the robots | 9.07 s | `t618_cards3`, frames 8-279 |

Every file: 1080 x 1920, H.264 high yuv420p CRF 18, 30 fps, `+faststart`, AAC 48 kHz 192k, 2.6 to 6.2 MB (cap 20 MB, plain git, no LFS).

## Music
Every clip uses `Art/Source/audio/SW_MusicInGame.mp3` from 25.0 s (the downbeat of the louder section, as in [[video-vertical-social-v1]]), trimmed to the clip, fade-in 0.05 s, fade-out 1.2 s, loudnorm I -14 TP -2 (owner update 2026-11-29: "N'oublie pas que tu as les musiques dans le projet aussi"). The track is a Suno placeholder whose licence the owner must confirm before publication ([[video-vertical-social-v1]] Open).

## Source runs
Each clip is one `-game` run of `L_ArenaM1` at 1920 x 1080, `scalability 3`, through `Tools/capture/capture.js` with `--extra "-benchmark -fps=30"`: a fixed 1/30 s step, so `rr.Debug.Shots <0> <N> 0.001 <prefix> 1` writes one PNG with the HUD per game frame and the clip plays at real speed. Moments reached with existing debug commands, nothing visible on screen (owner Q3): `rr.Cheat.Invulnerable 1` everywhere; console: `rr.Cheat.SkipToConsole`, `rr.Debug.Objective Console`, three `rr.Debug.SpawnNear chaser 1000`; chest: `SkipToConsole`, `CompleteHack`, `rr.Cheat.AlertSpeed 20` for 3 s, `rr.Debug.Objective Chest 300`; extraction: `rr.Cheat.SkipToExtraction`, `rr.Debug.Objective Shuttle 1100`, `rr.Debug.Move 80 8`; tunnel: `rr.Audio.TouchRock`, `rr.Debug.Move rock 9`; weapon card: `rr.Cheat.GrantXP 80` (level 5, a weapon level: new-weapon cards in the first slots), `rr.Cheat.ChooseUpgrade 0` for levels 2 to 4, then `rr.Debug.CursorOn CardButton0` and `rr.Debug.Click` (the cheat pick skips the icon flight), `rr.Debug.AimCursor 0.5 0.33`, `rr.Debug.SpawnNear chaser 800 0 12`. Frames and run logs stayed in `Saved/Captures/t618_*` (temporary).

## Render method
ffmpeg from the PNG sequence (temporary script `Saved/Scratch/task-618/render.js`). Framing per owner Q1: the hack zones, the horde, the shuttle and the card screen are wider than a centre 608 px crop, so every clip except the tunnel shows the whole 16:9 frame scaled to 1080 wide, centred over a blurred (boxblur 40) and darkened copy of the same frame enlarged to fill 1080 x 1920. `rock-tunnel.mp4` is a centre 608 x 1080 crop scaled to 1080 x 1920 (the camera follows the miner, the cut stays in frame), as in [[video-vertical-social-v1]]. Encoding: libx264 preset slow. The silent masters stay in `Saved/Scratch/task-618/masters/` (temporary); the music is muxed in a second pass.

## Relations
- [[video-index]]: parent.
- [[task-618-tiktok-mechanics-clips]]: the task that made them.
- [[video-vertical-social-v1]]: earlier 9:16 clip, reference for format and music start.
