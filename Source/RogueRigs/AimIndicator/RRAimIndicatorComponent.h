// Rogue Rigs - aim indicator (gdd aim-indicator): a thin red laser sight from the shown rifle Muzzle along the miner's aim, stopped at the first robot or block, with a red dot where it touches.

#pragma once

#include "CoreMinimal.h"
#include "Components/SceneComponent.h"
#include "RRAimIndicatorComponent.generated.h"

class ARRArenaGrid;
class ARRMiner;
class UMaterialInstanceDynamic;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/**
 * Aim laser of the miner (gdd aim-indicator, task-415-02): at BeginPlay this scene component creates LaserMesh, a transient
 * static mesh component drawing a flat engine Plane (DefaultMeshPath, /Engine/BasicShapes/Plane) with M_AimLaser
 * (DefaultMaterialPath), both loaded by path. Pure visual: no collision, no overlap, no shadow, no navigation, no effect on
 * aim, fire, turrets or the drone. The component itself stays a plain scene component (not a primitive) so the AimIndicator
 * subobject that BP_Miner saved when it was a decal still loads (a static mesh component reads more native data than a decal
 * wrote: serial size mismatch).
 * Each tick (TG_PostPhysics, after the miner turned and moved and the hand pose moved the rifle) the plane is laid
 * horizontally at the Muzzle height (parallel to the floor, never in it), starting at the Muzzle of the shown hand weapon
 * (ARRWeapon::FindHandWeapon; without one, the first weapon's GetShotOrigin; without a weapon, hidden), along
 * ARRMiner::GetAimDirection kept horizontal. Its width is Width; its length (GetLaserLength) has no cap (task-468): it is the
 * nearer of the first block cell on the aim line (ARRArenaGrid::GetClearDistance from the Muzzle: rock walls and cliffs of
 * the arena border, breakable rock and ore blocks, barrels) and the first living robot hit capsule on the aim line
 * (FindRobotDistance; pickups, turrets, drone, console and extractor never stop it). Both are searched over TraceReach, a
 * search bound past the arena and the screen edge, never seen as a limit. The plane's UV.x runs from 0 at the Muzzle to 1
 * at the tip, UV.y across (the M_AimLaser contract). The tip ends sharp on what stops it (task-468): TipFadeFrac is pushed
 * as 0 once (M_AimLaser clamps it to 0.0001 of the length).
 * Laser sight look (task-561, owner 2026-11-18, provisional): two planes with M_AimLaser, a red glow plane (LaserMesh, Width,
 * Color, GlowOpacity, no core) and a pale red core plane on top (CoreMesh, CoreWidth, CoreColor, Opacity). End dot: where the
 * line stops on a robot or block (length under TraceReach), two camera-facing discs with M_BlobShadow (DotMaterialPath): a
 * soft red halo (DotHaloMesh) and an opaque pale red-white centre (DotMesh), pulled DotLift uu toward the camera so a wall
 * face does not cut them; no dot when nothing is hit.
 * Visible whenever the owning miner is alive, mouse and stick aim alike; hidden at death (ARRMiner::HandleDeath calls
 * HideIndicator, and the tick hides it while the miner IsDead). A missing mesh or material logs one warning per run and
 * nothing is drawn (tick off); a missing dot material only removes the dot.
 */
UCLASS(Config = Game, ClassGroup = (RogueRigs), meta = (BlueprintSpawnableComponent))
class ROGUERIGS_API URRAimIndicatorComponent : public USceneComponent
{
	GENERATED_BODY()

public:
	/** Material parameter names (M_AimLaser of task-415-01 declares exactly these). */
	static const FName ColorParameterName;
	static const FName EmissiveGainParameterName;
	static const FName OpacityParameterName;
	static const FName CoreFracParameterName;
	static const FName GlowOpacityParameterName;
	static const FName TipFadeFracParameterName;
	/** Dot material parameter names (M_BlobShadow: Tint vector, EdgeStart scalar; opacity on custom primitive data 0). */
	static const FName DotTintParameterName;
	static const FName DotEdgeParameterName;
	static constexpr int32 DotOpacityDataIndex = 0;

	/** Ticks in TG_PostPhysics; no navigation. The laser mesh is created at BeginPlay, hidden until the first refresh. */
	URRAimIndicatorComponent(const FObjectInitializer& ObjectInitializer);

	/** Resolves the plane mesh and the material, creates LaserMesh and the dynamic instance, writes every parameter, then places the laser once. */
	virtual void BeginPlay() override;

	/** Destroys LaserMesh. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** Each frame: RefreshIndicator. */
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	/**
	 * Hidden when the owner is not a living ARRMiner, there is no mesh, material or shot origin, or the length is 0; otherwise
	 * lays the plane from the Muzzle along the aim over GetLaserLength and shows it.
	 */
	void RefreshIndicator();

	/** Hides the laser at once (miner death). The next RefreshIndicator shows it again only while the miner is alive. */
	void HideIndicator();

	/** Laser length in uu from the Muzzle at the last refresh (TraceReach before the first one). */
	UFUNCTION(BlueprintPure, Category = "Aim Indicator")
	float GetLaserLength() const { return LaserLength; }

protected:
	/** Loads Path into Cache, again only when the path changed or the cached asset is gone; a missing asset logs one warning per run naming What. */
	static UObject* ResolveAsset(const FSoftObjectPath& Path, const TCHAR* What, FSoftObjectPath& CachedPath, TWeakObjectPtr<UObject>& Cache, bool& bWarned);

	/** Writes the glow (Color, no core, GlowOpacity), core (CoreColor, Opacity, no glow) and dot parameters; TipFadeFrac 0 (sharp tip, task-468). */
	void ApplyParameters();

	/** Creates a transient, non-colliding, shadowless plane child named Name with Mesh, hidden, placed in world space each tick. */
	UStaticMeshComponent* CreatePlane(AActor& Owner, UStaticMesh& Mesh, const TCHAR* Name, int32 SortPriority);

	/** Shows the end dot at End facing the player camera, or hides it when bShow is false. */
	void PlaceDot(const ARRMiner& Miner, const FVector& End, bool bShow);

	/** The owner as a miner (null for any other owner: the laser stays hidden). */
	ARRMiner* GetOwnerMiner() const;

	/**
	 * Laser start for Miner: the Muzzle of its shown hand weapon; without one, the first weapon's GetShotOrigin. False without a
	 * weapon. OutVerticalHalfHeight: the half height of the hand weapon's shot capsule (ARRWeapon::GetShotPlacement), 0 otherwise.
	 */
	bool FindLaserOrigin(const ARRMiner& Miner, FVector& OutOrigin, float& OutVerticalHalfHeight) const;

	/**
	 * Distance in uu from Origin along Direction (horizontal, unit) to the first living robot hit capsule (ARREnemy::GetHitCapsule,
	 * not IsDead) touched by a vertical capsule of radius RobotSweepRadius and half height max(VerticalHalfHeight, radius),
	 * swept over MaxDistance against Pawn objects, the miner ignored (drone, turrets, projectiles and pickups are not robots and
	 * are skipped). MaxDistance when none.
	 */
	float FindRobotDistance(const ARRMiner& Miner, const FVector& Origin, const FVector& Direction, float VerticalHalfHeight, float MaxDistance) const;

	/**
	 * Distance in uu from Origin along Direction (horizontal, unit) to the first block (ARRArenaGrid::GetClearDistance), except that a
	 * barrel stops it on its drawn body (ARRArenaGrid::GetBarrelBodyRadius around the cell centre), not on its cell edge, and a
	 * barrel cell crossed without touching the body does not stop it (task-561, owner 2026-11-18). MaxDistance when none.
	 */
	float FindBlockDistance(const ARRArenaGrid& Grid, const FVector& Origin, const FVector& Direction, float MaxDistance) const;

	/** Laser plane mesh (task-415-02). Config: [/Script/RogueRigs.RRAimIndicatorComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Aim Indicator")
	FSoftObjectPath DefaultMeshPath = FSoftObjectPath(TEXT("/Engine/BasicShapes/Plane.Plane"));

	/** Laser material (task-415-01). Config: [/Script/RogueRigs.RRAimIndicatorComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Aim Indicator")
	FSoftObjectPath DefaultMaterialPath = FSoftObjectPath(TEXT("/Game/RogueRigs/FX/M_AimLaser.M_AimLaser"));

	/** Side of the plane mesh in uu (engine Plane: 100), used to scale it to the laser length and width. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "1", Units = "cm"))
	float LaserMeshSize = 100.f;

	/**
	 * Search bound in uu of the block and robot checks, not a visible limit (task-468: no length cap, owner 2026-11-06). Several
	 * times the distance from the miner to the screen edge (camera arm 1400 uu, FOV 75: about 1100 uu to the side edges), so the
	 * line ends only on a block, a robot or off screen. The arenas are closed by rock, so the searches stop at the first wall.
	 */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", Units = "cm"))
	float TraceReach = 10000.f;

	/** Full width in uu of the red glow plane: 1.5 uu core + about 4 uu glow each side (task-561, owner 2026-11-18, provisional; was 19). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", Units = "cm"))
	float Width = 9.5f;

	/** Width in uu of the pale core plane drawn over the glow (task-561, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", Units = "cm"))
	float CoreWidth = 1.5f;

	/** Radius in uu of the sweep that finds the first robot on the aim line (task-468 stop rule, unchanged by task-561). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", Units = "cm"))
	float RobotSweepRadius = 9.5f;

	/** Glow colour, linear RGB: laser-sight red about sRGB (255, 35, 25) (task-561, provisional; was lime green, task-469). Material Color of the glow plane. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator")
	FLinearColor Color = FLinearColor(1.f, 0.017f, 0.0097f, 1.f);

	/** Core colour, linear RGB: paler red about sRGB (255, 150, 140) (task-561, provisional). Material Color of the core plane. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator")
	FLinearColor CoreColor = FLinearColor(1.f, 0.305f, 0.262f, 1.f);

	/** Emissive multiplier of both colours (M_AimLaser default 1). Material EmissiveGain. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0"))
	float EmissiveGain = 1.f;

	/** Opacity of the core (task-561: about 50 %, provisional). Material Opacity of the core plane. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", ClampMax = "1"))
	float Opacity = 0.5f;

	/** Peak opacity of the glow at the line centre, falling to 0 at the glow edge (task-561: about 15 %, provisional). Material GlowOpacity of the glow plane. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator", meta = (ClampMin = "0", ClampMax = "1"))
	float GlowOpacity = 0.15f;

	/** End dot material (M_BlobShadow soft disc, tinted). Config: [/Script/RogueRigs.RRAimIndicatorComponent]. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Aim Indicator|Dot")
	FSoftObjectPath DotMaterialPath = FSoftObjectPath(TEXT("/Game/RogueRigs/FX/BlobShadow/M_BlobShadow.M_BlobShadow"));

	/** Diameter in uu of the opaque dot centre (task-561: about 8, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0", Units = "cm"))
	float DotDiameter = 8.f;

	/** Width in uu of the soft red halo around the dot centre (task-561: about 6, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0", Units = "cm"))
	float DotHaloWidth = 6.f;

	/** Dot centre colour, linear RGB, pale red-white (task-561, provisional). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot")
	FLinearColor DotColor = FLinearColor(1.f, 0.45f, 0.40f, 1.f);

	/** Emissive multiplier of the dot centre colour. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0"))
	float DotGain = 2.f;

	/** Emissive multiplier of the halo (Color). */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0"))
	float DotHaloGain = 1.5f;

	/** Peak opacity of the halo at the dot centre, falling to 0 at its edge. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0", ClampMax = "1"))
	float DotHaloOpacity = 0.8f;

	/** Distance in uu the dot is pulled from the line end toward the camera, so a wall or robot surface does not cut it. */
	UPROPERTY(EditDefaultsOnly, Category = "Aim Indicator|Dot", meta = (ClampMin = "0", Units = "cm"))
	float DotLift = 12.f;

	/** Laser length in uu at the last refresh. */
	float LaserLength = 0.f;


	/** Plane component drawing the red glow of the laser (transient, created at BeginPlay). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> LaserMesh;

	/** Plane component drawing the pale core over the glow (transient). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> CoreMesh;

	/** Camera-facing disc of the end dot halo (transient; null without the dot material). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> DotHaloMesh;

	/** Camera-facing disc of the end dot centre (transient; null without the dot material). */
	UPROPERTY(Transient)
	TObjectPtr<UStaticMeshComponent> DotMesh;

	/** Dynamic instance of the laser material on the glow plane (null without a material). */
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> IndicatorMaterialInstance;

	/** Dynamic instance of the laser material on the core plane. */
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> CoreMaterialInstance;

	/** Dynamic instances of the dot material on the halo and the centre. */
	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DotHaloMaterialInstance;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DotMaterialInstance;
};
