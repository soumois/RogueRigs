// Rogue Rigs - DataTable row of one secondary objective type (SecondaryObjectives.csv, task-557): item counts, placement, drop and reward.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "RRSecondaryObjectiveRow.generated.h"

/**
 * One row of Content/RogueRigs/Data/Tables/SecondaryObjectives.csv (row name = objective type, e.g. ArmoredCrates; column names
 * match the property names). Values provisional, owner 2026-11-14 (objective-variants, task-557 Q1 to Q3).
 */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRRSecondaryObjectiveRow : public FTableRowBase
{
	GENERATED_BODY()

	/** HUD counter label (ARMORED CRATES); the counter reads "<Label> <count>/<target>". */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective")
	FString Label;

	/** Items placed per level (armored crates: 4). Fewer when the layout has no room (logged). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	int32 ItemCount = 0;

	/** Items to finish for the reward (armored crates: 3); capped at the items actually placed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "1"))
	int32 TargetCount = 1;

	/** Armored crates: largest distance in cm from the crate centre to the centre of its nearest barrel (350). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	float BarrelMaxDistance = 0.f;

	/** Smallest distance in cm between two item centres, so the items spread over the level (placement value, not an owner value). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	float MinItemSpacing = 0.f;

	/** Armored crates: Duskite (value 1 pickups) popped when a crate opens (15). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	int32 DuskiteDrop = 0;

	/** Luck points given for the rest of the run when the objective is finished (3, about one blue luck card). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	float LuckReward = 0.f;

	/** Black boxes (task-558): raw XP of the data chip (the big XP chip) a black box pops when it opens (8). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	float ChipXP = 0.f;

	/** Special barrels (task-559): rock cells all around a barrel placed inside a rock mass; unused since task-578-07 put them on open floor (0). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	int32 BurialDepth = 0;

	/**
	 * Black boxes (task-577): rings of plain floor all around the 2 x 2 wreck at placement, so it stands in the open (3). Special
	 * barrels (task-578-07): rings of plain floor beyond the overhang of the crate, which stands on open floor (2).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	int32 FreeCells = 0;

	/**
	 * Black boxes (task-577): health of one black box, lowered by shots and explosions; it breaks apart at 0 (150, owner 2026-11-20).
	 * Rare ore (task-579): dig health of one rare vein in dig-seconds at mining speed 1, like an ore deposit (2, owner 2026-11-21).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Secondary Objective", meta = (ClampMin = "0"))
	float Health = 0.f;
};
