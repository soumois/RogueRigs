// Rogue Rigs - save slots (ore-economy Meta-progression, main-menu gdd, task-593-01): 3 slots per Windows user, create, load,
// delete, list, and the save moments (creation, upgrade, run start, run end, quit).

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "RRSaveSubsystem.generated.h"

class URRSaveSlotData;

/** What a saves screen card shows of one slot (main-menu gdd: Last Save, Play Time, Runs Started; empty = Create Save). */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRSaveSlotSummary
{
	GENERATED_BODY()

	/** Slot number, 1-based (1 to URRSaveSubsystem::GetSlotCount). */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	int32 SlotIndex = 0;

	/** True when the slot holds a readable save. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	bool bUsed = false;

	/** True when the slot has a file that cannot be read (damaged or cut): never loaded nor overwritten, only deleted. Neither bUsed
	 * nor bUnreadable = the slot is empty, the card shows Create Save. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	bool bUnreadable = false;

	/** Local date and time of the last write. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	FDateTime LastSaveAt;

	/** Seconds played with the slot loaded. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	double PlayTimeSeconds = 0.0;

	/** New Run and Retry presses with the slot loaded. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	int32 RunsStarted = 0;

	/** Aurelite balance of the slot. */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	int32 AureliteBalance = 0;

	/** LastSaveAt as dd-mm-yyyy HH:MM:SS (empty when unused). */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	FText LastSaveText;

	/** PlayTimeSeconds as h:mm (empty when unused). */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	FText PlayTimeText;

	/** RunsStarted as a number (empty when unused). */
	UPROPERTY(BlueprintReadOnly, Category = "Save")
	FText RunsStartedText;
};

/** Broadcast after a slot file changed (created, written, deleted) or the loaded slot changed: the slot number. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRROnSaveSlotChangedSignature, int32, SlotIndex);

/**
 * Save slots of the meta-progression. One file per slot under the user's local app data (FPlatformProcess::UserSettingsDir,
 * folder RogueRigs/SaveSlots, file Slot<N>.sav): per Windows user, outside the repository, in the editor, -game and the packaged
 * game alike. Lives on the game instance, so the loaded slot survives every map travel.
 *
 * At most one slot is loaded (the active slot, chosen on the saves screen; also -RRSaveSlot=N on the command line or rr.Save.Load).
 * Play time counts real seconds while a slot is loaded and is folded in at each write. Writes (WriteActiveSlot) happen at slot
 * creation, each upgrade bought or refunded (meta upgrades, task-593-02), each run start (NotifyRunStarted: New Run and Retry,
 * runs started + 1), each run end (RecordRunEnd, once per run) and when the game quits (Deinitialize). Without a loaded slot
 * (editor and PIE start a run directly) every one of these is a no-op.
 */
UCLASS()
class ROGUERIGS_API URRSaveSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Reads -RRSaveSlot=N (loads slot N, creating it when empty) and -RRSaveDir=<path> (folder override, tests and captures). */
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Quit: writes the loaded slot (play time and last save). */
	virtual void Deinitialize() override;

	/** The save subsystem of WorldContext's game instance; null without one (bare test worlds). */
	static URRSaveSubsystem* Get(const UObject* WorldContext);

	/** Number of slots (3). */
	UFUNCTION(BlueprintPure, Category = "Save")
	static int32 GetSlotCount() { return 3; }

	/** True when SlotIndex (1-based) is a valid slot number. */
	static bool IsValidSlotIndex(int32 SlotIndex) { return SlotIndex >= 1 && SlotIndex <= GetSlotCount(); }

	/** Card data of SlotIndex read from disk (the loaded slot from memory, play time included); bUnreadable for a damaged file. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	FRRSaveSlotSummary GetSlotSummary(int32 SlotIndex) const;

	/** GetSlotSummary of every slot, 1 to GetSlotCount. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	TArray<FRRSaveSlotSummary> ListSlots() const;

	/** True when SlotIndex has a save file, readable or not. */
	UFUNCTION(BlueprintPure, Category = "Save")
	bool IsSlotUsed(int32 SlotIndex) const;

	/** Creates a fresh save in the empty SlotIndex, writes it and loads it. False when the slot is used or invalid, or the write failed. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool CreateSlot(int32 SlotIndex);

	/** Loads the used SlotIndex as the active slot (the previous active slot is written first). False when empty, invalid or unreadable. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadSlot(int32 SlotIndex);

	/** Loads SlotIndex, or creates it when empty (saves screen card or Create Save). */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadOrCreateSlot(int32 SlotIndex);

	/** Deletes the file of SlotIndex (the slot becomes empty); unloads it first when it is the active slot. False when invalid or the delete failed. */
	UFUNCTION(BlueprintCallable, Category = "Save")
	bool DeleteSlot(int32 SlotIndex);

	/** Writes the active slot (play time folded in, last save = now), then unloads it; no-op without one. */
	void UnloadActiveSlot();

	/** True while a slot is loaded. */
	UFUNCTION(BlueprintPure, Category = "Save")
	bool HasActiveSlot() const { return ActiveSlot != nullptr; }

	/** Loaded slot number, 0 when none. */
	UFUNCTION(BlueprintPure, Category = "Save")
	int32 GetActiveSlotIndex() const { return ActiveSlot ? ActiveSlotIndex : 0; }

	/** Data of the loaded slot (null when none). Change it, then WriteActiveSlot. */
	URRSaveSlotData* GetActiveSlotData() const { return ActiveSlot; }

	/** Writes the loaded slot to disk: play time folded in, last save = now. Reason is logged. False without a slot or on a write error. */
	bool WriteActiveSlot(const TCHAR* Reason);

	/** New Run or Retry (URRRunTransitionSubsystem::StartNewRun): runs started + 1, run end not yet recorded, slot written. */
	void NotifyRunStarted();

	/**
	 * Run end (run lost on death or missed shuttle, run won screen, pause Exit): recorded once per run. Adds AureliteCredit to the
	 * balance and writes the slot. Returns false (nothing done) when the end of this run was already recorded or no slot is loaded.
	 */
	bool RecordRunEnd(bool bRunWon, int32 AureliteCredit, const TCHAR* Reason);

	/** True once RecordRunEnd ran for the current run (reset by NotifyRunStarted and by a direct run start). */
	bool IsRunEndRecorded() const { return bRunEndRecorded; }

	/** Run started without New Run (map played directly): the next run end is recorded, runs started unchanged. */
	void NotifyDirectRunStarted() { bRunEndRecorded = false; }

	/** Play time of the loaded slot, unsaved seconds included (0 without a slot). */
	UFUNCTION(BlueprintPure, Category = "Save")
	double GetActivePlayTimeSeconds() const;

	/** Folder holding the slot files (override, or <UserSettingsDir>/RogueRigs/SaveSlots). */
	FString GetSaveDirectory() const;

	/** File of SlotIndex in GetSaveDirectory. */
	FString GetSlotFilePath(int32 SlotIndex) const;

	/** Replaces the save folder (tests, -RRSaveDir); empty = default. Unloads nothing. */
	void SetSaveDirectoryOverride(const FString& Directory) { SaveDirectoryOverride = Directory; }

	/** dd-mm-yyyy HH:MM:SS of DateTime (saves screen card). */
	static FText FormatLastSave(const FDateTime& DateTime);

	/** h:mm of Seconds (saves screen card). */
	static FText FormatPlayTime(double Seconds);

	/** See FRROnSaveSlotChangedSignature. */
	UPROPERTY(BlueprintAssignable, Category = "Save")
	FRROnSaveSlotChangedSignature OnSlotChanged;

protected:
	/** Reads and deserializes the file of SlotIndex; null when missing or unreadable (DeserializeSlot). */
	URRSaveSlotData* ReadSlotFile(int32 SlotIndex) const;

	/**
	 * Slot data of the bytes of a slot file (format of UGameplayStatics::SaveGameToMemory); null unless the whole file reads without an
	 * error up to its last byte. UGameplayStatics::LoadGameFromMemory cannot be used: it crashes the game on random bytes and
	 * returns a half filled object for a file cut short.
	 */
	static URRSaveSlotData* DeserializeSlot(const TArray<uint8>& Bytes);

	/** Serializes Data to the file of SlotIndex (temporary file, then move). */
	bool WriteSlotFile(int32 SlotIndex, URRSaveSlotData* Data) const;

	/** Adds the real seconds since the last fold to the active slot play time. */
	void FoldPlayTime();

	/** Summary of Data in SlotIndex (Data may be null: unused). */
	static FRRSaveSlotSummary MakeSummary(int32 SlotIndex, const URRSaveSlotData* Data, double ExtraPlaySeconds);

	/** Loaded slot data (null when none). */
	UPROPERTY()
	TObjectPtr<URRSaveSlotData> ActiveSlot;

	/** Loaded slot number (valid while ActiveSlot is set). */
	int32 ActiveSlotIndex = 0;

	/** FPlatformTime::Seconds of the last play time fold. */
	double PlayTimeFoldSeconds = 0.0;

	/** True once the end of the current run was recorded. */
	bool bRunEndRecorded = false;

	/** Folder override (tests, -RRSaveDir); empty = default folder. */
	FString SaveDirectoryOverride;
};
