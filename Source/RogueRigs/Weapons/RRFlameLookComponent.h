// Rogue Rigs - placeholder flame look: cartoon flame puffs flying through a cone while its weapon sprays (instanced meshes, no Niagara).

#pragma once

#include "CoreMinimal.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "RRFlameLookComponent.generated.h"

/**
 * Placeholder flame look of the flame weapons (task-601 Q2, owner 2026-11-26: orange-yellow cartoon flame particles filling the cone,
 * simple placeholder to refine later; reusable by the flame turret). An instanced static mesh in world space (absolute transform at
 * identity; the instances are world transforms): while spraying (SetSpraying) it emits PuffsPerSecond puffs at the cone apex; each
 * flies to the cone end in PuffLifetime at its own random angle inside the cone (FillShare of the half angle) and height, its
 * diameter growing from StartDiameter to EndDiameterShare of the cone width at its end, shrinking away over the last ShrinkShare of
 * its life. The cone is read every frame (SetCone), so the puffs follow the aim like a hose. Per-instance custom data 0 = the puff age
 * share (0 at the apex, 1 at its end) for the material colour (yellow core to orange to red). When the spray stops the live puffs
 * finish their flight; nothing lingers after (no burn). Mesh defaults to the engine sphere; the material is set in the Blueprint.
 */
UCLASS(ClassGroup = (RogueRigs), meta = (BlueprintSpawnableComponent))
class ROGUERIGS_API URRFlameLookComponent : public UInstancedStaticMeshComponent
{
	GENERATED_BODY()

public:
	/** Absolute world transform, no collision, no shadow, ticking; mesh = engine sphere; one custom data float. */
	URRFlameLookComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** Cone of the look: apex Origin (world), axis yaw Yaw (degrees), reach Range (uu), half opening HalfAngleDeg. */
	UFUNCTION(BlueprintCallable, Category = "Flame")
	void SetCone(const FVector& Origin, float Yaw, float Range, float HalfAngleDeg);

	/** Starts or stops emitting puffs (live puffs always finish their flight). */
	UFUNCTION(BlueprintCallable, Category = "Flame")
	void SetSpraying(bool bInSpraying);

	/** True while emitting. */
	UFUNCTION(BlueprintPure, Category = "Flame")
	bool IsSpraying() const { return bSpraying; }

	/** Puffs in flight now. */
	UFUNCTION(BlueprintPure, Category = "Flame")
	int32 GetLivePuffCount() const;

	/** World locations of the puffs in flight (tests). */
	TArray<FVector> GetLivePuffLocations() const;

	/** Advances the puffs by DeltaTime and writes the instances (tests may call it directly). */
	void AdvancePuffs(float DeltaTime);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

protected:
	/** One puff: age, flight time, angle share in [-1, 1] of the cone half angle, height share in [-1, 1], size factor. */
	struct FPuff
	{
		float Age = 0.f;
		float Lifetime = 0.f;
		float AngleShare = 0.f;
		float HeightShare = 0.f;
		float SizeFactor = 1.f;
	};

	/** World transform of a live puff for the current cone. */
	FTransform PuffTransform(const FPuff& Puff) const;

	/** Makes sure MaxPuffs instances exist (hidden at zero scale). */
	void EnsureInstances();

	/** Puffs emitted per second while spraying. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 1))
	float PuffsPerSecond = 70.f;

	/** Flight time of one puff from the apex to the cone end, in seconds (random +-LifetimeJitter share). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0.05, Units = "s"))
	float PuffLifetime = 0.3f;

	/** Random share added to or removed from PuffLifetime per puff. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0, ClampMax = 0.9))
	float LifetimeJitter = 0.2f;

	/** Diameter of a puff at the apex, in uu. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 1, Units = "cm"))
	float StartDiameter = 24.f;

	/** Diameter of a puff at the cone end, as a share of the cone width there. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0.05, ClampMax = 2))
	float EndDiameterShare = 0.55f;

	/** Share of the cone half angle the puff centres use (their size fills the rest). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0, ClampMax = 1))
	float FillShare = 0.75f;

	/** Largest vertical offset of a puff at the cone end, as a share of the cone half width there. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0, ClampMax = 1))
	float HeightShare = 0.25f;

	/** Last share of a puff's life over which it shrinks to nothing. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 0.01, ClampMax = 1))
	float ShrinkShare = 0.25f;

	/** Instances kept (most puffs alive at once; extra puffs are dropped). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flame", meta = (ClampMin = 1))
	int32 MaxPuffs = 40;

	/** Cone apex (world). */
	FVector ConeOrigin = FVector::ZeroVector;

	/** Cone axis yaw in degrees. */
	float ConeYaw = 0.f;

	/** Cone reach in uu. */
	float ConeRange = 0.f;

	/** Cone half opening in degrees. */
	float ConeHalfAngleDeg = 0.f;

	/** True while emitting. */
	bool bSpraying = false;

	/** Fractional puffs owed to the next frame. */
	float EmitCarry = 0.f;

	/** Puffs in flight. */
	TArray<FPuff> Puffs;

	/** True once the instances were written hidden after the last puff died (no rewrite every idle frame). */
	bool bIdleWritten = false;
};
