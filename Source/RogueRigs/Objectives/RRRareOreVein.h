// Rogue Rigs - rare ore vein display actor (task-579, objective-variants): the vein look on a wall cell of the grid,
// removed when the drone digs the vein.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RRRareOreVein.generated.h"

class UStaticMeshComponent;

/**
 * Display of one rare ore vein (objective-variants "Rare ore veins"). The vein itself is a SpecialOre cell of ARRArenaGrid in a wall
 * along a path (collision, dig health, destruction); the grid spawns one of these per vein at build, on the floor top at the vein
 * cell centre, turned so its +X looks at the open floor beside the wall, and calls Dig when the cell is destroyed (the grid pops
 * the shard and the pickup counts). No collision of its own, no shadow.
 * Body: the vein, SM_RareOreVein_01 (task-579-03, crew-built): faceted emerald crystals growing out of the top and faces of the grid's
 * rock cell, pivot at the cell centre on the floor top. No beacon (owner 2026-12-02: the blinking light removed; the glowing
 * crystals mark the vein).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRRareOreVein : public AActor
{
	GENERATED_BODY()

public:
	ARRRareOreVein();

	/** Grid rare vein id (index of ARRArenaGrid rare veins). */
	UFUNCTION(BlueprintPure, Category = "Rare Ore")
	int32 GetRareVeinId() const { return RareVeinId; }

	void SetRareVeinId(int32 InRareVeinId) { RareVeinId = InRareVeinId; }

	/** True once Dig ran. */
	UFUNCTION(BlueprintPure, Category = "Rare Ore")
	bool IsDug() const { return bDug; }

	/**
	 * Called by the grid when the vein cell is destroyed (dug, blown up or removed by the extractor; the grid pops the shard).
	 * Native: hides the actor and destroys it after DestroyDelay. A Blueprint override may play an effect first and must call the parent.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Rare Ore")
	void Dig();

	UStaticMeshComponent* GetBody() const { return Body; }

protected:
	virtual void Dig_Implementation();

	/** Vein mesh, no collision, no light shadow. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rare Ore")
	TObjectPtr<UStaticMeshComponent> Body;


	/** Seconds the hidden actor lives after Dig (lets a Blueprint effect finish). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rare Ore", meta = (ClampMin = "0"))
	float DestroyDelay = 2.f;

	int32 RareVeinId = INDEX_NONE;
	bool bDug = false;
};
