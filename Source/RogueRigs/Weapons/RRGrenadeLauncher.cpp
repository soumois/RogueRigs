// Rogue Rigs - grenade launcher: an automatic weapon that lobs the grenade of the grenade weapon toward the aimed spot, weaker than it.

#include "Weapons/RRGrenadeLauncher.h"

#include "GAS/RRAbilitySystemComponent.h"
#include "Engine/World.h"
#include "Player/RRMiner.h"
#include "Projectiles/RRGrenadeShell.h"
#include "RogueRigs.h"
#include "Weapons/RRWeaponAttributeSet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGrenadeLauncher)

ARRGrenadeLauncher::ARRGrenadeLauncher(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("GrenadeLauncher");
	ProjectileClass = nullptr;
	MuzzleFlashSystem = nullptr;
	GrenadeClass = ARRGrenadeShell::StaticClass();
	// Lobbed weapon: shows the ground aim zone (task-614 Q1).
	bShowsGroundAimZone = true;
}

bool ARRGrenadeLauncher::GetGroundAimLanding(FVector& OutLanding) const
{
	FVector Start;
	bool bStoppedOnBlock = false;
	if (!ComputeThrow(Start, OutLanding, bStoppedOnBlock))
	{
		return false;
	}
	// The circle lies on the floor under the explosion centre (ComputeThrow puts it LandingHeight above the floor).
	OutLanding.Z -= LandingHeight;
	return true;
}

FRRGrenadeThrowShape ARRGrenadeLauncher::GetThrowShape() const
{
	FRRGrenadeThrowShape Shape;
	Shape.ApexHeight = ApexHeight;
	Shape.MinFlightTime = MinFlightTime;
	Shape.BlockStopMargin = BlockStopMargin;
	Shape.LandingHeight = LandingHeight;
	return Shape;
}

bool ARRGrenadeLauncher::ComputeThrow(FVector& OutStart, FVector& OutLanding, bool& bOutStoppedOnBlock) const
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

void ARRGrenadeLauncher::FireOnce()
{
	if (!GetWorld() || !GrenadeClass || !AbilitySystemComponent)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no world, GrenadeClass or ASC; throw skipped."), *GetName());
		return;
	}
	if (ProjectileSpeed <= 0.f || Range <= 0.f)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: ProjectileSpeed %.1f or Range %.1f is not positive; throw skipped."), *GetName(), ProjectileSpeed, Range);
		return;
	}

	FVector Start;
	FVector Landing;
	bool bStoppedOnBlock = false;
	if (!ComputeThrow(Start, Landing, bStoppedOnBlock))
	{
		return;
	}

	// Damage snapshot at the throw: the spec for robots (crit rolled per robot), the plain value for barrels (shot damage).
	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the launched grenade"));
	const float BlockDamage = AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute());
	ARRMiner* Miner = GetOwnerMiner();
	APawn* InstigatorPawn = Miner ? static_cast<APawn*>(Miner) : GetInstigator();
	ARRGrenadeShell* Grenade = RRGrenadeThrow::SpawnAndLaunch(this, InstigatorPawn, GrenadeClass, Start, Landing, ProjectileSpeed, GetThrowShape(), Spec,
		AreaRadius, BlockDamage, Miner ? Miner->GetArenaGrid() : nullptr);
	if (!Grenade)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: grenade of class %s could not be spawned."), *GetName(), *GetNameSafe(GrenadeClass));
		return;
	}
	LastGrenade = Grenade;
	++ThrowCount;
	PlayShotSound(Start);
	UE_LOG(LogRogueRigs, Verbose, TEXT("%s: grenade launched to %s%s"), *GetName(), *Landing.ToString(), bStoppedOnBlock ? TEXT(" (stopped by a block)") : TEXT(""));
}
