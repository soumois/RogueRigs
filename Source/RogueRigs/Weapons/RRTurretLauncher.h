// Rogue Rigs - turret launcher: a click weapon whose magazine is turret charges; its click places a turret on the aimed floor cell, charges recharge one at a time.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRClickWeapon.h"
#include "RRTurretLauncher.generated.h"

class ARRArenaGrid;
class ARRTurret;

/** Fired after a turret was placed and initialized. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FRROnTurretPlacedSignature, ARRTurret*, Turret);

/**
 * Turret launcher (turret gdd, sys-weapons). A click weapon of the miner (ARRClickWeapon, task-596; in ARRMiner::GetWeapons, so
 * all-weapon and targeted upgrades reach it), CSV row TurretLauncher. It never auto-fires: the player places a turret with its click
 * (left or right by acquisition order, ARRMiner::UseClickWeapon), never automatically. Charges, their recharge and the
 * OnClickChargesChanged event come from ARRClickWeapon. TryPlaceTurret (= UseClick) spends one charge and spawns TurretClass on the
 * placement cell (FindPlacementLocation), which copies the launcher's stats (ARRTurret::InitFromLauncher). No cap on active turrets. ProjectileClass (native default ARRTurretBullet) is the turrets' bullet. Subclass in Blueprint for
 * the mesh, the turret Blueprint and the bullet Blueprint.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRTurretLauncher : public ARRClickWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName TurretLauncher, TurretClass ARRTurret, ProjectileClass ARRTurretBullet; ticks (recharge, ARRClickWeapon); no auto-fire. */
	ARRTurretLauncher(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Places a turret if a charge is ready (UseClick): finds the placement location, spawns TurretClass there (facing the aim; owner:
	 * this launcher, instigator: the miner), initializes it from this launcher, spends one charge, starts the recharge if none runs,
	 * broadcasts OnClickChargesChanged and OnTurretPlaced. Returns the turret, or null (no charge, no TurretClass, no placement,
	 * spawn failure; nothing spent).
	 */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Turret")
	ARRTurret* TryPlaceTurret();

	/**
	 * Placement of the next turret: the floor cell under the aimed point (the mouse cursor point with mouse aim, clamped to
	 * PlacementMaxDistance; else PlacementDistance ahead of the miner along the aim) when it is floor and in grid line of sight
	 * from the miner; otherwise the floor cell in line of sight sampled along the aim (every half cell from the miner up to
	 * PlacementMaxDistance) nearest to that point. Spacing (task-051-01): when that cell is closer than TurretMinSpacing (2D) to
	 * a standing turret, the nearest floor cell in line of sight, within PlacementMaxDistance of the miner and at least
	 * TurretMinSpacing from every standing turret is used instead (FindSpacedCell); if none, the cell is kept. Out: the cell
	 * center on the floor top. Without a grid: the aimed point at the miner's feet (no spacing). False when no cell qualifies.
	 */
	bool FindPlacementLocation(FVector& OutLocation) const;

	/** Lifetime of the turrets placed now, in seconds (CSV constant TurretLifetime). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Turret")
	float GetTurretLifetime() const { return TurretLifetime; }

	/** Turrets placed since BeginPlay. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Turret")
	int32 GetTurretsPlaced() const { return TurretsPlaced; }

	/** Broadcast after each placement. */
	UPROPERTY(BlueprintAssignable, Category = "Weapon|Turret")
	FRROnTurretPlacedSignature OnTurretPlaced;

protected:
	/** Copies the base columns, then TurretLifetime. */
	virtual void ApplyStatsRow(const FRRWeaponStatsRow& Row) override;

	/** The click of the launcher: places a turret (PlaceTurretNow); false when none was placed (nothing spent). */
	virtual bool ActivateClick() override;

	/** Broadcasts OnTurretPlaced for the turret just placed. */
	virtual void HandleClickUsed() override;

	/** Spawns and initializes a turret on the placement cell (no charge spent here); null when none was placed. */
	ARRTurret* PlaceTurretNow();

	/** Arena grid of the miner, or the first of the world. */
	ARRArenaGrid* GetGrid() const;

	/**
	 * Spacing step of FindPlacementLocation. When InOutLocation is closer than TurretMinSpacing (2D) to a standing turret
	 * (any ARRTurret not being destroyed), replaces it by the center of the floor cell nearest to it (2D) that is within
	 * MaxDistance of Origin, in grid line of sight from Origin and at least TurretMinSpacing from every standing turret.
	 * Returns false (InOutLocation untouched) when no turret is too close or no cell qualifies.
	 */
	bool FindSpacedCell(const ARRArenaGrid& Grid, const FVector& Origin, float MaxDistance, FVector& InOutLocation) const;

	/** Turret spawned by TryPlaceTurret (a Blueprint of ARRTurret for the mesh). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Turret")
	TSubclassOf<ARRTurret> TurretClass;

	/** Distance of the aimed point ahead of the miner along the aim when aiming with a stick (no cursor point), in uu. Provisional. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Turret", meta = (ClampMin = 0, Units = "cm"))
	float PlacementDistance = 200.f;

	/** Farthest placement from the miner along the aim, in uu (task-024-03: 400). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Turret", meta = (ClampMin = 0, Units = "cm"))
	float PlacementMaxDistance = 400.f;

	/** Minimum 2D distance between a new turret and every standing turret, in uu (task-051-01: 100); 0 disables the spacing. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Turret", meta = (ClampMin = 0, Units = "cm"))
	float TurretMinSpacing = 100.f;

	/** Turret lifetime in seconds, copied from the CSV at acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Turret")
	float TurretLifetime = 0.f;

	/** Turrets placed since BeginPlay. */
	int32 TurretsPlaced = 0;

	/** Turret placed by the running click (ActivateClick), broadcast by HandleClickUsed. */
	UPROPERTY(Transient)
	TObjectPtr<ARRTurret> LastPlacedTurret;
};
