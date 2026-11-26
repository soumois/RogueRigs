// Rogue Rigs - grenade: a click weapon that throws a grenade on an arc to the aimed spot, where it explodes in a radius.

#pragma once

#include "CoreMinimal.h"
#include "Projectiles/RRGrenadeThrow.h"
#include "Weapons/RRClickWeapon.h"
#include "RRGrenadeWeapon.generated.h"

class ARRGrenadeShell;

/**
 * Grenade (task-598, grenade gdd): a click weapon (ARRClickWeapon: charges = MagazineSize, one recharge at a time over ReloadTime)
 * whose CSV row is Grenade. One press throws one GrenadeClass shell (ComputeThrow): the aimed spot is the mouse aim point (gamepad:
 * Range ahead along the aim), capped at Range from the miner; when a block (rock, ore, barrel) lies on the line from the miner to that
 * spot (ARRArenaGrid::GetClearDistance) the grenade lands BlockStopMargin before that block instead (no shot passes over a rock block).
 * The shell leaves the shot origin (GetShotPlacement, the hand Muzzle), flies a parabola of apex ApexHeight to the landing point on
 * the floor (LandingHeight above it) at the horizontal speed ProjectileSpeed (at least MinFlightTime), and explodes there: weapon
 * Damage on every robot within Radius (crit per robot), the same Damage as shot damage on barrels, never the miner, no block broken
 * (ARRGrenadeShell). Subclass in Blueprint to set GrenadeClass to the grenade Blueprint (placeholder sphere).
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRGrenadeWeapon : public ARRClickWeapon
{
	GENERATED_BODY()

public:
	/** StatsRowName Grenade, GrenadeClass the native ARRGrenadeShell (no visible mesh). */
	ARRGrenadeWeapon(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	/**
	 * Throw of a press now: OutStart (shot origin), OutLanding (explosion centre on the floor), bOutStoppedOnBlock (true when a block
	 * on the throw line moved the landing point closer than the aimed spot). False without a world.
	 */
	bool ComputeThrow(FVector& OutStart, FVector& OutLanding, bool& bOutStoppedOnBlock) const;

	/** Flight time of a throw from Start to Landing: horizontal distance / ProjectileSpeed, at least MinFlightTime. */
	float GetFlightTimeFor(const FVector& InStart, const FVector& InLanding) const;

	/** Last grenade thrown (null before the first or once it exploded). */
	ARRGrenadeShell* GetLastGrenade() const { return LastGrenade.Get(); }

	/** Throw shape of this weapon (ApexHeight, MinFlightTime, BlockStopMargin, LandingHeight) for RRGrenadeThrow. */
	FRRGrenadeThrowShape GetThrowShape() const;

	/** Grenade thrown by each press. */
	TSubclassOf<ARRGrenadeShell> GetGrenadeClass() const { return GrenadeClass; }

protected:
	/** Throws one grenade (ComputeThrow, spawn, launch, shot sound). False when the throw cannot be made (no class, speed or range). */
	virtual bool ActivateClick() override;

	/** Grenade spawned per throw. A Blueprint of ARRGrenadeShell with the placeholder sphere. */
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
};
