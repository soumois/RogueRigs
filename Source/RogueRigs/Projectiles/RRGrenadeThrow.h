// Rogue Rigs - grenade throw: the landing point, flight time and launch of a grenade shell, shared by the grenade and the grenade launcher.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"

class AActor;
class APawn;
class ARRArenaGrid;
class ARRGrenadeShell;
class ARRMiner;

/** Shape of a throw: arc apex, shortest flight, distance kept from a stopping block, landing height above the floor (uu, s). */
struct FRRGrenadeThrowShape
{
	/** Height of the arc apex above the straight line from the hand to the landing point. */
	float ApexHeight = 220.f;

	/** Shortest flight, so a throw at the miner's feet still shows an arc. */
	float MinFlightTime = 0.25f;

	/** Distance kept from the face of the block that stops a throw. */
	float BlockStopMargin = 15.f;

	/** Height of the landing point above the floor. */
	float LandingHeight = 15.f;
};

/**
 * Throw rules of the grenade (task-598) reused by the grenade launcher (task-603): the aimed spot is the miner's mouse aim point
 * (gamepad: the virtual cursor along the aim, ARRMiner::GetStickAimDistance, task-616 Q7; Range ahead without either, e.g. rr.Debug.Aim),
 * capped at Range from the miner; the first block (rock, ore, barrel) on the line from the miner
 * to that spot (ARRArenaGrid::GetClearDistance) moves the landing BlockStopMargin in front of it (no shot passes over a rock block).
 */
namespace RRGrenadeThrow
{
	/**
	 * Landing point on the floor (FloorZ + Shape.LandingHeight) of a throw from Origin (the miner location) along Aim (flattened)
	 * toward Miner's mouse aim point, at most Range away; bOutStoppedOnBlock is true when a block of Miner's grid moved it closer.
	 * Miner may be null (Range ahead, no block test).
	 */
	ROGUERIGS_API FVector ComputeLanding(const ARRMiner* Miner, const FVector& Origin, const FVector& Aim, float Range, double FloorZ,
		const FRRGrenadeThrowShape& Shape, bool& bOutStoppedOnBlock);

	/** Flight time from Start to Landing: horizontal distance / ProjectileSpeed (0 when not positive), at least Shape.MinFlightTime. */
	ROGUERIGS_API float GetFlightTime(const FVector& Start, const FVector& Landing, float ProjectileSpeed, const FRRGrenadeThrowShape& Shape);

	/**
	 * Spawns one ShellClass at Start (Owner, Instigator) and launches it to Landing (GetFlightTime, Shape.ApexHeight) with Spec on
	 * robots and BlockDamage on barrels within Radius. Null when the world, the class or the spawn is missing.
	 */
	ROGUERIGS_API ARRGrenadeShell* SpawnAndLaunch(AActor* Owner, APawn* Instigator, TSubclassOf<ARRGrenadeShell> ShellClass, const FVector& Start,
		const FVector& Landing, float ProjectileSpeed, const FRRGrenadeThrowShape& Shape, const FGameplayEffectSpecHandle& Spec, float Radius,
		float BlockDamage, ARRArenaGrid* Grid);
}
