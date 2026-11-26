// Rogue Rigs - flame cone: the shared rule of the flame weapons (flamethrower, later the flame turret): which robots a flat cone reaches, and one damage tick on them.

#include "Weapons/RRFlameCone.h"

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/RREnemy.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Grid/RRArenaGrid.h"
#include "Pool/RRActorPoolSubsystem.h"

bool RRFlameCone::Touches(const FRRFlameCone& Cone, const FVector& Point, float Radius)
{
	if (Cone.Range <= 0.f)
	{
		return false;
	}
	const FVector Axis = FVector(Cone.Direction.X, Cone.Direction.Y, 0.0).GetSafeNormal();
	if (Axis.IsNearlyZero())
	{
		return false;
	}
	const FVector ToPoint(Point.X - Cone.Origin.X, Point.Y - Cone.Origin.Y, 0.0);
	const double Distance = ToPoint.Size();
	const double SafeRadius = FMath::Max(static_cast<double>(Radius), 0.0);
	if (Distance <= SafeRadius)
	{
		// The body overlaps the apex.
		return true;
	}
	if (Distance > static_cast<double>(Cone.Range) + SafeRadius)
	{
		return false;
	}
	const double CosAngle = FMath::Clamp(FVector::DotProduct(ToPoint / Distance, Axis), -1.0, 1.0);
	const double AngleDeg = FMath::RadiansToDegrees(FMath::Acos(CosAngle));
	const double BodyDeg = FMath::RadiansToDegrees(FMath::Asin(FMath::Clamp(SafeRadius / Distance, 0.0, 1.0)));
	return AngleDeg <= static_cast<double>(Cone.HalfAngleDeg) + BodyDeg;
}

float RRFlameCone::GetRobotRadius(const ARREnemy* Robot)
{
	if (Robot == nullptr)
	{
		return 0.f;
	}
	if (const UCapsuleComponent* HitCapsule = Robot->GetHitCapsule())
	{
		return HitCapsule->GetScaledCapsuleRadius();
	}
	return Robot->GetBodyRadius();
}

TArray<ARREnemy*> RRFlameCone::FindTargets(const UWorld* World, const FRRFlameCone& Cone, const ARRArenaGrid* Grid)
{
	TArray<ARREnemy*> Targets;
	if (World == nullptr || Cone.Range <= 0.f)
	{
		return Targets;
	}
	for (TActorIterator<ARREnemy> It(World); It; ++It)
	{
		ARREnemy* Robot = *It;
		if (!IsValid(Robot) || Robot->IsActorBeingDestroyed() || Robot->IsDead() || URRActorPoolSubsystem::IsPooledIdle(Robot))
		{
			continue;
		}
		const FVector Location = Robot->GetActorLocation();
		// Cheap cone test first; the sight check (grid walk) only for the robots inside.
		if (Touches(Cone, Location, GetRobotRadius(Robot)) && (Grid == nullptr || Grid->HasLineOfSight(Cone.SightOrigin, Location)))
		{
			Targets.Add(Robot);
		}
	}
	return Targets;
}

int32 RRFlameCone::ApplyTick(const TArray<ARREnemy*>& Targets, const FGameplayEffectSpecHandle& Spec, const FVector& Origin)
{
	if (!Spec.IsValid())
	{
		return 0;
	}
	int32 Hits = 0;
	for (ARREnemy* Robot : Targets)
	{
		UAbilitySystemComponent* TargetASC = IsValid(Robot) ? Robot->GetAbilitySystemComponent() : nullptr;
		if (TargetASC == nullptr)
		{
			continue;
		}
		// Recorded before a possibly lethal hit (enemy-death debris direction).
		Robot->RecordHitDirection(Robot->GetActorLocation() - Origin);
		// One application per robot: the damage execution rolls the crit for each one.
		TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
		++Hits;
	}
	return Hits;
}
