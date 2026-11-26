// Rogue Rigs - flame cone: the shared rule of the flame weapons (flamethrower, later the flame turret): which robots a flat cone reaches, and one damage tick on them.

#pragma once

#include "CoreMinimal.h"
#include "GameplayEffectTypes.h"

class ARRArenaGrid;
class ARREnemy;
class UWorld;

/**
 * One flame cone on the XY plane (task-601, sys-weapons). Apex: Origin (the Muzzle). Axis: Direction (flattened and normalized by
 * RRFlameCone functions). Reach: Range uu from the apex. Opening: HalfAngleDeg on each side of the axis. SightOrigin: where the rock
 * check starts (the miner axis for a miner weapon, so a rock between the miner and the Muzzle also blocks; the apex otherwise).
 */
struct FRRFlameCone
{
	/** Cone apex in world space (Muzzle). */
	FVector Origin = FVector::ZeroVector;

	/** Start of the grid line-of-sight check to each robot. */
	FVector SightOrigin = FVector::ZeroVector;

	/** Cone axis (only its XY part is used). */
	FVector Direction = FVector::ForwardVector;

	/** Reach from the apex in uu. */
	float Range = 0.f;

	/** Half opening angle in degrees. */
	float HalfAngleDeg = 0.f;
};

/**
 * Flame cone rule, shared by every flame weapon (task-601 flamethrower; task-602 flame turret reuses it). A robot is inside when its
 * hit body (a disc of Radius around its centre, 2D) touches the cone: its centre is at most Range + Radius from the apex and its
 * direction is within HalfAngleDeg + the angle its body covers seen from the apex (asin(Radius / distance)); a robot overlapping the
 * apex is always inside. A robot is reached when it is inside, alive, not pooled idle, and no block cell lies between SightOrigin and
 * it (ARRArenaGrid::HasLineOfSight; no grid = no rock check). No pierce limit: every reached robot is hit. No lasting effect: a robot
 * is hit only by the ticks fired while it is reached (no burn).
 */
namespace RRFlameCone
{
	/** True when a body of Radius uu centred at Point (2D) touches Cone. */
	ROGUERIGS_API bool Touches(const FRRFlameCone& Cone, const FVector& Point, float Radius);

	/** Hit radius of a robot for the cone test: its hit capsule radius, else its body radius. */
	ROGUERIGS_API float GetRobotRadius(const ARREnemy* Robot);

	/** Every robot of World reached by Cone now (see the namespace comment); Grid null = no rock check. */
	ROGUERIGS_API TArray<ARREnemy*> FindTargets(const UWorld* World, const FRRFlameCone& Cone, const ARRArenaGrid* Grid);

	/**
	 * One damage tick: Spec applied once to each of Targets (the damage execution rolls the crit per robot), each robot's hit direction
	 * recorded from Origin first (death debris fly away from the flame). Returns the number of robots hit (0 with an invalid Spec).
	 */
	ROGUERIGS_API int32 ApplyTick(const TArray<ARREnemy*>& Targets, const FGameplayEffectSpecHandle& Spec, const FVector& Origin);
}
