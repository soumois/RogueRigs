// Rogue Rigs - black box wreck display actor (task-558): the 2 x 2 Rig wreck mesh buried in rock over the grid black box cells,
// removed when the black box opens.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RRBlackBox.generated.h"

class UStaticMeshComponent;

/**
 * Display of one black box (objective-variants, task-558): a Rig wreck buried in a rock mass, its top showing above the rock
 * top. The black box itself is four BlackBox cells of ARRArenaGrid (collision, dig, opening); the grid spawns one of these per
 * black box at build, on the floor top at the centre of the 2 x 2 cells, and calls Open when the drone digs it out or an
 * explosion frees it (the grid pops the data chip). No collision of its own, no tick, no blob shadow (it stands inside rock).
 * Look in the Blueprint subclass (BP_BlackBox): mesh materials, the blinking white beacon of secondary objective items.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRBlackBox : public AActor
{
	GENERATED_BODY()

public:
	ARRBlackBox();

	/** Grid black box id (index of ARRArenaGrid black boxes). */
	UFUNCTION(BlueprintPure, Category = "Black Box")
	int32 GetBlackBoxId() const { return BlackBoxId; }

	void SetBlackBoxId(int32 InBlackBoxId) { BlackBoxId = InBlackBoxId; }

	/** True once Open ran. */
	UFUNCTION(BlueprintPure, Category = "Black Box")
	bool IsOpened() const { return bOpened; }

	/**
	 * Called by the grid when the black box opened (dug out or freed by an explosion; the data chip pops from the grid). Native:
	 * hides the actor and destroys it after DestroyDelay. A Blueprint override may play an effect first and must call the parent.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Black Box")
	void Open();

	UStaticMeshComponent* GetBody() const { return Body; }

protected:
	virtual void Open_Implementation();

	/** Wreck mesh (SM_BlackBoxWreck, bottom-centre pivot, 196 cm high: its top shows above the 153 cm rock top), no collision. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Black Box")
	TObjectPtr<UStaticMeshComponent> Body;

	/** Seconds the hidden actor lives after Open (lets a Blueprint effect finish). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Black Box", meta = (ClampMin = "0"))
	float DestroyDelay = 2.f;

	int32 BlackBoxId = INDEX_NONE;
	bool bOpened = false;
};
