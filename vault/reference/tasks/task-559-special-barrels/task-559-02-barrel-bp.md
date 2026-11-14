---
id: task-559-02-barrel-bp
description: "Bp: Special barrel variant of the barrel asset with band and beacon"
parent: task-559-special-barrels
kind: task
status: done
---
# Secondary objective type: special barrels to find and destroy: bp

- goal: Special barrel variant of the barrel asset with band and beacon
- agent: bp
- depends_on: task-559-01-preview
- inputs: barrel-asset (vault/reference/tech/pipelines/barrel-asset.md)
- expected_output: see done_when
- done_when: A4 holds in a -game run; Blueprint doc node updated.
- editor_state: decided by the Executor
- token_ceiling: open
- model: opus
- tokens: included in the executor run of task-559
- usage: included in the executor run of task-559
- runs: 1
- milestone: M2
- started: 2026-11-14T21:14:31Z
- waiting_for: none
- result: 02c79864, 2 mast commit after this line's predecessor. SM_SpecialBarrelMarker (Tools/art/blender/special_barrel_marker.py, in SM_Barrel space): blue-white-blue band on the upper body (clear of the warning sign) and the white beacon on a short mast (owner 2026-11-14 'B : mât': light top about 165 uu, above the 153 uu rock top); MI_SpecialBarrel_BandBlue/BandWhite/Housing (M_ArmoredCrate instances) + shared MI_ObjectiveBeacon; BP_ArenaGrid SpecialBarrelMarkerMesh; made headless by Tools/unreal/setup_special_barrel.py, read back. No barrel Blueprint: barrels are grid cells, the grid draws the marker as a component. A4 seen in -game: band and beacon (Saved/Captures/t559_02/cA_zoom.png, steep camera); at the game camera the beacon blinks above wall notches and rock pits (Saved/Captures/t559_02c/mast_zooms.png). First game-camera check (t559_02b) showed buried barrels invisible: owner chose the mast. Doc: bp-arena-grid, barrel-asset (05). Budget ALERT expected: standard 90 turns passed (new mesh, materials, placement code, tests, 4 -game runs, one owner question).

## Relations
- [[task-559-special-barrels]] — parent global task.
