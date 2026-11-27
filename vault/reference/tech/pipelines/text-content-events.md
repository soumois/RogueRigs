---
id: text-content-events
description: "Closed lists of bark trigger ids, alert event ids and weapon lore ids, each mapped to its C++ source. Open before writing barks or alerts."
parent: text-content-schema
kind: doc
---
# Text content events

Only these ids are valid; an id not listed fails. Each maps to an event that already exists ([[sys-hud]], [[sys-hud-pressure]], [[sys-objectives]]); adding an id needs the event first.

## Bark triggers (`trigger` in barks.json)
| id | source event |
|---|---|
| `level_up` | `URRHUDWidget::OnLevelUp` |
| `upgrade_offer` | `URRHUDWidget::OnUpgradeOfferShown` (also after a reroll) |
| `player_damaged` | `URRHUDWidget::OnPlayerDamaged` |
| `horde_incoming` | `URRHUDWidget::OnHordeIncoming` |
| `console_dropped` | `URRRunFlowSubsystem::OnConsoleDropped` |
| `console_hack_started` | `ARRConsole::OnHackStateChanged` to Hacking (again on each re-entry) |
| `console_hacked` | `ARRConsole::OnHackStateChanged` to Complete |
| `bonus_chest_dropped` | `URRRunFlowSubsystem::OnBonusChestDropped` |
| `bonus_chest_opened` | `ARRBonusChest::OnRewardGranted` |
| `extraction_ready` | `URRRunFlowSubsystem::OnExtractionReady` |
| `shuttle_landed` | `URRRunFlowSubsystem::OnShuttleLanded` |
| `run_won` | `URRRunFlowSubsystem::OnRunEnded` (true; `ARRShuttle::OnExtracted`) |
| `run_lost` | `URRRunFlowSubsystem::OnRunEnded` (false; `ARRShuttle::OnMissed`) |
| `game_over` | `URRHUDWidget::OnGameOver` (miner death) |

## Alert events (`event` in alerts.json)
The alert-bar subjects of [[sys-hud-pressure]] (`ERRAlertBarEventType`) plus the shuttle countdown.
| id | source event |
|---|---|
| `console_dropped` | `URRRunFlowSubsystem::OnConsoleDropped` (alert-bar `Console`) |
| `bonus_chest_dropped` | `URRRunFlowSubsystem::OnBonusChestDropped` (`BonusChest`) |
| `horde_incoming` | `URRHUDWidget::OnHordeIncoming` (`Horde`) |
| `extraction_ready` | `URRRunFlowSubsystem::OnExtractionReady` (`Extraction`) |
| `shuttle_countdown` | `URRRunFlowSubsystem::OnShuttleCountdown` (every countdown frame; the loader picks one line per countdown start, [[sys-text-content]]) |

## Weapon lore ids (`id` in weapon_texts.json)
The acquirable weapons, offered as new-weapon cards ([[sys-upgrades]]); the starting Burst rifle has none (task-169-03).
| id | source event |
|---|---|
| `wpn_shotgun` | `URRUpgradeComponent::MakeWeaponCard` (Shotgun card `LoreText`) |
| `wpn_turret_launcher` | `URRUpgradeComponent::MakeWeaponCard` (Turret launcher card `LoreText`) |
| `wpn_arc_turret` | `URRUpgradeComponent::MakeWeaponCard` (Arc turret card `LoreText`; task-597-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_carbine` | `URRUpgradeComponent::MakeWeaponCard` (Carbine card `LoreText`; task-599-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_homing_smg` | `URRUpgradeComponent::MakeWeaponCard` (Homing SMG card `LoreText`; task-600-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_flamethrower` | `URRUpgradeComponent::MakeWeaponCard` (Flamethrower card `LoreText`; task-601-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_flame_turret` | `URRUpgradeComponent::MakeWeaponCard` (Flame turret card `LoreText`; task-602-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_grenade_launcher` | `URRUpgradeComponent::MakeWeaponCard` (Grenade launcher card `LoreText`; task-603-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_grenade` | `URRUpgradeComponent::MakeWeaponCard` (Grenade card `LoreText`; task-598-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |
| `wpn_orbit_drones` | `URRUpgradeComponent::MakeWeaponCard` (Escort drones card `LoreText`; task-604-04, also in `FRRTextContentLibrary::GetWeaponTextIds`) |

## Relations
- [[text-content-schema]] — parent: the pipeline contract.
- [[text-content-files]] — the files that use these ids.
- [[sys-objectives]] — run-flow, console, chest and shuttle events.
- [[sys-hud-pressure]] — damage, horde and alert-bar events.
