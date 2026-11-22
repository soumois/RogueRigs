// Rogue Rigs - light aim assist of the miner's shots (task-463): predicts what a shot hits first and turns it a few degrees toward a robot.

#include "Weapons/RRAimAssist.h"

#include "Components/CapsuleComponent.h"
#include "Enemies/RREnemy.h"
#include "Engine/OverlapResult.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "Projectiles/RRCollisionChannels.h"

namespace RRAimAssist
{
	namespace
	{
		/** Living robot whose hit capsule is HitComponent (the shape the shots hit), else null. */
		const ARREnemy* AsLivingRobot(const AActor* Actor, const UPrimitiveComponent* HitComponent)
		{
			const ARREnemy* Robot = Cast<ARREnemy>(Actor);
			if (!IsValid(Robot) || Robot->IsDead() || Robot->IsDeathPending() || HitComponent == nullptr || HitComponent != Robot->GetHitCapsule())
			{
				return nullptr;
			}
			return Robot;
		}

		/** First relevant hit of one capsule sweep from Start to End (Nothing when it meets nothing that counts). */
		EFirstHit SweepFirstHit(const UWorld& World, const FShotQuery& Query, const FVector& Start, const FVector& End, const ARREnemy** OutRobot, FIntPoint* OutCell)
		{
			const FCollisionShape Shape = FCollisionShape::MakeCapsule(Query.Radius, FMath::Max(Query.HalfHeight, Query.Radius));
			FCollisionQueryParams Params(SCENE_QUERY_STAT(RRAimAssist), /*bTraceComplex*/ false);
			for (const AActor* Ignored : Query.IgnoredActors)
			{
				Params.AddIgnoredActor(Ignored);
			}

			TArray<FHitResult> Hits;
			World.SweepMultiByChannel(Hits, Start, End, FQuat::Identity, RRCollisionChannels::Projectile, Shape, Params, Query.Responses);
			// Touches (robots) come before the blocking hit; sorted again so a start-penetrating hit (distance 0) is seen first.
			Hits.StableSort([](const FHitResult& A, const FHitResult& B) { return A.Distance < B.Distance; });

			for (const FHitResult& Hit : Hits)
			{
				if (const ARREnemy* Robot = AsLivingRobot(Hit.GetActor(), Hit.GetComponent()))
				{
					if (OutRobot)
					{
						*OutRobot = Robot;
					}
					return EFirstHit::Robot;
				}
				if (!Hit.bBlockingHit)
				{
					continue;
				}
				if (const ARRArenaGrid* Grid = Cast<ARRArenaGrid>(Hit.GetActor()))
				{
					const FIntPoint Cell = Grid->GetCellFromHit(Hit);
					const ERRCellType Type = Grid->GetCellType(Cell);
					if (Type == ERRCellType::Barrel || Type == ERRCellType::BlackBox)
					{
						if (OutCell)
						{
							*OutCell = Cell;
						}
						return Type == ERRCellType::Barrel ? EFirstHit::Barrel : EFirstHit::BlackBox;
					}
					if (!Grid->IsBlockCell(Cell))
					{
						// The floor slab under the capsule bottom (start penetration): not on the shot's way.
						continue;
					}
					if (OutCell)
					{
						*OutCell = Cell;
					}
				}
				return EFirstHit::Block;
			}
			return EFirstHit::Nothing;
		}

		/** A target within the cone, with the yaw turn it needs (to its centre) and the direction to its edge aim point. */
		struct FCandidate
		{
			FAssistTarget Target;
			float AngleDeg = 0.f;
			FVector Direction = FVector::ZeroVector;
		};

		/** True when the turned shot, whose first hit is First (HitCell for a cell), meets Target itself or, for a robot, any robot. */
		bool MeetsTarget(const FShotQuery& Query, const FAssistTarget& Target, EFirstHit First, FIntPoint HitCell)
		{
			if (First != Target.Kind)
			{
				return false;
			}
			switch (Target.Kind)
			{
			case EFirstHit::Robot:
				return true;
			case EFirstHit::Barrel:
				return HitCell == Target.Cell;
			case EFirstHit::BlackBox:
				return Query.Grid != nullptr && Query.Grid->GetBlackBoxId(HitCell) != INDEX_NONE
					&& Query.Grid->GetBlackBoxId(HitCell) == Query.Grid->GetBlackBoxId(Target.Cell);
			default:
				return false;
			}
		}
	}

	float FAssistAngle::MaxDegAt(double Distance, double Range) const
	{
		if (!IsOn())
		{
			return 0.f;
		}
		if (Distance <= NearDistance || Range <= NearDistance)
		{
			return NearDeg;
		}
		const double Alpha = FMath::Clamp((Distance - NearDistance) / (Range - NearDistance), 0.0, 1.0);
		return static_cast<float>(FMath::Lerp(static_cast<double>(NearDeg), static_cast<double>(FarDeg), Alpha));
	}

	FVector EdgeAimPoint(const FVector& Centre, float Radius, const FVector& Near, float Inset)
	{
		const FVector Offset(Near.X - Centre.X, Near.Y - Centre.Y, 0.0);
		const double Distance = Offset.Size();
		const double Inner = FMath::Max(static_cast<double>(Radius) - static_cast<double>(Inset), 0.0);
		if (Distance <= Inner)
		{
			return FVector(Near.X, Near.Y, Centre.Z);
		}
		if (Distance <= UE_KINDA_SMALL_NUMBER)
		{
			return Centre;
		}
		// Outline point nearest Near (Centre + Radius * dir), then Inset toward the centre.
		return Centre + Offset / Distance * Inner;
	}

	FVector EdgeAimPointBox(const FVector& Centre, float HalfSize, const FVector& Near, float Inset)
	{
		const double Half = HalfSize;
		const double In = FMath::Max(static_cast<double>(Inset), 0.0);
		if (Half <= In)
		{
			return Centre;
		}
		const double DX = Near.X - Centre.X;
		const double DY = Near.Y - Centre.Y;
		const double Inner = Half - In;
		if (FMath::Abs(DX) <= Inner && FMath::Abs(DY) <= Inner)
		{
			return FVector(Near.X, Near.Y, Centre.Z);
		}
		// Outline point nearest Near: clamped onto the square from outside, pushed out to the nearest side from inside.
		FVector2D Point(FMath::Clamp(DX, -Half, Half), FMath::Clamp(DY, -Half, Half));
		if (FMath::Abs(DX) < Half && FMath::Abs(DY) < Half)
		{
			if (FMath::Abs(DX) >= FMath::Abs(DY))
			{
				Point.X = DX >= 0.0 ? Half : -Half;
			}
			else
			{
				Point.Y = DY >= 0.0 ? Half : -Half;
			}
		}
		// Owner Q2 of task-588: point + Inset * the unit vector toward the centre.
		const FVector2D Aim = Point - Point.GetSafeNormal() * In;
		return FVector(Centre.X + Aim.X, Centre.Y + Aim.Y, Centre.Z);
	}

	EFirstHit PredictFirstHit(const UWorld& World, const FShotQuery& Query, const FVector& Direction, const ARREnemy** OutRobot, FIntPoint* OutCell)
	{
		if (Query.bSweepFromMiner)
		{
			const EFirstHit First = SweepFirstHit(World, Query, Query.SweepStart, Query.Origin, OutRobot, OutCell);
			if (First != EFirstHit::Nothing)
			{
				return First;
			}
		}
		const FVector Flat = Direction.GetSafeNormal2D();
		if (Flat.IsNearlyZero() || Query.Range <= 0.f)
		{
			return EFirstHit::Nothing;
		}
		return SweepFirstHit(World, Query, Query.Origin, Query.Origin + Flat * Query.Range, OutRobot, OutCell);
	}

	bool FindAssistedDirection(const UWorld& World, const FShotQuery& Query, const FVector& ShotDirection, const FAssistAngle& Angle,
		float EdgeInset, FVector& OutDirection, FAssistTarget* OutTarget)
	{
		OutDirection = ShotDirection;
		const FVector Shot2D = ShotDirection.GetSafeNormal2D();
		if (!Angle.IsOn() || Query.Range <= 0.f || Shot2D.IsNearlyZero())
		{
			return false;
		}

		// Q42, task-589 A4: the shot as fired (spread included, real width) already meets a target first: left alone.
		const EFirstHit Straight = PredictFirstHit(World, Query, Shot2D);
		if (Straight == EFirstHit::Robot || Straight == EFirstHit::Barrel || Straight == EFirstHit::BlackBox)
		{
			return false;
		}

		// A target centred at Centre, within Range and the cone of its distance (task-587), aimed at its edge (task-588 Q2).
		TArray<FCandidate, TInlineAllocator<8>> Candidates;
		auto Consider = [&](const FAssistTarget& Target, const FVector& Centre, TFunctionRef<FVector(const FVector&)> EdgePoint)
		{
			FVector ToCentre = Centre - Query.Origin;
			ToCentre.Z = 0.0;
			const double Distance = ToCentre.Size();
			if (Distance <= UE_KINDA_SMALL_NUMBER || Distance > Query.Range)
			{
				return;
			}
			// Cone and order by the target centre (task-463, task-587; task-589 Q3: no priority between robots and objects).
			const float TurnDeg = static_cast<float>(FMath::RadiansToDegrees(FMath::Acos(FMath::Clamp(FVector::DotProduct(ToCentre / Distance, Shot2D), -1.0, 1.0))));
			if (TurnDeg > Angle.MaxDegAt(Distance, Query.Range))
			{
				return;
			}
			// The outline point nearest the raw shot line, EdgeInset inside (a shot right of the target hits its right side).
			const FVector LinePoint = Query.Origin + Shot2D * FMath::Max(FVector::DotProduct(ToCentre, Shot2D), 0.0);
			FVector ToPoint = EdgePoint(LinePoint) - Query.Origin;
			ToPoint.Z = 0.0;
			const FVector Direction = ToPoint.Size() > 1.0 ? ToPoint.GetSafeNormal() : ToCentre / Distance;
			Candidates.Add({ Target, TurnDeg, Direction });
		};

		// Q41: living robots (hit capsule).
		TArray<FOverlapResult> Overlaps;
		FCollisionQueryParams Params(SCENE_QUERY_STAT(RRAimAssistCandidates), /*bTraceComplex*/ false);
		World.OverlapMultiByObjectType(Overlaps, Query.Origin, FQuat::Identity, FCollisionObjectQueryParams(ECC_Pawn), FCollisionShape::MakeSphere(Query.Range), Params);
		for (const FOverlapResult& Overlap : Overlaps)
		{
			const ARREnemy* Robot = AsLivingRobot(Overlap.GetActor(), Overlap.GetComponent());
			if (Robot == nullptr)
			{
				continue;
			}
			const FVector Centre = Robot->GetHitCapsule()->GetComponentLocation();
			const float Radius = Robot->GetHitCapsule()->GetScaledCapsuleRadius();
			FAssistTarget Target;
			Target.Robot = Robot;
			Target.Kind = EFirstHit::Robot;
			Consider(Target, Centre, [&](const FVector& Near) { return EdgeAimPoint(Centre, Radius, Near, EdgeInset); });
		}

		// task-589 Q3: barrels, special barrels and black boxes of the grid (cells within Range of the Muzzle). Armored crates,
		// rare ore veins, the console and chests are never targets.
		if (const ARRArenaGrid* Grid = Query.Grid; IsValid(Grid) && Grid->GetCellSize() > 0.f)
		{
			const float CellSize = Grid->GetCellSize();
			const FIntPoint Size = Grid->GetGridSize();
			const FIntPoint OriginCell = Grid->GetCellAtWorld(Query.Origin);
			// A special barrel's crate and a black box reach past their cell (a black box is seen from its min cell, up to
			// BlackBoxCells further): margin cells, then the centre distance decides.
			const int32 Reach = FMath::CeilToInt32(Query.Range / CellSize) + FMath::Max(2, Grid->GetBlackBoxCells());
			const float BlackBoxHalf = Grid->GetBlackBoxHalfExtent();
			const float BarrelBody = Grid->GetBarrelBodyRadius();
			for (int32 Y = FMath::Max(OriginCell.Y - Reach, 0); Y <= FMath::Min(OriginCell.Y + Reach, Size.Y - 1); ++Y)
			{
				for (int32 X = FMath::Max(OriginCell.X - Reach, 0); X <= FMath::Min(OriginCell.X + Reach, Size.X - 1); ++X)
				{
					const FIntPoint Cell(X, Y);
					const ERRCellType Type = Grid->GetCellType(Cell);
					if (Type == ERRCellType::Barrel)
					{
						// Round barrel collision: a plain barrel is aimed within its drawn body, a special barrel within its widened crate.
						const float CollisionRadius = Grid->GetBarrelCollisionRadius(Cell);
						const float Radius = Grid->GetSpecialBarrelId(Cell) != INDEX_NONE ? CollisionRadius : FMath::Min(BarrelBody, CollisionRadius);
						const FVector Centre = Grid->GetCellCenter(X, Y);
						FAssistTarget Target;
						Target.Kind = EFirstHit::Barrel;
						Target.Cell = Cell;
						Consider(Target, Centre, [&](const FVector& Near) { return EdgeAimPoint(Centre, Radius, Near, EdgeInset); });
					}
					else if (Type == ERRCellType::BlackBox)
					{
						const int32 BlackBoxId = Grid->GetBlackBoxId(Cell);
						const FRRGridBlackBox* BlackBox = Grid->GetBlackBox(BlackBoxId);
						// Once per box, from its min cell; its outline is the square of its cells (BlackBoxCells on a side, task-590).
						if (BlackBox == nullptr || BlackBox->MinCell != Cell)
						{
							continue;
						}
						const FVector Centre = Grid->GetBlackBoxCenter(BlackBoxId);
						FAssistTarget Target;
						Target.Kind = EFirstHit::BlackBox;
						Target.Cell = Cell;
						Consider(Target, Centre, [&](const FVector& Near) { return EdgeAimPointBox(Centre, BlackBoxHalf, Near, EdgeInset); });
					}
				}
			}
		}
		Candidates.Sort([](const FCandidate& A, const FCandidate& B) { return A.AngleDeg < B.AngleDeg; });

		// The turned shot must meet its target first: a rock block or another object in the way (real shot width) rules it out.
		for (const FCandidate& Candidate : Candidates)
		{
			const ARREnemy* FirstRobot = nullptr;
			FIntPoint HitCell(INDEX_NONE, INDEX_NONE);
			const EFirstHit First = PredictFirstHit(World, Query, Candidate.Direction, &FirstRobot, &HitCell);
			if (MeetsTarget(Query, Candidate.Target, First, HitCell))
			{
				OutDirection = Candidate.Direction;
				if (OutTarget)
				{
					*OutTarget = Candidate.Target;
				}
				return true;
			}
		}
		return false;
	}
}
