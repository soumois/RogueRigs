// Rogue Rigs - lock marker: the simple mark the homing SMG shows on each robot it locks.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RRLockMarker.generated.h"

class USceneComponent;

/**
 * Lock marker of the homing SMG (task-600, sys-weapons). A visual only actor (no collision, no tick, no shadow): ARRHomingSmg spawns up
 * to MaxLockTargets of them, hidden, and each frame places one at the feet of each robot it locks (scaled to the robot's hit capsule
 * radius over ReferenceRadius), hiding the others. Native class has no mesh (invisible); subclass in Blueprint (BP_LockMarker) for the look.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRLockMarker : public AActor
{
	GENERATED_BODY()

public:
	/** Creates the root; collision off, hidden until placed. */
	ARRLockMarker(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Robot hit capsule radius in uu at which the marker keeps scale 1 (the Blueprint mesh is sized for it). */
	float GetReferenceRadius() const { return ReferenceRadius; }

	/** Height in uu above the robot's feet where the marker is placed. */
	float GetFloorOffset() const { return FloorOffset; }

protected:
	/** Turns shadow casting off on every primitive (Blueprint mesh included). */
	virtual void PostInitializeComponents() override;

	/** Root scene component; the Blueprint mesh goes under it. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	/** Robot hit capsule radius in uu at which the marker keeps scale 1. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lock Marker", meta = (ClampMin = 1, Units = "cm"))
	float ReferenceRadius = 50.f;

	/** Height in uu above the robot's feet (capsule bottom) where the marker is placed. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Lock Marker", meta = (Units = "cm"))
	float FloorOffset = 4.f;
};
