// Rogue Rigs - flamethrower: an automatic weapon spraying a short flame cone toward the aim that damages every robot inside.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRFlameCone.h"
#include "Weapons/RRWeapon.h"
#include "RRFlamethrower.generated.h"

class ARRArenaGrid;
class UMaterialInterface;
class URRFlameLookComponent;

/**
 * Flamethrower (task-601, flamethrower gdd, sys-weapons). An auto weapon with its own CSV row Flamethrower: same weapon ASC,
 * attributes, magazine, reload and auto-fire as the burst rifle. Each auto-fire shot is one flame tick (FireRate ticks per second, one
 * round each, so the magazine is spent in ticks, then the reload): the cone (RRFlameCone) has its apex at the shot origin of ARRWeapon
 * (the hand weapon Muzzle, GetShotPlacement), its axis along the miner's aim (GetAimDirection, no spread, no aim assist), reach the
 * CSV Range and half opening the CSV SpreadDeg; every robot inside with no rock block between (sight from the miner axis when the
 * shot is swept from it, else from the apex) takes one application of the damage spec (crit rolled per robot), no pierce limit, no
 * projectile, no lasting burn. No muzzle flash and no shot sound (the flame look replaces them). Look: FlameLook (URRFlameLookComponent)
 * follows the cone every frame and sprays while the auto-fire fires and does not reload; BP_Flamethrower sets FlameMaterial, given to
 * the look at BeginPlay.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRFlamethrower : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** Sets StatsRowName to Flamethrower, no projectile, no muzzle flash, no shot sound; creates FlameLook; ticks after physics. */
	ARRFlamethrower(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/** The flame cone of a tick fired now (apex, sight origin, axis, CSV Range and SpreadDeg). */
	FRRFlameCone GetFlameCone() const;

	/** Robots a tick fired now would hit. */
	UFUNCTION(BlueprintCallable, Category = "Weapon|Flame")
	TArray<ARREnemy*> FindFlameTargets() const;

	/** Flame ticks fired since acquisition. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Flame")
	int32 GetTickCount() const { return FlameTickCount; }

	/** Robot hits since acquisition (one per robot per tick). */
	UFUNCTION(BlueprintPure, Category = "Weapon|Flame")
	int32 GetHitCount() const { return FlameHitCount; }

	/** True while the flame is on: the auto-fire fires and does not reload. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Flame")
	bool IsSpraying() const;

	/** Material given to the flame look at BeginPlay (null = mesh default). */
	UMaterialInterface* GetFlameMaterial() const { return FlameMaterial; }

	/** The placeholder flame look. */
	URRFlameLookComponent* GetFlameLook() const { return FlameLook; }

protected:
	/** Gives FlameMaterial to the flame look. */
	virtual void BeginPlay() override;

	/** Moves the flame look onto the current cone and turns it on or off. */
	virtual void Tick(float DeltaSeconds) override;

	/** One flame tick: the damage spec applied once to every FindFlameTargets robot. */
	virtual void FireOnce() override;

	/** Arena grid for the rock rule: the miner's, else the world's. */
	const ARRArenaGrid* GetGrid() const;

	/** Placeholder flame look (material set in BP_Flamethrower). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<URRFlameLookComponent> FlameLook;

	/** Material of the flame puffs (BP_Flamethrower: M_FlamePuff, colour from the puff age in per-instance custom data 0); None = mesh default. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Flame")
	TObjectPtr<UMaterialInterface> FlameMaterial;

	/** Flame ticks fired since acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Flame")
	int32 FlameTickCount = 0;

	/** Robot hits since acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Flame")
	int32 FlameHitCount = 0;
};
