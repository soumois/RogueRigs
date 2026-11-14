// Rogue Rigs - DataTable row of the rarity draw table (UpgradeRarities.csv): base weight per card source and luck factor of one tier.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Upgrades/RRUpgradeCard.h"
#include "RRUpgradeRarityRow.generated.h"

/**
 * One row of Content/RogueRigs/Data/Tables/UpgradeRarities.csv; row name = tier (Grey, Green, Blue, Purple, Yellow).
 * Draw weight of the tier for a source = that source's base weight x max(0, 1 + LuckFactor x Luck)^rank, rank 0 (Grey) to
 * 4 (Yellow), then normalized (rarities: one shared k = 0.1, kept per row so each tier can be tuned). A missing tier has weight 0.
 * Each card source (ERRUpgradeSource) has its own base weight column (rarities, owner 2026-11-14).
 */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRUpgradeRarityRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Weight of the tier at luck 0 on a level-up offer (>= 0). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Rarity")
	float LevelUpWeight = 0.f;

	/** Weight of the tier at luck 0 in the run shop (>= 0). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Rarity")
	float ShopWeight = 0.f;

	/** Weight of the tier at luck 0 on a bonus chest offer (>= 0). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Rarity")
	float ChestWeight = 0.f;

	/** Weight of the tier at luck 0 on the open chest dropped by an elite robot (>= 0; task-555: purple 75, yellow 25). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Rarity")
	float EliteWeight = 0.f;

	/** k of the draw formula: how much each luck point raises the tier, compounded by its rank. Same for every source. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Rarity")
	float LuckFactor = 0.f;

	/** Base weight of the tier for Source. */
	float GetBaseWeight(ERRUpgradeSource Source) const
	{
		switch (Source)
		{
		case ERRUpgradeSource::Shop:  return ShopWeight;
		case ERRUpgradeSource::Chest: return ChestWeight;
		case ERRUpgradeSource::Elite: return EliteWeight;
		default:                      return LevelUpWeight;
		}
	}
};
