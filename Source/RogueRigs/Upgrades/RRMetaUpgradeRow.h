// Rogue Rigs - DataTable row of the meta upgrade table (MetaUpgrades.csv, task-593-02): one permanent upgrade bought with Riftstone.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Upgrades/RRUpgradeCard.h"
#include "RRMetaUpgradeRow.generated.h"

/**
 * One row of Content/RogueRigs/Data/Tables/MetaUpgrades.csv (ore-economy Meta-progression). Row order = order of the tiles on the
 * Upgrades screen. Level n gives n x StepValue; the cost of level n is FirstLevelCost for level 1, then CostStep x (n - 1).
 * Read by URRMetaUpgradeSubsystem; changing MaxLevel or a cost here changes the screen and the purchase cap without code.
 */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRMetaUpgradeRow : public FTableRowBase
{
	GENERATED_BODY()

	/** ERRUpgradeStat name of the bonus (Damage, Luck ...), or StartingDuskite (Duskite held at the run start). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	FName Stat;

	/** Player (miner stat) or AllWeapons (global weapon bonus, every weapon including the turret). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	ERRUpgradeTarget Target = ERRUpgradeTarget::Player;

	/** GAS operation: AddBase for points, MultiplyAdditive for percentages (adds like a level-up card). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	ERRUpgradeOperation Operation = ERRUpgradeOperation::AddBase;

	/** Bonus per level in attribute units (0.02 = +2 %; Duskite count for StartingDuskite). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	float StepValue = 0.f;

	/** Highest level that can be bought. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade", meta = (ClampMin = 0))
	int32 MaxLevel = 15;

	/** Riftstone cost of level 1. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade", meta = (ClampMin = 0))
	int32 FirstLevelCost = 2;

	/** Cost of level n >= 2 is CostStep x (n - 1). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade", meta = (ClampMin = 0))
	int32 CostStep = 5;

	/** Shown bonus per level (2 for +2 %). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	float DisplayStep = 0.f;

	/** Unit after the shown bonus ("%" or empty). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	FString DisplaySuffix;

	/** Tile and panel name. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	FText DisplayName;

	/** One-line description of the detail panel. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	FText Description;

	/** Tile icon texture (object path); empty = no icon. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Meta Upgrade")
	FSoftObjectPath Icon;
};
