// Rogue Rigs - grenade throw: the landing point, flight time and launch of a grenade shell, shared by the grenade and the grenade launcher.

#include "Projectiles/RRGrenadeThrow.h"

#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "Player/RRMiner.h"
#include "Projectiles/RRGrenadeShell.h"

FVector RRGrenadeThrow::ComputeLanding(const ARRMiner* Miner, const FVector& Origin, const FVector& Aim, float Range, double FloorZ,
	const FRRGrenadeThrowShape& Shape, bool& bOutStoppedOnBlock)
{
	bOutStoppedOnBlock = false;
	const FVector FlatAim = Aim.GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
	const float MaxDistance = FMath::Max(Range, 0.f);

	// Aimed spot: the cursor point with mouse aim, the virtual cursor with stick aim (task-616 Q7), else Range ahead; never beyond Range.
	float Distance = MaxDistance;
	FVector CursorPoint;
	float StickDistance = 0.f;
	if (Miner && Miner->GetMouseAimPoint(CursorPoint))
	{
		Distance = static_cast<float>(FVector::Dist2D(Origin, CursorPoint));
	}
	else if (Miner && Miner->GetStickAimDistance(StickDistance))
	{
		Distance = StickDistance;
	}
	Distance = FMath::Clamp(Distance, 0.f, MaxDistance);

	// No shot passes over a rock block (weapons-index): the first block on the line stops the throw just in front of it.
	if (const ARRArenaGrid* Grid = Miner ? Miner->GetArenaGrid() : nullptr)
	{
		const float Clear = Grid->GetClearDistance(Origin, FlatAim, Distance);
		if (Clear < Distance - KINDA_SMALL_NUMBER)
		{
			Distance = FMath::Max(Clear - Shape.BlockStopMargin, 0.f);
			bOutStoppedOnBlock = true;
		}
	}

	const FVector Point = Origin + FlatAim * Distance;
	return FVector(Point.X, Point.Y, FloorZ + Shape.LandingHeight);
}

float RRGrenadeThrow::GetFlightTime(const FVector& Start, const FVector& Landing, float ProjectileSpeed, const FRRGrenadeThrowShape& Shape)
{
	const float Horizontal = static_cast<float>(FVector::Dist2D(Start, Landing));
	const float Time = ProjectileSpeed > 0.f ? Horizontal / ProjectileSpeed : 0.f;
	return FMath::Max(Time, Shape.MinFlightTime);
}

ARRGrenadeShell* RRGrenadeThrow::SpawnAndLaunch(AActor* Owner, APawn* Instigator, TSubclassOf<ARRGrenadeShell> ShellClass, const FVector& Start,
	const FVector& Landing, float ProjectileSpeed, const FRRGrenadeThrowShape& Shape, const FGameplayEffectSpecHandle& Spec, float Radius,
	float BlockDamage, ARRArenaGrid* Grid)
{
	UWorld* World = Owner ? Owner->GetWorld() : nullptr;
	if (!World || !ShellClass)
	{
		return nullptr;
	}
	FActorSpawnParameters Params;
	Params.Owner = Owner;
	Params.Instigator = Instigator;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FRotator Rotation(0.f, (Landing - Start).Rotation().Yaw, 0.f);
	ARRGrenadeShell* Shell = World->SpawnActor<ARRGrenadeShell>(ShellClass, Start, Rotation, Params);
	if (Shell)
	{
		Shell->Launch(Start, Landing, GetFlightTime(Start, Landing, ProjectileSpeed, Shape), Shape.ApexHeight, Spec, Radius, BlockDamage, Grid);
	}
	return Shell;
}
