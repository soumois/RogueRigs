// Rogue Rigs - DataTable row of the upgrade value table (UpgradeValues.csv): fixed value of one stat at one rarity tier.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Upgrades/RRUpgradeCard.h"
#include "RRUpgradeValueRow.generated.h"

/**
 * One row of Content/RogueRigs/Data/Tables/UpgradeValues.csv, one row per (stat, tier); row name <Stat>_<Tier> (e.g.
 * Damage_Blue). GlobalValue is the value of a player-stat card or an all-weapons card; a one-weapon card gives
 * TargetedValue (unused for player stats). A stat is offered at the tiers it has rows
 * for (Pierce: blue, purple, yellow only); a value of 0 means no card of that target at that tier (Pierce_Blue
 * GlobalValue: no blue all-weapons piercing card, owner 2026-11-20).
 * Read once by URRUpgradeComponent.
 */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRUpgradeValueRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Stat of the row. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value")
	ERRUpgradeStat Stat = ERRUpgradeStat::Damage;

	/** Rarity tier of the row. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value")
	ERRUpgradeRarity Tier = ERRUpgradeRarity::Grey;

	/** Value in attribute units for a player or all-weapons card (0.12 = +12 % for a percentage stat). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value")
	float GlobalValue = 0.f;

	/**
	 * Value of a one-weapon card, set per row (upgrades gdd, owner 2026-11-14: global about a third of targeted). Player
	 * stats have no one-weapon card: write GlobalValue.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value")
	float TargetedValue = 0.f;

	/** GAS operation: AddBase for points, MultiplyAdditive for percentages. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value")
	ERRUpgradeOperation Operation = ERRUpgradeOperation::AddBase;

	/**
	 * Relative draw weight of the stat, before rarity (upgrades gdd, owner 2026-10-06 third test: damage, fire rate, reload 3,
	 * others 1). Write the same value on every row of a stat; the lowest tier row read wins. 0 = never offered.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Upgrade Value", meta = (ClampMin = 0))
	float DrawWeight = 1.f;
};
