// Rogue Rigs - light aim assist of the miner's shots (task-463): predicts what a shot hits first and turns it a few degrees toward a robot.

#pragma once

#include "CoreMinimal.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"

class AActor;
class ARREnemy;
class UWorld;

/**
 * Light aim assist (task-463, owner 2026-11-06, values provisional). Stateless helpers used by ARRWeapon::FireOnce:
 * - PredictFirstHit sweeps the real shot (its capsule, its collision responses, from the miner axis to the Muzzle then along the
 *   direction up to Range) and says what it meets first: a living robot, a barrel cell, another block (rock, ore, wall) or nothing.
 * - FindAssistedDirection: when the straight shot meets a block or nothing, picks among the living robots within Range, within
 *   the angle FAssistAngle::MaxDegAt gives for their distance (2D, from the Muzzle; task-587) of the shot direction, the one
 *   needing the smallest turn whose own turned shot meets a robot first (so a rock or a barrel in the way, with the real shot
 *   width, rules it out); the shot then aims at the point of its hit capsule outline nearest the raw shot line, moved EdgeInset uu
 *   toward its centre (task-588 Q2, EdgeAimPoint: a shot to the right of a robot hits its right side just inside the edge).
 *   A shot whose straight path meets a robot or a barrel first is never turned; barrels never attract a shot.
 * The aim assist never moves the miner's aim or its laser (task-588): only the bullets turn.
 */
namespace RRAimAssist
{
	/** What a shot meets first along its path. */
	enum class EFirstHit : uint8
	{
		Nothing,
		Robot,
		Barrel,
		Block
	};

	/**
	 * Largest turn of the assist by target distance (task-587 Q1, CSV columns AimAssistDeg, AimAssistFarDeg, AimAssistNearDistance):
	 * NearDeg up to NearDistance from the Muzzle, then linear to FarDeg at the shot Range. The same angle bounds the search cone and
	 * the deflection. NearDeg <= 0 = no assist.
	 */
	struct FAssistAngle
	{
		float NearDeg = 0.f;
		float FarDeg = 0.f;
		float NearDistance = 0.f;

		bool IsOn() const { return NearDeg > 0.f; }

		/** Largest turn in degrees toward a robot Distance uu (2D) from the Muzzle, for a shot of Range uu; 0 when off. */
		ROGUERIGS_API float MaxDegAt(double Distance, double Range) const;
	};

	/**
	 * task-588 Q2 (owner 2026-11-22, provisional): point a shot aims at on a robot whose hit capsule has Centre and Radius (2D),
	 * from Near, the point the player aimed at. Near itself when it lies at least Inset inside the outline; else the outline point
	 * nearest Near moved Inset toward Centre (Centre when Radius <= Inset or Near is on the axis). Z = Centre.Z.
	 */
	ROGUERIGS_API FVector EdgeAimPoint(const FVector& Centre, float Radius, const FVector& Near, float Inset);

	/** Geometry of one shot as fired (ARRWeapon::GetShotPlacement and the projectile class). */
	struct FShotQuery
	{
		/** Projectile spawn point, swept to Origin first when bSweepFromMiner. */
		FVector SweepStart = FVector::ZeroVector;
		bool bSweepFromMiner = false;

		/** Flight start (the Muzzle). */
		FVector Origin = FVector::ZeroVector;

		/** Projectile capsule (vertical): radius and half height (>= radius). */
		float Radius = 0.f;
		float HalfHeight = 0.f;

		/** Flight length in uu from Origin. */
		float Range = 0.f;

		/** Collision responses of the projectile capsule (its default object), so the sweep meets what the shot meets. */
		FCollisionResponseParams Responses;

		/** Actors the shot ignores (weapon, miner, instigator). */
		TArray<const AActor*, TInlineAllocator<4>> IgnoredActors;
	};

	/** First thing the shot of Query meets flying along Direction (flat); OutRobot set when it is a robot. */
	ROGUERIGS_API EFirstHit PredictFirstHit(const UWorld& World, const FShotQuery& Query, const FVector& Direction, const ARREnemy** OutRobot = nullptr);

	/**
	 * Direction of an assisted shot. Returns false (OutDirection = ShotDirection) when Angle is off, when the straight shot meets a
	 * robot or a barrel first, or when no robot qualifies (a robot qualifies within Angle.MaxDegAt(its distance, Query.Range)).
	 * True: OutDirection points flat, from Query.Origin, at EdgeAimPoint(chosen robot, the point of the shot line nearest its centre,
	 * EdgeInset) (task-588 Q2); OutTarget is the robot.
	 */
	ROGUERIGS_API bool FindAssistedDirection(const UWorld& World, const FShotQuery& Query, const FVector& ShotDirection, const FAssistAngle& Angle,
		float EdgeInset, FVector& OutDirection, const ARREnemy** OutTarget = nullptr);
}
