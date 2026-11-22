// Rogue Rigs - light aim assist of the miner's shots (task-463): predicts what a shot hits first and turns it a few degrees toward a robot.

#pragma once

#include "CoreMinimal.h"
#include "CollisionQueryParams.h"
#include "CollisionShape.h"

class AActor;
class ARRArenaGrid;
class ARREnemy;
class UWorld;

/**
 * Light aim assist (task-463, owner 2026-11-06, values provisional). Stateless helpers used by ARRWeapon::FireOnce:
 * - PredictFirstHit sweeps the real shot (its capsule, its collision responses, from the miner axis to the Muzzle then along the
 *   direction up to Range) and says what it meets first: a living robot, a barrel cell, another block (rock, ore, wall) or nothing.
 * - FindAssistedDirection: when the straight shot meets a rock-like block or nothing, picks among the targets within Range, within
 *   the angle FAssistAngle::MaxDegAt gives for their distance (2D, from the Muzzle; task-587) of the shot direction, the one
 *   needing the smallest turn whose own turned shot meets it first (so a rock or another object in the way, with the real shot
 *   width, rules it out); the shot then aims at the point of its outline nearest the raw shot line, moved EdgeInset uu toward
 *   its centre (task-588 Q2, EdgeAimPoint / EdgeAimPointBox: a shot to the right of a target hits its right side just inside).
 *   Targets (task-589 Q3, owner 2026-11-22): living robots (hit capsule), barrels and special barrels (barrel collision, round),
 *   black boxes (their 2 x 2 cell square); no priority between them. Armored crates, rare ore veins, the console and chests are
 *   never targets. A shot whose straight path already meets a target first is never turned.
 * The aim assist never moves the miner's aim or its laser (task-588): only the bullets turn.
 */
namespace RRAimAssist
{
	/** What a shot meets first along its path. */
	enum class EFirstHit : uint8
	{
		Nothing,
		Robot,
		/** A barrel or a special barrel cell. */
		Barrel,
		/** A black box cell (task-589). */
		BlackBox,
		/** Any other block (rock, ore, wall, armored crate). */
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

		/** Largest turn in degrees toward a target Distance uu (2D) from the Muzzle, for a shot of Range uu; 0 when off. */
		ROGUERIGS_API float MaxDegAt(double Distance, double Range) const;
	};

	/**
	 * task-588 Q2 (owner 2026-11-22, provisional): point a shot aims at on a robot whose hit capsule has Centre and Radius (2D),
	 * from Near, the point the player aimed at. Near itself when it lies at least Inset inside the outline; else the outline point
	 * nearest Near moved Inset toward Centre (Centre when Radius <= Inset or Near is on the axis). Z = Centre.Z.
	 */
	ROGUERIGS_API FVector EdgeAimPoint(const FVector& Centre, float Radius, const FVector& Near, float Inset);

	/**
	 * task-589: the same rule on a square of HalfSize (2D, axes X and Y of the frame of Centre: the grid frame): Near itself when it
	 * lies at least Inset inside every side; else the outline point P nearest Near moved Inset toward Centre (P + Inset * dir(Centre - P),
	 * owner Q2 of task-588; Centre when HalfSize <= Inset). Z = Centre.Z.
	 */
	ROGUERIGS_API FVector EdgeAimPointBox(const FVector& Centre, float HalfSize, const FVector& Near, float Inset);

	/** Target chosen by the assist: a robot, or a barrel / black box cell of Grid (Robot null). */
	struct FAssistTarget
	{
		const ARREnemy* Robot = nullptr;
		EFirstHit Kind = EFirstHit::Nothing;
		/** Barrel cell, or the min cell of a black box; (-1, -1) for a robot. */
		FIntPoint Cell = FIntPoint(INDEX_NONE, INDEX_NONE);
	};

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

		/** Arena grid whose barrels and black boxes are targets too (task-589); null: robots only. */
		const ARRArenaGrid* Grid = nullptr;
	};

	/** First thing the shot of Query meets flying along Direction (flat); OutRobot set when it is a robot, OutCell the grid cell hit when it is a cell. */
	ROGUERIGS_API EFirstHit PredictFirstHit(const UWorld& World, const FShotQuery& Query, const FVector& Direction, const ARREnemy** OutRobot = nullptr,
		FIntPoint* OutCell = nullptr);

	/**
	 * Direction of an assisted shot. Returns false (OutDirection = ShotDirection) when Angle is off, when the straight shot meets a
	 * robot, a barrel or a black box first, or when no target qualifies (a target qualifies within Angle.MaxDegAt(the distance of its
	 * centre, Query.Range)). True: OutDirection points flat, from Query.Origin, at the edge aim point of the chosen target from the
	 * point of the shot line nearest its centre (task-588 Q2); OutTarget is the target.
	 */
	ROGUERIGS_API bool FindAssistedDirection(const UWorld& World, const FShotQuery& Query, const FVector& ShotDirection, const FAssistAngle& Angle,
		float EdgeInset, FVector& OutDirection, FAssistTarget* OutTarget = nullptr);
}
