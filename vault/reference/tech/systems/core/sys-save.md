---
id: sys-save
description: "Save slots as built: URRSaveSubsystem, 3 slot files per Windows user, slot data, save moments, rr.Save commands; open for any save work."
parent: systems-core-index
kind: doc
---
# Save slots

- responsibility: the 3 save slots of the meta-progression ([[ore-economy]] Meta-progression, [[main-menu]]): create, load, delete, list, the loaded (active) slot and its writes. Task-593-01 (7b1de4bb).
- main_classes (`Source/RogueRigs/Save/`):
  - `URRSaveSlotData` (`USaveGame`): `Version` 1, `RiftstoneBalance`, `RiftstoneSpent` (what Refund All gives back; both hold Aurelite, their names are the ones written in the files and must not change), `UpgradeLevels` (`TMap<FName, int32>`, row names of `MetaUpgrades.csv`), `RunsStarted`, `PlayTimeSeconds` (double), `CreatedAt`, `LastSaveAt` (local `FDateTime`).
  - `URRSaveSubsystem` (game instance subsystem) and `FRRSaveSlotSummary` (card data: `bUsed`, `bUnreadable`, values, `LastSaveText` dd-mm-yyyy HH:MM:SS, `PlayTimeText` h:mm, `RunsStartedText`).
  - `RRSaveDebugCommands.cpp` (not shipping): `rr.Save.List`, `rr.Save.Create <n>`, `rr.Save.Load <n>` (creates when empty), `rr.Save.Delete <n>`, `rr.Save.Write`.
- entry_points: `GetSlotSummary`, `ListSlots`, `IsSlotUsed`, `CreateSlot`, `LoadSlot`, `LoadOrCreateSlot`, `DeleteSlot`, `UnloadActiveSlot`, `GetActiveSlotData`, `WriteActiveSlot(Reason)`, `NotifyRunStarted`, `RecordRunEnd(bRunWon, AureliteCredit, Reason)` (once per run), `NotifyDirectRunStarted`, `GetActivePlayTimeSeconds`, `OnSlotChanged`; statics `FormatLastSave`, `FormatPlayTime`.
- data: files `Slot<N>.sav` (`UGameplayStatics::SaveGameToMemory`, written to a `.tmp` then moved) in `<FPlatformProcess::UserSettingsDir>/RogueRigs/SaveSlots` (`%LOCALAPPDATA%`), the same folder in the editor, -game and the packaged game: per Windows user, outside the repository. Command line: `-RRSaveDir=<path>` replaces the folder (tests, captures), `-RRSaveSlot=N` loads or creates slot N at start-up (the menu then opens directly, no title).
- flow (save moments): creation (`CreateSlot`); each purchase or refund ([[sys-meta-upgrades]]); run start = New Run and Retry (`URRRunTransitionSubsystem::StartNewRun` calls `NotifyRunStarted`: runs started + 1); run end, once per run (`URRRunFlowSubsystem::CreditAureliteAtRunEnd` from the run-lost screen, the run-won screen and the pause menu Exit, [[sys-aurelite]]); game quit (`Deinitialize`). Play time = real seconds with a slot loaded (menus, runs, pauses), folded in at each write. Without a loaded slot (editor and PIE start a run directly) every write is a no-op. A run begun without New Run (map played directly) resets the run-end flag in `URRRunSubsystem::BeginRun`.
- unreadable files (2026-12-23): `DeserializeSlot` replaces `UGameplayStatics::LoadGameFromMemory`, which crashed the game on random bytes and returned a half filled save for a cut file. It checks the header, then walks every saved property (`RRSaveFile::CheckProperties`: known name, type, size, end of file) before `Serialize`. A file that fails is `bUnreadable`: shown as such, never loaded nor overwritten (`CreateSlot`, `LoadOrCreateSlot`, `-RRSaveSlot`), only deleted. Limits: a changed figure with a valid shape cannot be told from a good one (no checksum, the format is unchanged). A property removed from `URRSaveSlotData` must stay declared, and a new kind of property needs its case in `CheckValue`, else old or new files read as damaged.
- depends_on: [[sys-run]] (run start and reset), [[sys-objectives-run-flow]] (run ends).
- implements: [[ore-economy]] (Save), [[main-menu]] (saves screen data).
- gotchas:
  - Tests: `RogueRigs.Save.Slots`, `RogueRigs.Save.Unreadable` (random, empty and cut files, every cut length, every byte damaged in turn; temporary folder under `Saved/Automation`, never the user slots), `RogueRigs.Save.HeldKey` (saves screen, held accept key).
  - Closing the game mid-run writes play time and last save but credits no Aurelite (the run end was not recorded).
  - Verified (task-593): -game launches on a scratch folder: create, relaunch with the card kept, delete then relaunch empty; log line `slot N written (<reason>)` at each moment.

## Relations
- [[systems-core-index]] — parent index.
- [[sys-meta-upgrades]] — levels and balance stored in the slot.
- [[sys-aurelite]] — the run end credit.
- [[sys-main-menu]] — the title, saves and modal screens that use it.
- [[task-593-meta-progression-save]] — the task that built it.
