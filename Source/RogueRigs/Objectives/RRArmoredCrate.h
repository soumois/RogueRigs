// Rogue Rigs - armored crate display actor (task-557): the 2 x 2 crate mesh and its shadow over the grid crate cells, removed when the crate opens.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RRArmoredCrate.generated.h"

class UStaticMeshComponent;
class URRBlobShadowComponent;

/**
 * Display of one armored crate (objective-variants, task-557). The crate itself is four ArmoredCrate cells of ARRArenaGrid
 * (collision, rules, opening); the grid spawns one of these per crate at build, on the floor top at the centre of the 2 x 2
 * cells, and calls Open when an explosion opens the crate. No collision of its own, no tick. Look in the Blueprint subclass
 * (BP_ArmoredCrate): mesh materials, the blinking white beacon of secondary objective items (material).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRArmoredCrate : public AActor
{
	GENERATED_BODY()

public:
	ARRArmoredCrate();

	/** Grid crate id (index of ARRArenaGrid crates). */
	UFUNCTION(BlueprintPure, Category = "Armored Crate")
	int32 GetCrateId() const { return CrateId; }

	void SetCrateId(int32 InCrateId) { CrateId = InCrateId; }

	/** True once Open ran. */
	UFUNCTION(BlueprintPure, Category = "Armored Crate")
	bool IsOpened() const { return bOpened; }

	/**
	 * Called by the grid when an explosion opened the crate (the Duskite pops from the grid). Native: hides the actor and
	 * destroys it after DestroyDelay. A Blueprint override may play an effect first and must call the parent.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Armored Crate")
	void Open();

	UStaticMeshComponent* GetBody() const { return Body; }

protected:
	virtual void Open_Implementation();

	/** Crate mesh (SM_ArmoredCrate, bottom-centre pivot), no collision: the grid cells collide. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Armored Crate")
	TObjectPtr<UStaticMeshComponent> Body;

	/** Light-independent shadow under the crate (A12), crate width. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Armored Crate")
	TObjectPtr<URRBlobShadowComponent> Shadow;

	/** Seconds the hidden actor lives after Open (lets a Blueprint effect finish). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Armored Crate", meta = (ClampMin = "0"))
	float DestroyDelay = 2.f;

	int32 CrateId = INDEX_NONE;
	bool bOpened = false;
};
