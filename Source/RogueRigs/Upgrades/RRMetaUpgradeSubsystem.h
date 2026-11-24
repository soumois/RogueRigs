// Rogue Rigs - meta upgrades (ore-economy Meta-progression, task-593-02): levels bought with the Riftstone of the save slot,
// Refund All, and the bonuses given to every run.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Upgrades/RRMetaUpgradeRow.h"
#include "RRMetaUpgradeSubsystem.generated.h"

class ARRMiner;
class UTexture2D;
class URRSaveSubsystem;

/** What the Upgrades screen shows of one meta upgrade (tile and detail panel). */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRMetaUpgradeInfo
{
	GENERATED_BODY()

	/** Row name in MetaUpgrades.csv. */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FName Id;

	/** Tile and panel name. */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText DisplayName;

	/** One-line description. */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText Description;

	/** Tile icon (null when none or not loaded). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	TObjectPtr<UTexture2D> Icon;

	/** Level bought. */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	int32 Level = 0;

	/** Highest level (data table). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	int32 MaxLevel = 0;

	/** Cost of the next level (0 at the max level). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	int32 NextCost = 0;

	/** True at the max level ("MAX"). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	bool bMaxed = false;

	/** True when a slot is loaded, the level is below max and the balance covers NextCost. */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	bool bCanBuy = false;

	/** "n/max". */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText LevelText;

	/** Bonus of the current level ("+4%", "+20"). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText CurrentValueText;

	/** Bonus of the next level (empty at max). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText NextValueText;

	/** NextCost as text (empty at max). */
	UPROPERTY(BlueprintReadOnly, Category = "Meta Upgrade")
	FText CostText;
};

/** Broadcast after a purchase or a refund: the new Riftstone balance. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRROnMetaUpgradesChangedSignature, int32, RiftstoneBalance);

/**
 * Meta upgrades of the loaded save slot (URRSaveSubsystem). Rows, max levels and costs come from MetaUpgrades.csv (re-read when
 * the file changes). Buy takes the cost of the next level from the slot balance; RefundAll gives back every Riftstone spent and
 * resets the levels; both write the slot. At run start URRRunSubsystem calls ApplyToMiner: each bought level becomes a stat
 * card (n x step, adding like a level-up card; weapon stats on every weapon) and Starting Duskite is added to the run Duskite.
 */
UCLASS()
class ROGUERIGS_API URRMetaUpgradeSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Path of the table, relative to the Content folder. */
	static const TCHAR* MetaUpgradesPath;

	/** Name of the Stat column value of the starting Duskite upgrade. */
	static const FName StartingDuskiteStat;

	/** The meta upgrade subsystem of WorldContext's game instance; null without one. */
	static URRMetaUpgradeSubsystem* Get(const UObject* WorldContext);

	/** Row names in table order (tile order). */
	UFUNCTION(BlueprintCallable, Category = "Meta Upgrades")
	TArray<FName> GetUpgradeIds() const;

	/** Copy of row Id; false when missing. */
	bool GetRow(FName Id, FRRMetaUpgradeRow& OutRow) const;

	/** Screen data of Id (Level 0 without a slot). */
	UFUNCTION(BlueprintCallable, Category = "Meta Upgrades")
	FRRMetaUpgradeInfo GetUpgradeInfo(FName Id) const;

	/** Level bought of Id in the loaded slot (0 without a slot). */
	UFUNCTION(BlueprintPure, Category = "Meta Upgrades")
	int32 GetLevel(FName Id) const;

	/** Riftstone cost of Level (1-based) of Row: FirstLevelCost for 1, else CostStep x (Level - 1). */
	static int32 GetLevelCost(const FRRMetaUpgradeRow& Row, int32 Level);

	/** Riftstone balance of the loaded slot (0 without one). */
	UFUNCTION(BlueprintPure, Category = "Meta Upgrades")
	int32 GetBalance() const;

	/** Riftstone spent since the last refund (0 without a slot). */
	UFUNCTION(BlueprintPure, Category = "Meta Upgrades")
	int32 GetSpent() const;

	/** Buys the next level of Id; false (nothing changed) without a slot, at max or when the balance is short. Writes the slot. */
	UFUNCTION(BlueprintCallable, Category = "Meta Upgrades")
	bool Buy(FName Id);

	/** Gives back every Riftstone spent and resets every level to 0; returns the amount refunded. Writes the slot. */
	UFUNCTION(BlueprintCallable, Category = "Meta Upgrades")
	int32 RefundAll();

	/** Stat cards of the bought levels (Starting Duskite excluded), one per upgrade with a level above 0. */
	TArray<FRRUpgradeCard> BuildMetaCards() const;

	/** Duskite given at the run start (level x step of the StartingDuskite row). */
	int32 GetStartingDuskite() const;

	/**
	 * Gives Miner the meta bonuses (URRUpgradeComponent::ApplyMetaCards); with bRunStart, also the Starting Duskite to the run
	 * (URRRunFlowSubsystem::GrantStartingOre). Nothing without a slot or a bought level.
	 */
	void ApplyToMiner(ARRMiner& Miner, bool bRunStart);

	/** Shown bonus of Level ("+4%"). */
	static FText FormatValue(const FRRMetaUpgradeRow& Row, int32 Level);

	/** See FRROnMetaUpgradesChangedSignature. */
	UPROPERTY(BlueprintAssignable, Category = "Meta Upgrades")
	FRROnMetaUpgradesChangedSignature OnMetaUpgradesChanged;

	/** Uses Save instead of the game instance's save subsystem (tests on a bare game instance). */
	void SetSaveOverride(URRSaveSubsystem* Save) { SaveOverride = Save; }

protected:
	/** Save subsystem of the same game instance (or the override). */
	URRSaveSubsystem* GetSave() const;

	/** Save subsystem used instead of the game instance's (tests). */
	TWeakObjectPtr<URRSaveSubsystem> SaveOverride;

	/** The cached table (null when the file is missing). */
	static const class UDataTable* GetTable();
};
