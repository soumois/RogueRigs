// Rogue Rigs - rare ore vein display actor (task-579, objective-variants): the vein look on a wall cell of the grid and the
// blinking white beacon of secondary objective items, removed when the drone digs the vein.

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
 * Body: the vein (crystals showing on the wall face and top). Placeholder until the owner's mesh (task-579-04): SM_OreChunk_01 with
 * the magenta chip material, BodyOffset from the cell centre toward the face. Beacon: the shared blinking white beacon
 * (MI_ObjectiveBeacon) on a small sphere BeaconHeight above the floor top, over the 153 uu rock top, so it shows from the game camera.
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
	UStaticMeshComponent* GetBeacon() const { return Beacon; }

protected:
	virtual void Dig_Implementation();

	/** Vein mesh, no collision, no light shadow. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rare Ore")
	TObjectPtr<UStaticMeshComponent> Body;

	/** Blinking white beacon of secondary objective items, no collision, no shadow. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Rare Ore")
	TObjectPtr<UStaticMeshComponent> Beacon;

	/** Seconds the hidden actor lives after Dig (lets a Blueprint effect finish). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Rare Ore", meta = (ClampMin = "0"))
	float DestroyDelay = 2.f;

	int32 RareVeinId = INDEX_NONE;
	bool bDug = false;
};
