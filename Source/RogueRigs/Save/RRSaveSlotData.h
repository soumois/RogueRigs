// Rogue Rigs - content of one save slot (ore-economy Meta-progression, task-593): Aurelite balance, meta upgrade levels, runs
// started, play time and last save date.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "RRSaveSlotData.generated.h"

/**
 * One save slot as written to disk by URRSaveSubsystem (one file per slot, per Windows user, outside the repository). Holds the
 * meta-progression state kept between runs; the run state itself (level, cards, Duskite) is never saved.
 */
UCLASS()
class ROGUERIGS_API URRSaveSlotData : public USaveGame
{
	GENERATED_BODY()

public:
	/** Format version of the file; raised when a field changes meaning. */
	UPROPERTY()
	int32 Version = 1;

	/** Aurelite held by the slot, spent on the Upgrades screen. The name is the one written in the save files (the ore was called
	 * Riftstone until 2026-12-23): renaming the property would lose the balance of every existing save. */
	UPROPERTY()
	int32 RiftstoneBalance = 0;

	/** Aurelite spent on upgrades since the last Refund All (what Refund All gives back). Same rule for the name. */
	UPROPERTY()
	int32 RiftstoneSpent = 0;

	/** Level bought of each meta upgrade, keyed by its data table row name; a missing key is level 0. */
	UPROPERTY()
	TMap<FName, int32> UpgradeLevels;

	/** New Run and Retry presses made with this slot loaded. */
	UPROPERTY()
	int32 RunsStarted = 0;

	/** Real seconds spent with this slot loaded (menus and runs), up to the last write. */
	UPROPERTY()
	double PlayTimeSeconds = 0.0;

	/** Local date and time of the slot creation. */
	UPROPERTY()
	FDateTime CreatedAt;

	/** Local date and time of the last write. */
	UPROPERTY()
	FDateTime LastSaveAt;
};
