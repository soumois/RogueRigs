// Rogue Rigs - DataTable row holding one ore type (OreTypes.csv): veins (target blocks, vein count cap, length range), deposit size, chunk value, heal value, colour.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataTable.h"
#include "Grid/RRArenaGrid.h"
#include "RROreTypeRow.generated.h"

/**
 * One row of Content/RogueRigs/Data/Tables/OreTypes.csv (row name = ore id, e.g. Duskite). Column names match the property
 * names. Read by ARRArenaGrid at build: the row's veins (task-552, ore-blocks owner 2026-11-14) are strips GroupSize cells wide
 * of GroupSize x GroupSize deposits of CellType in a row, each starting at a floor face and running into the rock, placed
 * deterministically from the layout and the grid's OreSeed, never from the spawn position.
 */
USTRUCT(BlueprintType)
struct ROGUERIGS_API FRROreTypeRow : public FTableRowBase
{
	GENERATED_BODY()

	/** Block type the deposits are made of (Ore for Duskite): its health, mesh, material and pickup class come from the grid. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type")
	ERRCellType CellType = ERRCellType::Ore;

	/**
	 * Ore blocks the veins of this type aim for on a layout (task-552: 300, about 300 Duskite at ChunkValue 1). Veins are
	 * placed until their blocks reach this target or VeinCountMax veins stand; the last vein may overshoot it. 0 = never placed.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "0"))
	int32 VeinBlockTarget = 0;

	/** Most veins of this type on a layout (task-552: 16, top of the decided 12 to 16). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "0"))
	int32 VeinCountMax = 0;

	/** Fewest deposits in a vein (task-552: 3). Lengths are drawn from a shuffled bag of every value from VeinLengthMin to VeinLengthMax. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "1"))
	int32 VeinLengthMin = 3;

	/** Most deposits in a vein (task-552: 8). A vein that comes out on the far floor face of a thin rock mass ends there, shorter. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "1"))
	int32 VeinLengthMax = 8;

	/** Side of a deposit in blocks (2 = 2 x 2). Every block of a deposit is mined as one. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "1"))
	int32 GroupSize = 2;

	/** Ore value of each chunk a broken block of this ore drops (ARRPickup::SetOreValue). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "0"))
	int32 ChunkValue = 1;

	/**
	 * Health restored by each heal pickup a broken block of this type drops (ARRPickup::SetHealAmount); 0 for non-heal ores.
	 * Row Heal (heal-ore, owner 2026-11-07, task-490): 30 per pickup, so a 2 x 2 heal vein restores 120.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type", meta = (ClampMin = "0"))
	float HealValue = 0.f;

	/** Colour parameter of the ore crystals (linear RGB), written into the per-instance custom data of its blocks for the material; alpha 0 = no colour written (the material keeps its own). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type")
	FLinearColor Color = FLinearColor::White;

	/**
	 * Pickup class the blocks of this ore drop (task-593-03: Riftstone drops BP_PickupRiftstone); empty = the grid's pickup class
	 * of CellType (OrePickupClass for Ore).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type")
	FSoftClassPath PickupClass;

	/**
	 * Material of the crystal slot (DepositCrystalSlotName) of this ore's deposit formations (task-593-03: Riftstone's own colour on
	 * the Duskite meshes); empty = the grid's material of CellType (OreDepositMaterial, else the mesh's own).
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore Type")
	FSoftObjectPath DepositMaterial;
};
