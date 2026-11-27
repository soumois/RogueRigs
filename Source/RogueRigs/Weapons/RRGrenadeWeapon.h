// Rogue Rigs - grenade: an automatic weapon that throws a grenade on an arc to the aimed spot, where it explodes in a radius.

#pragma once

#include "CoreMinimal.h"
#include "Projectiles/RRGrenadeThrow.h"
#include "Weapons/RRWeapon.h"
#include "RRGrenadeWeapon.generated.h"

class ARRGrenadeShell;

/**
 * Grenade (task-598, auto since task-613, grenade gdd): an auto weapon whose CSV row is Grenade, with the same weapon ASC, attributes,
 * magazine, reload and auto-fire as the other auto weapons (FireRate shots per second, one round each, then the reload; with
 * MagazineSize 1, one grenade then the reload). It is not a click weapon (task-613: no click binding, no click-weapon card filter).
 * Each auto-fire shot throws one GrenadeClass shell (ComputeThrow): the aimed spot is the mouse aim point (gamepad: Range ahead along
 * the aim), capped at Range from the miner; when a block (rock, ore, barrel) lies on the line from the miner to that spot
 * (ARRArenaGrid::GetClearDistance) the grenade lands BlockStopMargin before that block instead. The shell leaves the shot origin
 * (GetShotPlacement, the hand Muzzle), flies a parabola of apex ApexHeight to the landing point on the floor (LandingHeight above it)
 * at the horizontal speed ProjectileSpeed (at least MinFlightTime), and explodes there: weapon Damage on every robot within Radius
 * (crit per robot), the same Damage as shot damage on barrels, never the miner, no block broken (ARRGrenadeShell). No muzzle flash.
 * Subclass in Blueprint to set GrenadeClass to the grenade Blueprint.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRGrenadeWeapon : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName Grenade, GrenadeClass the native ARRGrenadeShell (no visible mesh), no projectile, no muzzle flash. */
	ARRGrenadeWeapon(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Throw of a shot fired now: OutStart (shot origin), OutLanding (explosion centre on the floor), bOutStoppedOnBlock (true when a
	 * block on the throw line moved the landing point closer than the aimed spot). False without a world.
	 */
	bool ComputeThrow(FVector& OutStart, FVector& OutLanding, bool& bOutStoppedOnBlock) const;

	/** Flight time of a throw from Start to Landing: horizontal distance / ProjectileSpeed, at least MinFlightTime. */
	float GetFlightTimeFor(const FVector& InStart, const FVector& InLanding) const;

	/** Last grenade thrown (null before the first or once it exploded). */
	ARRGrenadeShell* GetLastGrenade() const { return LastGrenade.Get(); }

	/** Grenades thrown since acquisition. */
	UFUNCTION(BlueprintPure, Category = "Weapon|Grenade")
	int32 GetThrowCount() const { return ThrowCount; }

	/** Ground aim zone landing circle (task-614): the landing point of ComputeThrow (a shot fired now) brought down to the floor. */
	virtual bool GetGroundAimLanding(FVector& OutLanding) const override;

	/** Throw shape of this weapon (ApexHeight, MinFlightTime, BlockStopMargin, LandingHeight) for RRGrenadeThrow. */
	FRRGrenadeThrowShape GetThrowShape() const;

	/** Grenade thrown by each shot. */
	TSubclassOf<ARRGrenadeShell> GetGrenadeClass() const { return GrenadeClass; }

protected:
	/** One auto-fire shot: throws one grenade (ComputeThrow, spawn, launch, shot sound); skipped (logged) without class, speed or range. */
	virtual void FireOnce() override;

	/** Grenade spawned per shot. A Blueprint of ARRGrenadeShell with the grenade mesh. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade")
	TSubclassOf<ARRGrenadeShell> GrenadeClass;

	/** Height of the arc apex above the straight line from the hand to the landing point (uu). Provisional, task-598. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float ApexHeight = 220.f;

	/** Shortest flight (s), so a throw at the miner's feet still shows an arc. Provisional, task-598. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float MinFlightTime = 0.25f;

	/** Distance (uu) kept from the face of the block that stops a throw: the grenade lands just in front of it. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float BlockStopMargin = 15.f;

	/** Height (uu) of the landing point above the floor (the grenade sphere rests on the floor). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Weapon|Grenade", meta = (ClampMin = "0"))
	float LandingHeight = 15.f;

	/** Last grenade thrown. */
	TWeakObjectPtr<ARRGrenadeShell> LastGrenade;

	/** Grenades thrown since acquisition. */
	UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Weapon|Grenade")
	int32 ThrowCount = 0;
};
