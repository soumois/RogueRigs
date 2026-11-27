// Rogue Rigs - grenade launcher: an automatic weapon that lobs the grenade of the grenade weapon toward the aimed spot, weaker than it.

#pragma once

#include "CoreMinimal.h"
#include "Projectiles/RRGrenadeThrow.h"
#include "Weapons/RRWeapon.h"
#include "RRGrenadeLauncher.generated.h"

class ARRGrenadeShell;

/**
 * Grenade launcher (task-603, grenade-launcher gdd, sys-weapons). An auto weapon with its own CSV row GrenadeLauncher: same weapon
 * ASC, attributes, magazine, reload and auto-fire as the burst rifle (FireRate shots per second, one round each, then the reload).
 * Each auto-fire shot throws one GrenadeClass shell with the grenade's throw rules (RRGrenadeThrow, task-598): the aimed spot is the
 * mouse aim point (gamepad: Range ahead along the aim), capped at Range; the first block on the line stops it BlockStopMargin in
 * front; the shell leaves the shot origin (GetShotPlacement, the hand Muzzle) on an arc of apex ApexHeight at the horizontal speed
 * ProjectileSpeed and explodes on landing like the grenade (ARRGrenadeShell: weapon Damage on every robot within the CSV Radius,
 * crit per robot, the same Damage as shot damage on barrels, never the miner, no block broken). No muzzle flash; shot sound
 * Shot.GrenadeLauncher. Subclass in Blueprint to set GrenadeClass to the tinted placeholder grenade.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRGrenadeLauncher : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName GrenadeLauncher, GrenadeClass the native ARRGrenadeShell (no visible mesh), no projectile, no muzzle flash. */
	ARRGrenadeLauncher(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Throw of a shot fired now: OutStart (shot origin), OutLanding (explosion centre on the floor), bOutStoppedOnBlock (true when a
	 * block on the throw line moved the landing point closer than the aimed spot). False without a world.
	 */
	bool ComputeThrow(FVector& OutStart, FVector& OutLanding, bool& bOutStoppedOnBlock) const;

	/** Ground aim zone landing circle (task-614): the landing point of ComputeThrow (a shot fired now) brought down to the floor. */
	virtual bool GetGroundAimLanding(FVector& OutLanding) const override;

	/** Throw shape of this weapon (ApexHeight, MinFlightTime, BlockStopMargin, LandingHeight). */
	FRRGrenadeThrowShape GetThrowShape() const;

	/** Last grenade thrown (null before the first or once it exploded). */
	ARRGrenadeShell* GetLastGrenade() const { return LastGrenade.Get(); }

	/** Grenades thrown since acquisition. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Grenade")
	int32 GetThrowCount() const { return ThrowCount; }

	/** Grenade thrown by each shot. */
	TSubclassOf<ARRGrenadeShell> GetGrenadeClass() const { return GrenadeClass; }

protected:
	/** One auto-fire shot: throws one grenade (ComputeThrow, spawn, launch, shot sound); skipped (logged) without class, speed or range. */
	virtual void FireOnce() override;

	/** Grenade spawned per shot. A Blueprint of ARRGrenadeShell with the tinted placeholder sphere. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade")
	TSubclassOf<ARRGrenadeShell> GrenadeClass;

	/** Height of the arc apex above the straight line from the hand to the landing point (uu). Same as the grenade, task-603. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float ApexHeight = 220.f;

	/** Shortest flight (s), so a throw at the miner's feet still shows an arc. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float MinFlightTime = 0.25f;

	/** Distance (uu) kept from the face of the block that stops a throw. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float BlockStopMargin = 15.f;

	/** Height (uu) of the landing point above the floor. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float LandingHeight = 15.f;

	/** Last grenade thrown. */
	TWeakObjectPtr<ARRGrenadeShell> LastGrenade;

	/** Grenades thrown since acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Grenade")
	int32 ThrowCount = 0;
};
