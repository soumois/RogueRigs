// Rogue Rigs - carbine: an automatic weapon firing one slow, heavy, piercing bullet at a time toward the aim.

#pragma once

#include "CoreMinimal.h"
#include "Weapons/RRWeapon.h"
#include "RRCarbine.generated.h"

/**
 * Carbine (task-599, carbine gdd, sys-weapons). An auto weapon like the burst rifle: same weapon ASC, attributes, magazine, reload and
 * auto-fire, all from its CSV row Carbine (BurstCount 1: one bullet per shot at its slow FireRate, small magazine, heavy Damage, high
 * Pierce, no spread, the rifle's light aim assist). Fires through ARRWeapon::FireOnce: one ProjectileClass bullet from the shown hand
 * weapon's Muzzle (GetShotPlacement), MaxHits = GetPierceCount, stopped by rock. No hand socket: it is not shown in the hand. Usable
 * natively (ProjectileClass ARRCarbineBullet, no mesh): the native miner catalogue lists it; subclass in Blueprint (BP_Carbine) for
 * the bullet Blueprint with its tracer look.
 */
UCLASS(Blueprintable)
class ROGUERIGS_API ARRCarbine : public ARRWeapon
{
	GENERATED_BODY()

public:
	/** Sets StatsRowName to Carbine and ProjectileClass to ARRCarbineBullet. */
	ARRCarbine(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());
};
