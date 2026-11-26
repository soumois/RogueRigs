// Rogue Rigs - orbit drones: a passive weapon; drones circle the miner and damage the robots they touch.

#include "Weapons/RROrbitDrones.h"

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Enemies/RREnemy.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GAS/RRAbilitySystemComponent.h"
#include "Materials/MaterialInterface.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Upgrades/RRUpgradeCard.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRFlameCone.h"
#include "Weapons/RRWeaponAttributeSet.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RROrbitDrones)

ARROrbitDrones::ARROrbitDrones(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("OrbitDrones");
	ProjectileClass = nullptr;
	MuzzleFlashSystem = nullptr;
	ShotSoundEvent = NAME_None;
	// Passive: the auto-fire is configured (ASC, HUD ammo) but never started.
	bStartFiringOnAcquire = false;

	// After physics so the drones follow the miner as he moved this frame.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

bool ARROrbitDrones::Acquire(ARRMiner* InOwnerMiner)
{
	if (!Super::Acquire(InOwnerMiner))
	{
		return false;
	}
	bAcquired = true;
	if (AutoFire)
	{
		AutoFire->StopFiring();
	}
	SyncDroneCount();
	PlaceDroneMeshes();
	return true;
}

bool ARROrbitDrones::UsesUpgradeStat(ERRUpgradeStat Stat) const
{
	switch (Stat)
	{
	case ERRUpgradeStat::Damage:
	case ERRUpgradeStat::FireRate:
	case ERRUpgradeStat::CritChance:
	case ERRUpgradeStat::CritDamage:
	case ERRUpgradeStat::MagazineSize:
		return true;
	default:
		return false;
	}
}

float ARROrbitDrones::GetHitInterval() const
{
	const float FireRate = AbilitySystemComponent ? AbilitySystemComponent->GetNumericAttribute(URRWeaponAttributeSet::GetFireRateAttribute()) : 0.f;
	return FireRate > KINDA_SMALL_NUMBER ? 1.f / FireRate : 0.f;
}

FVector ARROrbitDrones::GetOrbitCentre() const
{
	double FloorZ = 0.0;
	if (OwnerMiner && GetFloorZUnderMiner(FloorZ))
	{
		const FVector Axis = OwnerMiner->GetCapsuleComponent()->GetComponentLocation();
		return FVector(Axis.X, Axis.Y, FloorZ + DroneHeight);
	}
	return GetActorLocation();
}

FVector ARROrbitDrones::GetDroneLocation(int32 Index) const
{
	const int32 Count = GetDroneCount();
	if (Index < 0 || Index >= Count)
	{
		return FVector::ZeroVector;
	}
	const double AngleRad = FMath::DegreesToRadians(static_cast<double>(OrbitAngleDeg) + 360.0 * Index / Count);
	return GetOrbitCentre() + FVector(FMath::Cos(AngleRad), FMath::Sin(AngleRad), 0.0) * AreaRadius;
}

void ARROrbitDrones::SyncDroneCount()
{
	const int32 Count = GetDroneCount();
	if (LastHitTimes.Num() != Count)
	{
		LastHitTimes.SetNum(Count);
	}

	// The HUD shows drones / drones: a magazine-size upgrade adds a drone and its round.
	if (AutoFire && GetRounds() != Count)
	{
		AutoFire->RefillAmmo();
	}

	if (DroneMesh == nullptr)
	{
		return;
	}
	while (DroneMeshes.Num() > Count)
	{
		if (UStaticMeshComponent* Mesh = DroneMeshes.Pop())
		{
			Mesh->DestroyComponent();
		}
	}
	while (DroneMeshes.Num() < Count)
	{
		UStaticMeshComponent* Mesh = NewObject<UStaticMeshComponent>(this, NAME_None, RF_Transient);
		Mesh->SetupAttachment(Root);
		// Placed in world space every frame: the weapon turns with the miner's aim, the orbit does not.
		Mesh->SetUsingAbsoluteLocation(true);
		Mesh->SetUsingAbsoluteRotation(true);
		Mesh->SetUsingAbsoluteScale(true);
		Mesh->SetStaticMesh(DroneMesh);
		if (DroneMaterial)
		{
			Mesh->SetMaterial(0, DroneMaterial);
		}
		Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Mesh->SetGenerateOverlapEvents(false);
		Mesh->SetCanEverAffectNavigation(false);
		Mesh->SetCastShadow(false);
		Mesh->SetWorldScale3D(DroneScale);
		Mesh->RegisterComponent();
		DroneMeshes.Add(Mesh);
	}
}

void ARROrbitDrones::PlaceDroneMeshes()
{
	const int32 Count = FMath::Min(DroneMeshes.Num(), GetDroneCount());
	for (int32 Index = 0; Index < Count; ++Index)
	{
		if (UStaticMeshComponent* Mesh = DroneMeshes[Index])
		{
			// Faces along the orbit (counter-clockwise tangent).
			const float Yaw = OrbitAngleDeg + 360.f * Index / Count + 90.f;
			Mesh->SetWorldLocationAndRotation(GetDroneLocation(Index), FRotator(0.f, Yaw, 0.f));
		}
	}
}

void ARROrbitDrones::ApplyTouches()
{
	const UWorld* World = GetWorld();
	const int32 Count = GetDroneCount();
	const float HitInterval = GetHitInterval();
	if (World == nullptr || Count <= 0 || HitInterval <= 0.f || LastHitTimes.Num() != Count)
	{
		return;
	}

	TArray<FVector, TInlineAllocator<8>> Drones;
	for (int32 Index = 0; Index < Count; ++Index)
	{
		Drones.Add(GetDroneLocation(Index));
	}
	const double Now = World->GetTimeSeconds();
	FGameplayEffectSpecHandle Spec;

	for (TActorIterator<ARREnemy> It(World); It; ++It)
	{
		ARREnemy* Robot = *It;
		if (!IsValid(Robot) || Robot->IsActorBeingDestroyed() || Robot->IsDead() || URRActorPoolSubsystem::IsPooledIdle(Robot))
		{
			continue;
		}
		const FVector RobotLocation = Robot->GetActorLocation();
		const double Reach = static_cast<double>(TouchRadius) + RRFlameCone::GetRobotRadius(Robot);
		for (int32 Index = 0; Index < Count; ++Index)
		{
			if (FVector::DistSquared2D(Drones[Index], RobotLocation) > Reach * Reach)
			{
				continue;
			}
			double& LastHit = LastHitTimes[Index].FindOrAdd(Robot, -UE_BIG_NUMBER);
			if (Now - LastHit < HitInterval - UE_KINDA_SMALL_NUMBER)
			{
				continue;
			}
			UAbilitySystemComponent* TargetASC = Robot->GetAbilitySystemComponent();
			if (TargetASC == nullptr)
			{
				break;
			}
			if (!Spec.IsValid())
			{
				Spec = MakeShotDamageSpec(TEXT("the drones"));
				if (!Spec.IsValid())
				{
					return;
				}
			}
			LastHit = Now;
			// Recorded before a possibly lethal hit (enemy-death debris direction): away from the drone.
			Robot->RecordHitDirection(RobotLocation - Drones[Index]);
			// One application per hit: the damage execution rolls the crit each time.
			TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
			++DroneHitCount;
			if (Robot->IsDead())
			{
				break;
			}
		}
	}

	// Forget robots gone or not touched for a full interval (a pooled robot comes back fresh).
	for (TMap<TWeakObjectPtr<ARREnemy>, double>& Hits : LastHitTimes)
	{
		for (auto HitIt = Hits.CreateIterator(); HitIt; ++HitIt)
		{
			if (!HitIt->Key.IsValid() || Now - HitIt->Value >= HitInterval)
			{
				HitIt.RemoveCurrent();
			}
		}
	}
}

void ARROrbitDrones::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bAcquired)
	{
		return;
	}
	if (OrbitPeriod > 0.f)
	{
		OrbitAngleDeg = FMath::Fmod(OrbitAngleDeg + 360.f * DeltaSeconds / OrbitPeriod, 360.f);
	}
	SyncDroneCount();
	PlaceDroneMeshes();
	ApplyTouches();
}
