---
id: bp-black-box
description: "BP_BlackBox: black box pod display (owner Meshy mesh, drawn x2), white beacon, magenta slot blink, hit flash and health bar. Open for its look."
parent: blueprints-world-index
kind: doc
---
# BP_BlackBox

- asset_path: /Game/RogueRigs/Blueprints/Objectives/BP_BlackBox
- parent_class: ARRBlackBox (/Script/RogueRigs.RRBlackBox, [[sys-objectives-black-boxes]])
- purpose: the display of one black box, a crashed Rig recorder pod on open floor, drawn x2 over 4 x 4 cells since task-590 (owner Q4 2026-11-22, provisional); spawned by the grid at each black box centre (BP_ArenaGrid `BlackBoxClass`, [[bp-arena-grid]]); flashes and shows its health bar on hits, hidden and destroyed when it breaks.
- components: inherited from C++ only: Root, Body (SM_BlackBoxPod since task-577-05, C++ default, scaled by BodyScale at BeginPlay, no collision, no light shadow), HealthBar (screen-space widget component, URRWorldHealthBarWidget, hidden until the first hit, 175 cm up). No component added, no override.
- exposed_defaults: C++ defaults: DestroyDelay 2, FlashSeconds 0.06, FlashColor white, FlashStrength 1.5, FlashColorParameter EmissiveColor, FlashStrengthParameter EmissiveStrength, BodyScale 2 (task-590: pod 260 x 242 x 142 cm; kept at the grid BlackBoxCells / 2, [[bp-arena-grid]]), HealthBarHeight 175 (was 105), HealthBarSize 72 x 10.
- events: none (NotifyDamaged and Break keep their native implementation).
- logic_in_bp: none.
- assets (/Game/RogueRigs/Art/BlackBox/, task-577-04, [[black-box-mesh]]): slots set on SM_BlackBoxPod: body = M_BlackBoxPod (Meshy texture, emissive EmissiveColor x EmissiveStrength, black x 0 at rest), lamp = MI_ObjectiveBeacon (shared white beacon, 1.25 Hz; lenses and cap of the top lamp), chip = MI_BlackBoxPod_Chip (M_ArmoredCrate instance, magenta (1, 0.03, 0.62) x 6, beacon blink; the two data slots). Lamp white and slot magenta: main session defaults while the owner was away, provisional. The task-558 wreck (SM_BlackBoxWreck and MI_BlackBox_*) is no longer used ([[black-box-wreck-asset]]).
- made_by: `Tools/art/blender/black_box_meshy.py` then `Tools/unreal/import_black_box_pod.py` (headless, `ue.js py`, rerunnable, read-back lines `BLACKBOXPOD`).
- owner_agent: agent-bp
- verified: task-577-05/06, -game L_ArenaM1 1920 x 1080 with `-RRSecondaryObjective=2`: pod seen on open floor, white beacon blinking on top and magenta slot blinking (Saved/Captures/t577_05e/zoom.png), white hit flash, red health bar, numbers, teal pieces, chip, BLACK BOXES 1/3 (Saved/Captures/t577_06/owner_sheet.png); task-590-02, same launch setup at 1600 x 900: pod twice its task-577 size on open floor, health bar above its new top after a hit (Saved/Captures/t590_02/compare.png).

## Relations
- [[blueprints-world-index]] — parent index.
- [[sys-objectives-black-boxes]] — the C++ black box actor and rules.
- [[bp-arena-grid]] — spawns it through BlackBoxClass.
- [[black-box-mesh]] — the pod mesh and its slots.
- [[black-box-wreck-asset]] — the previous wreck.
- [[bp-armored-crate]] — M_ArmoredCrate and the shared beacon instance.
