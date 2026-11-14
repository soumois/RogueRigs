---
id: bp-armored-crate
description: "BP_ArmoredCrate and the crate materials: M_ArmoredCrate, its four instances and the blinking white objective beacon; open to change the crate look."
parent: blueprints-world-index
kind: doc
---
# BP_ArmoredCrate

- asset_path: /Game/RogueRigs/Blueprints/Objectives/BP_ArmoredCrate
- parent_class: ARRArmoredCrate (/Script/RogueRigs.RRArmoredCrate, task-557-03, [[sys-objectives-secondary]])
- purpose: the display of one armored crate; spawned by the grid at each crate centre (BP_ArenaGrid `ArmoredCrateClass`, [[bp-arena-grid]]), hidden and destroyed when an explosion opens the crate.
- components: inherited from C++ only: Root, Body (SM_ArmoredCrate, no collision, no light shadow), Shadow (blob shadow, 134 uu). No component added, no override.
- exposed_defaults: DestroyDelay 2 (C++ default).
- events: none (Open keeps its native implementation).
- logic_in_bp: none.
- assets (/Game/RogueRigs/Art/ArmoredCrate/, task-557-05): the mesh slot materials are set on SM_ArmoredCrate itself ([[armored-crate-asset]]): steel = MI_ArmoredCrate_Steel, band = MI_ArmoredCrate_Band, seam = MI_ArmoredCrate_Seam, beacon = MI_ObjectiveBeacon.
  - M_ArmoredCrate (opaque, made through MCP MaterialTools): parameters BaseColor, Metallic, Roughness, EmissiveColor, EmissiveStrength, BlinkRate (Hz, 0 = steady), BlinkMin; Emissive = EmissiveColor x EmissiveStrength x lerp(1, BlinkMin, round(frac(Time x BlinkRate))): full for the first half of each period, BlinkMin for the second.
  - MI_ArmoredCrate_Steel: BaseColor linear 0.055 / 0.058 / 0.068, Metallic 0, Roughness 0.6. MI_ArmoredCrate_Band: 0.12 / 0.125 / 0.14, Metallic 0.1, Roughness 0.5. MI_ArmoredCrate_Seam: BaseColor 0.33 / 0.05 / 1, EmissiveColor 0.6 / 0.15 / 1 (Duskite violet) x 6, steady.
  - MI_ObjectiveBeacon (the white beacon common to secondary objective items, reuse it on the next item types): BaseColor 0.05 grey, EmissiveColor white x 12, BlinkRate 1.25 Hz, BlinkMin 0 (on 0.4 s, off 0.4 s).
- tuning history: first values (steel 0.027, band 0.068, metallic 0.3 / 0.4, beacon BlinkMin 0.08 on a white base) read near black and the beacon never looked off in -game (Saved/Captures/t557_beacon); lightened and off phase darkened (Saved/Captures/t557_beacon2).
- owner_agent: agent-bp
- verified: task-557-05: compiled, saved; BP_ArenaGrid ArmoredCrateClass read back; -game L_ArenaM1 1920 x 1080, rr.Crate.Goto 3: gunmetal crate with violet seams and white beacon, six frames 0.21 s apart show the beacon off, on, on, off, off, on (Saved/Captures/t557_beacon2/beacon.png); opening seen in Saved/Captures/t557_crate2.

## Relations
- [[blueprints-world-index]] — parent index.
- [[sys-objectives-secondary]] — the C++ crate actor and rules.
- [[bp-arena-grid]] — spawns it through ArmoredCrateClass.
- [[armored-crate-asset]] — the mesh and its slots.
