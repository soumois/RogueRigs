// Rogue Rigs - ground aim marker of lobbed weapons (gdd aim-indicator, Ground aim marker, task-616, look task-617; was the ground aim zone of task-614): a teal ring with the owner crosshair inside, on the floor at the cursor distance along the aim.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "RRGroundAimZoneComponent.generated.h"

class ARRMiner;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/** Ground aim marker at the last refresh (all on the floor under the miner, uu). Name kept from task-614 (task-616 Q6). */
struct FRRGroundAimZone
{
	/** False when nothing is drawn (no opted-in weapon, dead miner, missing asset). */
	bool bVisible = false;
	/** Miner axis on the floor (the throw origin, RRGrenadeThrow::ComputeLanding); distances are measured from it. */
	FVector Origin = FVector::ZeroVector;
	/** Flat unit aim direction (ARRMiner::GetAimDirection, the raw aim the throws use). */
	FVector Direction = FVector::ForwardVector;
	/** True when the distance comes from the gamepad virtual cursor (ARRMiner::GetStickAimDistance), false for the mouse cursor. */
	bool bVirtualCursor = false;
	/** Cursor distance along the aim before the block stop: the mouse point projected on the aim line, or the virtual cursor distance. */
	float AimDistance = 0.f;
	/** Marker centre distance: AimDistance, or just in front of the first block on the line (the ring touches its face). */
	float Distance = 0.f;
	/** True when a block (rock, ore, arena wall or cliff, barrel cell) stopped the marker before AimDistance. */
	bool bStoppedOnBlock = false;
	/** Longest Range of the owned opted-in weapons. */
	float LongestRange = 0.f;
	/** True when Distance is within LongestRange (bright); false past it (dimmer). */
	bool bInRange = true;
	/** Marker centre on the floor. */
	FVector Centre = FVector::ZeroVector;
};

/**
 * Ground aim marker of lobbed weapons (task-616, owner 2026-11-27, values provisional; replaces the strip and landing circles of
 * task-614, whose names are kept, Q6). The weapon-specific layer announced by the aim-indicator gdd, separate from the red aim laser
 * (URRAimIndicatorComponent, unchanged, direction only). Shown while the owning miner is alive and owns a weapon with
 * ARRWeapon::ShowsGroundAimZone (the grenade and the grenade launcher), reloads included; hidden at death (ARRMiner::HandleDeath calls
 * HideZone) and without such a weapon; independent of the Options aim indicator toggle.
 * Each tick (TG_PostPhysics, after the miner's aim) it computes FRRGroundAimZone: one marker on the flattened aim line from the miner
 * axis, at the mouse cursor floor point projected on that line (mouse aim), or at the gamepad virtual cursor distance
 * (ARRMiner::GetStickAimDistance, task-616 Q7), or at the longest Range (rr.Debug.Aim); never capped by Range; stopped by what stops a
 * throw (ARRArenaGrid::GetClearDistance: rock and ore blocks, the arena walls and cliffs, barrel cells) with the marker edge touching
 * the block face, never by robots. One transient engine Plane lies flat on the floor (FloorLift above it) with a dynamic instance of
 * M_GroundAimZone (MaterialPath; unlit translucent). Look (task-617, owner 2026-11-27 and correction 2026-11-28, provisional): Shape 2 =
 * the task-616 ring, MarkerDiameter across, RingWidth wide, over a FillOpacity disc, plus the owner crosshair texture
 * T_GroundAimCrosshair inside it (CrosshairScale of the diameter), used as a mask (black transparent) in the same teal Color; fixed to
 * the screen axes (camera yaw); ring and crosshair at MarkerOpacity, all times BeyondRangeOpacityScale past the longest Range.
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
	static const FName CrosshairScaleParameterName;
	static const FName CrosshairGainParameterName;

	/** Shape value of M_GroundAimZone that draws the ring with the crosshair texture inside (task-617). */
	static constexpr float CrosshairShape = 2.f;

	/** Ticks in TG_PostPhysics; no navigation. */
	URRGroundAimZoneComponent(const FObjectInitializer& ObjectInitializer);

	/** Resolves the plane mesh and the material and creates the marker plane. */
	virtual void BeginPlay() override;

	/** Destroys the plane. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Each frame: RefreshZone. */
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/** Computes the marker (ComputeZone) and places or hides the plane. */
	void RefreshZone();

	/** Hides the marker at once (miner death). The next RefreshZone shows it again only while the miner is alive. */
	void HideZone();

	/**
	 * Marker of Miner now: hidden when Miner is null, dead or owns no weapon with ShowsGroundAimZone; otherwise one marker on the aim
	 * line at the cursor distance (mouse projection, gamepad virtual cursor, else the longest Range), stopped in front of the first
	 * block, with the in-range state. Does not need the plane.
	 */
	FRRGroundAimZone ComputeZone(const ARRMiner* Miner) const;

	/** Marker at the last refresh. */
	const FRRGroundAimZone& GetZone() const { return Zone; }

	/** Marker diameter in uu. */
	float GetMarkerDiameter() const { return MarkerDiameter; }

	/** Ring and crosshair opacity pushed now (MarkerOpacity, times BeyondRangeOpacityScale past the longest Range; -1 before BeginPlay). */
	float GetAppliedOpacity() const { return AppliedOpacity; }

	/** Marker plane (null before BeginPlay or without the assets); for tests and checks. */
	const UStaticMeshComponent* GetMarkerMesh() const { return MarkerMesh; }

protected:
	/** Lays the marker plane flat on the floor at Centre, MarkerDiameter square, its axes on the screen axes (camera yaw, task-617 Q3). */
	void PlaceMarker(const FVector& Centre);

	/** Pushes the opacity of the in-range or beyond-range state to the marker material. */
	void ApplyRangeState(bool bInRange);

	/** Engine plane mesh. Config: [/Script/RogueRigs.RRGroundAimZoneComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Aim Marker")
	FSoftObjectPath MeshPath = FSoftObjectPath(TEXT("/Engine/BasicShapes/Plane.Plane"));

	/** Marker material (task-614-02, adapted in task-616-02). Config: [/Script/RogueRigs.RRGroundAimZoneComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Aim Marker")
	FSoftObjectPath MaterialPath = FSoftObjectPath(TEXT("/Game/RogueRigs/FX/M_GroundAimZone.M_GroundAimZone"));

	/** Side of the plane mesh in uu (engine Plane: 100). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "1", Units = "cm"))
	float PlaneMeshSize = 100.f;

	/** Height of the plane above the floor, so it never fights the floor in depth. */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0", Units = "cm"))
	float FloorLift = 1.5f;

	/**
	 * Marker colour, linear RGB: ring, fill and crosshair. Player-side teal, as the homing SMG lock ring MI_LockMarker (task-616 Q4;
	 * task-617 owner correction 2026-11-28: the crosshair takes the ring colour, which reads on the red floor and stays off the player
	 * shot green; provisional).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker")
	FLinearColor Color = FLinearColor(0.f, 0.85f, 0.75f, 1.f);

	/**
	 * Multiplier of Color pushed to the material. The unlit emissive goes through the fixed exposure and the tone mapper, which show
	 * it about 3x brighter (blob shadow measure, task-472-02): at 1 the task-614 10 % fill read as a solid teal disc (capture Zone614a),
	 * so 1/3 shows the colour about as authored.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0"))
	float EmissiveGain = 0.33f;

	/** Marker (ring) diameter in uu (task-617 Q2: 72, three times the 24 uu task-616 ring; provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "1", Units = "cm"))
	float MarkerDiameter = 72.f;

	/** Ring width in uu, inside the marker edge (task-617: the task-616 3 uu tripled with the ring; provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0", Units = "cm"))
	float RingWidth = 9.f;

	/** Crosshair size as a share of MarkerDiameter: 0.75 puts the bar tips at the inner ring edge (task-617, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0.01", ClampMax = "1"))
	float CrosshairScale = 0.75f;

	/**
	 * Gain of the crosshair mask: saturate((texture brightness - 0.08) x gain), so the thin bars reach the ring opacity (at 1 the
	 * supplied soft green read too faint inside the ring, capture Marker617d; task-617, provisional).
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0"))
	float CrosshairGain = 2.5f;

	/** Fill opacity of the disc within the longest Range (task-616 Q4: about 10 %, kept by task-617; provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0", ClampMax = "1"))
	float FillOpacity = 0.1f;

	/** Opacity of the ring and of the brightest crosshair pixels within the longest Range (task-617 Q4: about 60 %, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0", ClampMax = "1"))
	float MarkerOpacity = 0.6f;

	/** Opacity factor past the longest Range (task-616 Q2, kept by task-617 Q4: about half, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Ground Aim Marker", meta = (ClampMin = "0", ClampMax = "1"))
	float BeyondRangeOpacityScale = 0.5f;

	/** Marker at the last refresh. */
	FRRGroundAimZone Zone;

	/** Range state last pushed to the material (-1 = none yet, 0 = beyond, 1 = within). */
	int32 AppliedRangeState = -1;

	/** Opacity last pushed to the material (-1 = none yet). */
	float AppliedOpacity = -1.f;

	/** The marker plane (transient). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> MarkerMesh;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> MarkerMaterial;

	/** Mesh and material resolved at BeginPlay (null: nothing drawn). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMesh> PlaneMesh;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInterface> ZoneMaterial;
};
