// Rogue Rigs - ground aim zone of lobbed weapons (gdd aim-indicator, Ground aim zone, task-614): a teal strip on the floor along the aim and one landing circle per lobbed weapon.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "RRGroundAimZoneComponent.generated.h"

class ARRMiner;
class ARRWeapon;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** Landing circle of one lobbed weapon: centre on the floor where its next grenade lands, radius its Radius (uu). */
struct FRRGroundAimCircle
{
	TWeakObjectPtr<const ARRWeapon> Weapon;
	FVector Centre = FVector::ZeroVector;
	float Radius = 0.f;
};

/** Geometry of the zone at the last refresh (all on the floor under the miner, uu). */
struct FRRGroundAimZone
{
	/** False when nothing is drawn (no opted-in weapon, dead miner, missing asset). */
	bool bVisible = false;
	/** Miner axis on the floor (the throw origin, RRGrenadeThrow::ComputeLanding); lengths are measured from it. */
	FVector Origin = FVector::ZeroVector;
	/** Flat unit aim direction (ARRMiner::GetAimDirection, the raw aim the throws use). */
	FVector Direction = FVector::ForwardVector;
	/** Strip length: up to the first block (ARRArenaGrid::GetClearDistance, the throw stop rule), else TraceReach. */
	float StripLength = 0.f;
	/** Bright part of the strip: min(longest Range of the opted-in weapons, StripLength); dimmer from there to StripLength. */
	float InRangeLength = 0.f;
	/** One landing circle per owned opted-in weapon with a positive Radius. */
	TArray<FRRGroundAimCircle> Circles;
};

/**
 * Ground aim zone of lobbed weapons (task-614, owner 2026-11-27, values provisional). The weapon-specific layer announced by the
 * aim-indicator gdd, separate from the red aim laser (URRAimIndicatorComponent, unchanged). Shown while the owning miner is alive
 * and owns a weapon with ARRWeapon::ShowsGroundAimZone (the grenade and the grenade launcher), reloads included; hidden at death
 * (ARRMiner::HandleDeath calls HideZone) and without such a weapon.
 * Each tick (TG_PostPhysics, after the miner's aim) it computes FRRGroundAimZone and lays transient engine Planes flat on the floor
 * (FloorLift above it) with dynamic instances of M_GroundAimZone (MaterialPath; unlit translucent, Shape 0 = flat rectangle,
 * Shape 1 = ring plus fill disc):
 * - strip: from the miner axis along the flattened aim, StripWidth wide, stopped by what stops a throw (ARRArenaGrid::GetClearDistance:
 *   rock and ore blocks, the arena walls and cliffs, barrel cells), never by robots (a grenade flies over them); TraceReach (past the
 *   screen edge) when nothing stops it. Opacity InRangeOpacity up to the longest Range of the opted-in weapons, BeyondRangeOpacity
 *   past it (two planes).
 * - one circle per opted-in weapon, centred on ARRWeapon::GetGroundAimLanding (the landing point of its throw fired now: cursor point
 *   capped at Range and stopped in front of the first block; gamepad Range ahead), diameter 2 x its Radius; a ring RingWidth wide at
 *   RingOpacity with a fill at FillOpacity.
 * Pure visual: no collision, shadow, decal or navigation. A missing mesh or material logs one warning and nothing is drawn.
 */
UCLASS(Config = Game, ClassGroup = (RogueRigs), meta = (BlueprintSpawnableComponent))
class ROGUERIGS_API URRGroundAimZoneComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	/** M_GroundAimZone parameter names. */
	static const FName ColorParameterName;
	static const FName ShapeParameterName;
	static const FName FillOpacityParameterName;
	static const FName RingOpacityParameterName;
	static const FName RingWidthParameterName;

	/** Ticks in TG_PostPhysics; no navigation. */
	URRGroundAimZoneComponent(const FObjectInitializer& ObjectInitializer);

	/** Resolves the plane mesh and the material and creates the two strip planes; the circle planes are created when first needed. */
	virtual void BeginPlay() override;

	/** Destroys the planes. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Each frame: RefreshZone. */
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Computes the zone (ComputeZone) and places or hides the planes. */
	void RefreshZone();

	/** Hides every plane at once (miner death). The next RefreshZone shows them again only while the miner is alive. */
	void HideZone();

	/**
	 * Zone of Miner now: hidden when Miner is null, dead or owns no weapon with ShowsGroundAimZone; otherwise the strip (origin on the
	 * floor under the miner axis, flattened aim, length to the first block or TraceReach, bright part up to the longest Range) and one
	 * circle per opted-in weapon whose GetGroundAimLanding succeeds and whose Radius is positive. Does not need the planes.
	 */
	FRRGroundAimZone ComputeZone(const ARRMiner* Miner) const;

	/** Zone at the last refresh. */
	const FRRGroundAimZone& GetZone() const { return Zone; }

	/** Search bound of the strip in uu when no block stops it (past the screen edge, as the aim laser). */
	float GetTraceReach() const { return TraceReach; }

protected:
	/** Creates a transient, non-colliding, shadowless plane child named Name with a dynamic instance of the zone material. */
	UStaticMeshComponent* CreatePlane(AActor& Owner, const TCHAR* Name, int32 SortPriority, TObjectPtr<UMaterialInstanceDynamic>& OutMaterial);

	/** Lays Plane flat on the floor: centre Centre, local +X along Direction, size Length x Width uu. */
	void PlaceFlat(UStaticMeshComponent& Plane, const FVector& Centre, const FVector& Direction, float Length, float Width) const;

	/** Engine plane mesh. Config: [/Script/RogueRigs.RRGroundAimZoneComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Aim Zone")
	FSoftObjectPath MeshPath = FSoftObjectPath(TEXT("/Engine/BasicShapes/Plane.Plane"));

	/** Zone material (task-614-02). Config: [/Script/RogueRigs.RRGroundAimZoneComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Aim Zone")
	FSoftObjectPath MaterialPath = FSoftObjectPath(TEXT("/Game/RogueRigs/FX/M_GroundAimZone.M_GroundAimZone"));

	/** Side of the plane mesh in uu (engine Plane: 100). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "1", Units = "cm"))
	float PlaneMeshSize = 100.f;

	/** Strip length when no block stops it, in uu: a bound past the screen edge, never seen as a limit (as the aim laser). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", Units = "cm"))
	float TraceReach = 10000.f;

	/** Height of the planes above the floor, so they never fight the floor in depth. */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", Units = "cm"))
	float FloorLift = 1.5f;

	/** Player-side teal, linear RGB, as the homing SMG lock ring MI_LockMarker (task-614 Q4, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone")
	FLinearColor Color = FLinearColor(0.f, 0.85f, 0.75f, 1.f);

	/**
	 * Multiplier of Color pushed to the material. The unlit emissive goes through the fixed exposure and the tone mapper, which show
	 * it about 3x brighter (blob shadow measure, task-472-02): at 1 the 10 % fill read as a solid teal disc (task-614-02 capture
	 * Zone614a), so the opacities of Q4 read as about their value on screen at 1/3.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0"))
	float EmissiveGain = 0.33f;

	/** Distance from the miner axis where the strip starts, so it is not drawn under the miner's feet (about the capsule radius). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", Units = "cm"))
	float StripStartOffset = 40.f;

	/** Strip width in uu (task-614 Q4: about 16, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", Units = "cm"))
	float StripWidth = 16.f;

	/** Strip opacity up to the longest Range (task-614 Q4: about 25 %, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", ClampMax = "1"))
	float InRangeOpacity = 0.25f;

	/** Strip opacity past the longest Range (task-614 Q4: about 10 %, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", ClampMax = "1"))
	float BeyondRangeOpacity = 0.1f;

	/** Landing ring width in uu, inside the circle edge (task-614 Q4: about 4, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", Units = "cm"))
	float RingWidth = 4.f;

	/** Landing ring opacity (task-614 Q4: about 60 %, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", ClampMax = "1"))
	float RingOpacity = 0.6f;

	/** Landing circle fill opacity (task-614 Q4: about 10 %, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Zone", meta = (ClampMin = "0", ClampMax = "1"))
	float FillOpacity = 0.1f;

	/** Zone at the last refresh. */
	FRRGroundAimZone Zone;

	/** Strip part up to the longest Range, and past it (transient). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> InRangeMesh;

	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> BeyondRangeMesh;

	/** One plane per landing circle, created when first needed (transient). */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> CircleMeshes;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> InRangeMaterial;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> BeyondRangeMaterial;

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMaterialInstanceDynamic>> CircleMaterials;

	/** Mesh and material resolved at BeginPlay (null: nothing drawn). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMesh> PlaneMesh;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> ZoneMaterial;
};
