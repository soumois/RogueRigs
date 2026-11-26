// Rogue Rigs - grenade: a click weapon that throws a grenade on an arc to the aimed spot, where it explodes in a radius.

#include "Weapons/RRGrenadeWeapon.h"

#include "GAS/RRAbilitySystemComponent.h"
#include "Engine/World.h"
#include "Player/RRMiner.h"
#include "Projectiles/RRGrenadeShell.h"
#include "Projectiles/RRGrenadeThrow.h"
#include "RogueRigs.h"
#include "Weapons/RRWeaponAttributeSet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGrenadeWeapon)

ARRGrenadeWeapon::ARRGrenadeWeapon(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Grenade");
	GrenadeClass = ARRGrenadeShell::StaticClass();
}

FRRGrenadeThrowShape ARRGrenadeWeapon::GetThrowShape() const
{
	FRRGrenadeThrowShape Shape;
	Shape.ApexHeight = ApexHeight;
	Shape.MinFlightTime = MinFlightTime;
	Shape.BlockStopMargin = BlockStopMargin;
	Shape.LandingHeight = LandingHeight;
	return Shape;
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
	double FloorZ = Origin.Z;
	if (!GetFloorZUnderMiner(FloorZ))
	{
		FloorZ = Origin.Z;
	}
	OutLanding = RRGrenadeThrow::ComputeLanding(Miner, Origin, GetAimDirection(), Range, FloorZ, GetThrowShape(), bOutStoppedOnBlock);
	OutStart = GetShotPlacement().Origin;
	return true;
}

float ARRGrenadeWeapon::GetFlightTimeFor(const FVector& InStart, const FVector& InLanding) const
{
	return RRGrenadeThrow::GetFlightTime(InStart, InLanding, ProjectileSpeed, GetThrowShape());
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

	// Damage snapshot at the throw: the spec for robots (crit rolled per robot), the plain value for barrels (shot damage).
	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the grenade"));
	const float BlockDamage = AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute());
	const ARRMiner* Miner = GetOwnerMiner();
	ARRGrenadeShell* Grenade = RRGrenadeThrow::SpawnAndLaunch(this, GetInstigator(), GrenadeClass, Start, Landing, ProjectileSpeed, GetThrowShape(), Spec,
		AreaRadius, BlockDamage, Miner ? Miner->GetArenaGrid() : nullptr);
	if (!Grenade)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: grenade of class %s could not be spawned."), *GetName(), *GetNameSafe(GrenadeClass));
		return false;
	}
	LastGrenade = Grenade;
	PlayShotSound(Start);
	UE_LOG(LogRogueRigs, Log, TEXT("%s: grenade thrown to %s%s"), *GetName(), *Landing.ToString(), bStoppedOnBlock ? TEXT(" (stopped by a block)") : TEXT(""));
	return true;
}
