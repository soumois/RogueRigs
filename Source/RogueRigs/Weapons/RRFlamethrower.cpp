// Rogue Rigs - flamethrower: an automatic weapon spraying a short flame cone toward the aim that damages every robot inside.

#include "Weapons/RRFlamethrower.h"

#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "Grid/RRArenaGrid.h"
#include "Player/RRMiner.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRFlameLookComponent.h"
#include "World/RRWorld.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRFlamethrower)

ARRFlamethrower::ARRFlamethrower(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Flamethrower");
	ProjectileClass = nullptr;
	MuzzleFlashSystem = nullptr;
	ShotSoundEvent = NAME_None;

	FlameLook = CreateDefaultSubobject<URRFlameLookComponent>(TEXT("FlameLook"));
	FlameLook->SetupAttachment(Root);

	// The weapon tick moves the look onto the cone; after physics so the apex follows the hand as it moved.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

const ARRArenaGrid* ARRFlamethrower::GetGrid() const
{
	if (OwnerMiner && OwnerMiner->GetArenaGrid())
	{
		return OwnerMiner->GetArenaGrid();
	}
	return GetWorld() ? RRWorld::FindArenaGrid(GetWorld()) : nullptr;
}

FRRFlameCone ARRFlamethrower::GetFlameCone() const
{
	const FRRShotPlacement Placement = GetShotPlacement();
	FRRFlameCone Cone;
	Cone.Origin = Placement.Origin;
	// A rock between the miner and the Muzzle blocks too: the sight starts on the miner axis when the shot is swept from it.
	Cone.SightOrigin = Placement.bSweepFromMiner ? Placement.SweepStart : Placement.Origin;
	Cone.Direction = GetAimDirection();
	Cone.Range = Range;
	Cone.HalfAngleDeg = SpreadDeg;
	return Cone;
}

TArray<ARREnemy*> ARRFlamethrower::FindFlameTargets() const
{
	return RRFlameCone::FindTargets(GetWorld(), GetFlameCone(), GetGrid());
}

bool ARRFlamethrower::IsSpraying() const
{
	return AutoFire && AutoFire->IsFiring() && !AutoFire->IsReloading();
}

void ARRFlamethrower::FireOnce()
{
	if (GetWorld() == nullptr || Range <= 0.f)
	{
		return;
	}
	const FRRFlameCone Cone = GetFlameCone();
	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the flame"));
	++FlameTickCount;
	FlameHitCount += RRFlameCone::ApplyTick(RRFlameCone::FindTargets(GetWorld(), Cone, GetGrid()), Spec, Cone.Origin);
}

void ARRFlamethrower::BeginPlay()
{
	Super::BeginPlay();
	if (FlameLook && FlameMaterial)
	{
		FlameLook->SetMaterial(0, FlameMaterial);
	}
}

void ARRFlamethrower::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (FlameLook == nullptr)
	{
		return;
	}
	const bool bSpraying = IsSpraying() && Range > 0.f;
	if (bSpraying || FlameLook->GetLivePuffCount() > 0)
	{
		const FRRFlameCone Cone = GetFlameCone();
		FlameLook->SetCone(Cone.Origin, Cone.Direction.Rotation().Yaw, Cone.Range, Cone.HalfAngleDeg);
	}
	FlameLook->SetSpraying(bSpraying);
}
