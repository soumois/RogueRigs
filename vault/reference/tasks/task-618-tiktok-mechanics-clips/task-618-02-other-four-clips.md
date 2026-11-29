---
id: task-618-02-other-four-clips
description: "Capture: record the bonus chest, tunnel, extraction and weapon card clips with the pipeline of the slice"
parent: task-618-tiktok-mechanics-clips
kind: task
status: done
---
# Five vertical TikTok clips of current mechanics: capture

- goal: record the bonus chest, tunnel, extraction and weapon card clips with the pipeline of the slice
- agent: capture
- depends_on: task-618-01-console-clip-slice
- inputs: objective-bonus-chest (vault/reference/gdd/run/objective-bonus-chest.md), drone (vault/reference/gdd/player/drone.md), extraction (vault/reference/gdd/run/extraction.md), xp-level-up (vault/reference/gdd/run/xp-level-up.md), Art/Source/marketing-captures/
- expected_output: see done_when
- done_when: four more final MP4 files in Art/Source/marketing-captures/, each meeting A2, A3, A9, A10, checked on a contact sheet per file: C4 chest hacked then opening with its reward (A5); C5 drone cutting rock and the miner advancing into a passage several cells long (A6); C6 shuttle landing or countdown, miner boarding, level end (A7); C7 cards arriving and flipping, a new weapon card picked, its icon flying to a free slot, the new weapon firing (A8); committed; contact sheets reported to the owner as markdown links to absolute paths.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-618
- usage: included in the executor run of task-618
- runs: 6
- milestone: M2
- started: 2026-11-29T00:19:46Z
- waiting_for: none
- result: Four MP4 in Art/Source/marketing-captures/ (1080x1920 H.264 High yuv420p 30 fps +faststart, AAC music SW_MusicInGame.mp3 from 25 s): bonus-chest-hack.mp4 13.00 s (C4 seen: hack disc, lid opens with ore burst, cards arrive and flip); rock-tunnel.mp4 9.00 s, centre 608 crop (C5 seen: drone cuts the slab, miner walks through a passage several cells long); shuttle-extraction.mp4 8.67 s (C6 seen: shuttle descends with countdown, miner walks in and boards, LEVEL 1 CLEARED); weapon-card.mp4 9.07 s (C7 seen: cards deal and flip, Grenade new-weapon card clicked through rr.Debug.CursorOn/Click, icon flies to slot 2, grenades blast robots). All under 6.2 MB, no debug element on the sheets. 6 game launches (over the 5 of capture_rules): the first tunnel attempt found no rock (fixed with rr.Audio.TouchRock) and rr.Cheat.ChooseUpgrade skips the icon flight (fixed with a real card click).

## Relations
- [[task-618-tiktok-mechanics-clips]] — parent global task.
