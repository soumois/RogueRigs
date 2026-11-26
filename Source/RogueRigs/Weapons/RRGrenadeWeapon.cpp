// Rogue Rigs - grenade: a click weapon that throws a grenade on an arc to the aimed spot, where it explodes in a radius.

#include "Weapons/RRGrenadeWeapon.h"

#include "GAS/RRAbilitySystemComponent.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "Player/RRMiner.h"
#include "Projectiles/RRGrenadeShell.h"
#include "RogueRigs.h"
#include "Weapons/RRWeaponAttributeSet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGrenadeWeapon)

ARRGrenadeWeapon::ARRGrenadeWeapon(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Grenade");
	GrenadeClass = ARRGrenadeShell::StaticClass();
}

bool ARRGrenadeWeapon::ComputeThrow(FVector& OutStart, FVector& OutLanding, bool& bOutStoppedOnBlock) const
{
	bOutStoppedOnBlock = false;
	if (!GetWorld())
	{
		return false;
	}
	const ARRMiner* Miner = GetOwnerMiner();
	const FVector Origin = Miner ? Miner->GetActorLocation() : GetActorLocation();
	const FVector Aim = GetAimDirection().GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
	const float MaxDistance = FMath::Max(Range, 0.f);

	// Aimed spot: the cursor point with mouse aim, else Range ahead; never beyond Range.
	float Distance = MaxDistance;
	FVector CursorPoint;
	if (Miner && Miner->GetMouseAimPoint(CursorPoint))
	{
		Distance = static_cast<float>(FVector::Dist2D(Origin, CursorPoint));
	}
	Distance = FMath::Clamp(Distance, 0.f, MaxDistance);

	// No shot passes over a rock block (weapons-index): the first block on the line stops the throw just in front of it.
	if (const ARRArenaGrid* Grid = Miner ? Miner->GetArenaGrid() : nullptr)
	{
		const float Clear = Grid->GetClearDistance(Origin, Aim, Distance);
		if (Clear < Distance - KINDA_SMALL_NUMBER)
		{
			Distance = FMath::Max(Clear - BlockStopMargin, 0.f);
			bOutStoppedOnBlock = true;
		}
	}

	double FloorZ = Origin.Z;
	if (!GetFloorZUnderMiner(FloorZ))
	{
		FloorZ = Origin.Z;
	}
	const FVector Point = Origin + Aim * Distance;
	OutLanding = FVector(Point.X, Point.Y, FloorZ + LandingHeight);
	OutStart = GetShotPlacement().Origin;
	return true;
}

float ARRGrenadeWeapon::GetFlightTimeFor(const FVector& InStart, const FVector& InLanding) const
{
	const float Horizontal = static_cast<float>(FVector::Dist2D(InStart, InLanding));
	const float Time = ProjectileSpeed > 0.f ? Horizontal / ProjectileSpeed : 0.f;
	return FMath::Max(Time, MinFlightTime);
}

bool ARRGrenadeWeapon::ActivateClick()
{
	UWorld* World = GetWorld();
	if (!World || !GrenadeClass || !AbilitySystemComponent)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no world, GrenadeClass or ASC; throw skipped."), *GetName());
		return false;
	}
	if (ProjectileSpeed <= 0.f || Range <= 0.f)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: ProjectileSpeed %.1f or Range %.1f is not positive; throw skipped."), *GetName(), ProjectileSpeed, Range);
		return false;
	}

	FVector Start;
	FVector Landing;
	bool bStoppedOnBlock = false;
	if (!ComputeThrow(Start, Landing, bStoppedOnBlock))
	{
		return false;
	}

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.Instigator = GetInstigator();
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	const FRotator Rotation(0.f, (Landing - Start).Rotation().Yaw, 0.f);
	ARRGrenadeShell* Grenade = World->SpawnActor<ARRGrenadeShell>(GrenadeClass, Start, Rotation, Params);
	if (!Grenade)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: grenade of class %s could not be spawned."), *GetName(), *GetNameSafe(GrenadeClass));
		return false;
	}

	// Damage snapshot at the throw: the spec for robots (crit rolled per robot), the plain value for barrels (shot damage).
	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the grenade"));
	const float BlockDamage = AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute());
	const ARRMiner* Miner = GetOwnerMiner();
	Grenade->Launch(Start, Landing, GetFlightTimeFor(Start, Landing), ApexHeight, Spec, AreaRadius, BlockDamage, Miner ? Miner->GetArenaGrid() : nullptr);
	LastGrenade = Grenade;
	PlayShotSound(Start);
	UE_LOG(LogRogueRigs, Verbose, TEXT("%s: grenade thrown to %s%s"), *GetName(), *Landing.ToString(), bStoppedOnBlock ? TEXT(" (stopped by a block)") : TEXT(""));
	return true;
}
