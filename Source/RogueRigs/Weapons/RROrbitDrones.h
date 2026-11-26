// Rogue Rigs - orbit drones: a passive weapon; drones circle the miner and damage the robots they touch.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRWeapon.h"
#include "RROrbitDrones.generated.h"

class ARREnemy;
class UMaterialInterface;
class UStaticMesh;
class UStaticMeshComponent;

/**
 * Orbit drones (task-604, orbit-drones gdd, sys-weapons). A passive weapon with its own CSV row OrbitDrones: same weapon ASC and
 * attributes as the other weapons, but it never fires (no projectile, no auto-fire shot, no muzzle flash, no shot sound, no reload).
 * Drones: their count is the MagazineSize attribute rounded down (CSV MagazineSize, magazine-size upgrades add drones); they are
 * evenly spaced on a circle of the CSV Radius (orbit radius) around the owning miner's axis, DroneHeight above the floor under him,
 * and turn one full circle every OrbitPeriod seconds (counter-clockwise seen from above), following him every frame (after physics).
 * Touch: a living robot whose hit body (2D disc, RRFlameCone::GetRobotRadius) is within TouchRadius of a drone centre (2D, height
 * ignored) takes one application of the weapon damage spec (crit rolled per hit by the damage execution), hit direction from the
 * drone; the same drone hits the same robot at most once per hit interval = 1 / FireRate attribute (FireRate upgrades shorten it).
 * Drones are bodies, not shots: no rock sight check, no collision, they fly over the blocks and are never hit or blocked. The ammo
 * shown on the HUD stays full (drones / drones). Targeted upgrade cards: Damage, FireRate, CritChance, CritDamage and MagazineSize
 * only (UsesUpgradeStat: no reload or pierce card). Look: one DroneMesh component per drone (DroneMaterial, DroneScale, no collision,
 * no shadow), placed in world space; BP_OrbitDrones sets the placeholder shape.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARROrbitDrones : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName OrbitDrones, no projectile, no muzzle flash, no shot sound, no auto-fire; ticks after physics. */
	ARROrbitDrones(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** ARRWeapon acquisition, then the drones are placed at once (no auto-fire is started). */
	virtual bool Acquire(ARRMiner* InOwnerMiner) override;

	/** Damage, FireRate, CritChance, CritDamage and MagazineSize: the stats that change the drones. */
	virtual bool UsesUpgradeStat(ERRUpgradeStat Stat) const override;

	/** Drones now: the MagazineSize attribute rounded down (at least 0). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	int32 GetDroneCount() const { return GetMagazineRounds(); }

	/** Orbit radius in uu (CSV Radius). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetOrbitRadius() const { return AreaRadius; }

	/** Seconds per full turn. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetOrbitPeriod() const { return OrbitPeriod; }

	/** Touch radius of a drone in uu (2D). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetTouchRadius() const { return TouchRadius; }

	/** Height of the drones above the floor under the miner, in uu. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetDroneHeight() const { return DroneHeight; }

	/** Shortest time in seconds between two hits of one drone on one robot: 1 / FireRate attribute (0 when FireRate <= 0: no hit). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetHitInterval() const;

	/** Current orbit angle of drone 0 in degrees, in [0, 360). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	float GetOrbitAngleDeg() const { return OrbitAngleDeg; }

	/** World location of drone Index now (orbit centre: the miner axis, else this actor), ZeroVector for an index out of range. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	FVector GetDroneLocation(int32 Index) const;

	/** Robot hits since acquisition (one per drone touch that dealt damage). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Drones")
	int32 GetHitCount() const { return DroneHitCount; }

	/** Drone look components, one per drone (empty without DroneMesh). */
	const TArray<TObjectPtr<UStaticMeshComponent>>& GetDroneMeshes() const { return DroneMeshes; }

	/** Placeholder drone mesh (null = no visible drones). */
	UStaticMesh* GetDroneMesh() const { return DroneMesh; }

	/** Material of the drone meshes (null = mesh default). */
	UMaterialInterface* GetDroneMaterial() const { return DroneMaterial; }

protected:
	/** Turns the orbit by DeltaSeconds, places the drones and applies their touches. */
	virtual void Tick(float DeltaSeconds) override;

	/** Never fires (passive). */
	virtual void FireOnce() override {}

	/** Orbit centre on the floor plane at drone height: the miner axis at floor + DroneHeight, else this actor's location. */
	FVector GetOrbitCentre() const;

	/** Keeps one look component and one hit memory per drone; refills the HUD ammo to the drone count. */
	void SyncDroneCount();

	/** Moves the look components onto the drone locations. */
	void PlaceDroneMeshes();

	/** Applies the touches of every drone (see the class comment). */
	void ApplyTouches();

	/** Seconds per full turn (task-604 Q1, provisional, owner 2026-11-26: 2). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones", meta = (ClampMin = "0.1", Units = "s"))
	float OrbitPeriod = 2.f;

	/** Touch radius of a drone in uu, 2D (task-604 Q1, provisional, owner 2026-11-26: 30). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones", meta = (ClampMin = "0", Units = "cm"))
	float TouchRadius = 30.f;

	/** Height of the drones above the floor under the miner, in uu (visual only: touches are 2D). Above the grid BlockHeight (153) so they read as flying over the rocks. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones", meta = (ClampMin = "0", Units = "cm"))
	float DroneHeight = 170.f;

	/** Placeholder drone mesh, one component per drone (BP_OrbitDrones sets a simple engine shape). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones")
	TObjectPtr<UStaticMesh> DroneMesh;

	/** Material of the drone meshes (null = mesh default). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones")
	TObjectPtr<UMaterialInterface> DroneMaterial;

	/** World scale of each drone mesh. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Drones")
	FVector DroneScale = FVector(0.5f, 0.5f, 0.2f);

	/** Orbit angle of drone 0 in degrees. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Drones")
	float OrbitAngleDeg = 0.f;

	/** Robot hits since acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Drones")
	int32 DroneHitCount = 0;

	/** Look components, one per drone. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UStaticMeshComponent>> DroneMeshes;

	/** Per drone: world time of its last hit on each robot. */
	TArray<TMap<TWeakObjectPtr<ARREnemy>, double>> LastHitTimes;

	/** True once Acquire succeeded (no drone before). */
	bool bAcquired = false;
};
