// Rogue Rigs - homing SMG: locks the nearest robots during its reload, then empties its magazine in one staggered homing salvo.

#include "Weapons/RRHomingSmg.h"

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/RREnemy.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GAS/RRAbilitySystemComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Projectiles/RRHomingBullet.h"
#include "RogueRigs.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRLockMarker.h"
#include "Weapons/RRWeaponAttributeSet.h"
#include "World/RRWorld.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRHomingSmg)

ARRHomingSmg::ARRHomingSmg(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("HomingSmg");
	ProjectileClass = ARRHomingBullet::StaticClass();
	LockMarkerClass = ARRLockMarker::StaticClass();

	// The weapon tick runs the lock (candidates, restart, markers); after physics so the markers sit on the robots as they moved.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
	PrimaryActorTick.TickGroup = TG_PostPhysics;
}

bool ARRHomingSmg::Acquire(ARRMiner* InOwnerMiner)
{
	if (!Super::Acquire(InOwnerMiner))
	{
		return false;
	}
	AutoFire->OnReloadStarted.AddUniqueDynamic(this, &ARRHomingSmg::HandleLockStarted);
	AutoFire->OnReloadFinished.AddUniqueDynamic(this, &ARRHomingSmg::HandleLockFinished);
	// Q1 (owner 2026-11-26): the lock is the reload; an empty magazine makes the first auto-fire event a lock, not a salvo.
	AbilitySystemComponent->SetNumericAttributeBase(URRWeaponAttributeSet::GetAmmoAttribute(), 0.f);
	Slots.Reset();
	SalvoShotIndex = 0;
	return true;
}

bool ARRHomingSmg::IsLocking() const
{
	return AutoFire && AutoFire->IsReloading();
}

const ARRArenaGrid* ARRHomingSmg::GetGrid() const
{
	if (OwnerMiner && OwnerMiner->GetArenaGrid())
	{
		return OwnerMiner->GetArenaGrid();
	}
	return GetWorld() ? RRWorld::FindArenaGrid(GetWorld()) : nullptr;
}

FVector ARRHomingSmg::GetLockOrigin() const
{
	if (OwnerMiner)
	{
		return OwnerMiner->GetActorLocation();
	}
	return GetShotOrigin();
}

bool ARRHomingSmg::IsLockable(const ARREnemy* Robot) const
{
	if (!IsValid(Robot) || Robot->IsActorBeingDestroyed() || Robot->IsDead() || URRActorPoolSubsystem::IsPooledIdle(Robot))
	{
		return false;
	}
	const FVector Origin = GetLockOrigin();
	if (FVector::DistSquared2D(Origin, Robot->GetActorLocation()) > FMath::Square(static_cast<double>(Range)))
	{
		return false;
	}
	const ARRArenaGrid* Grid = GetGrid();
	return !Grid || Grid->HasLineOfSight(Origin, Robot->GetActorLocation());
}

bool ARRHomingSmg::IsLockAlive(const FRRHomingLock& Lock)
{
	const ARREnemy* Robot = Lock.Robot.Get();
	return IsValid(Robot) && !Robot->IsActorBeingDestroyed() && !Robot->IsDead() && !URRActorPoolSubsystem::IsPooledIdle(Robot)
		&& Robot->GetPoolLifeCount() == Lock.Life;
}

TArray<ARREnemy*> ARRHomingSmg::FindLockCandidates() const
{
	TArray<ARREnemy*> Result;
	const UWorld* World = GetWorld();
	if (!World || Range <= 0.f || MaxLockTargets <= 0)
	{
		return Result;
	}
	const FVector Origin = GetLockOrigin();
	const double RangeSquared = FMath::Square(static_cast<double>(Range));
	TArray<TPair<double, ARREnemy*>> InRange;
	for (TActorIterator<ARREnemy> It(World); It; ++It)
	{
		ARREnemy* Robot = *It;
		const double DistanceSquared = FVector::DistSquared2D(Origin, Robot->GetActorLocation());
		// Cheap distance filter first; the sight check (grid walk) only for the nearest ones, below.
		if (DistanceSquared <= RangeSquared)
		{
			InRange.Emplace(DistanceSquared, Robot);
		}
	}
	InRange.Sort([](const TPair<double, ARREnemy*>& A, const TPair<double, ARREnemy*>& B) { return A.Key < B.Key; });
	for (const TPair<double, ARREnemy*>& Entry : InRange)
	{
		if (IsLockable(Entry.Value))
		{
			Result.Add(Entry.Value);
			if (Result.Num() >= MaxLockTargets)
			{
				break;
			}
		}
	}
	return Result;
}

TArray<ARREnemy*> ARRHomingSmg::GetLockCandidates() const
{
	TArray<ARREnemy*> Result;
	for (const FRRHomingLock& Lock : Candidates)
	{
		if (IsLockAlive(Lock))
		{
			Result.Add(Lock.Robot.Get());
		}
	}
	return Result;
}

TArray<ARREnemy*> ARRHomingSmg::GetLockedTargets() const
{
	TArray<ARREnemy*> Result;
	for (const FRRHomingLock& Lock : Slots)
	{
		Result.Add(IsLockAlive(Lock) ? Lock.Robot.Get() : nullptr);
	}
	return Result;
}

ARREnemy* ARRHomingSmg::FindReplacement() const
{
	const TArray<ARREnemy*> Lockable = FindLockCandidates();
	// A3: the nearest robot not locked; else the nearest living robot, a locked one included.
	for (ARREnemy* Robot : Lockable)
	{
		const bool bLocked = Slots.ContainsByPredicate([Robot](const FRRHomingLock& Lock) { return Lock.Robot.Get() == Robot && IsLockAlive(Lock); });
		if (!bLocked)
		{
			return Robot;
		}
	}
	return Lockable.IsEmpty() ? nullptr : Lockable[0];
}

ARREnemy* ARRHomingSmg::ResolveSlotTarget(int32 Slot)
{
	if (!Slots.IsValidIndex(Slot))
	{
		return FindReplacement();
	}
	FRRHomingLock& Lock = Slots[Slot];
	if (IsLockAlive(Lock))
	{
		Lock.LastLocation = Lock.Robot->GetActorLocation();
		return Lock.Robot.Get();
	}
	ARREnemy* Replacement = FindReplacement();
	if (Replacement)
	{
		Lock.Robot = Replacement;
		Lock.Life = Replacement->GetPoolLifeCount();
		Lock.LastLocation = Replacement->GetActorLocation();
	}
	else
	{
		Lock.Robot.Reset();
	}
	return Replacement;
}

void ARRHomingSmg::HandleLockStarted(float Duration)
{
	Slots.Reset();
	SalvoShotIndex = 0;
	Candidates.Reset();
}

void ARRHomingSmg::HandleLockFinished()
{
	// Frozen now: the lock candidates at its end, read fresh (the weapon tick may not have run since the last robot moved or died).
	Slots.Reset();
	SalvoShotIndex = 0;
	for (ARREnemy* Robot : FindLockCandidates())
	{
		FRRHomingLock& Lock = Slots.AddDefaulted_GetRef();
		Lock.Robot = Robot;
		Lock.Life = Robot->GetPoolLifeCount();
		Lock.LastLocation = Robot->GetActorLocation();
	}
	Candidates.Reset();
	if (Slots.IsEmpty())
	{
		// A4: nothing to shoot; the empty magazine makes the next auto-fire event a new lock instead of a salvo.
		AbilitySystemComponent->SetNumericAttributeBase(URRWeaponAttributeSet::GetAmmoAttribute(), 0.f);
	}
}

void ARRHomingSmg::FireOnce()
{
	if (!CanFireShot() || Slots.IsEmpty())
	{
		return;
	}
	const int32 Slot = SalvoShotIndex % Slots.Num();
	++SalvoShotIndex;
	ARREnemy* Target = ResolveSlotTarget(Slot);
	const FVector TargetLocation = Target ? Target->GetActorLocation() : Slots[Slot].LastLocation;

	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the homing bullet"));
	const FRRShotPlacement Placement = GetShotPlacement();
	// The SMG ignores the aim: each bullet leaves toward its robot (flat), then homes on it.
	FVector ToTarget = TargetLocation - Placement.Origin;
	ToTarget.Z = 0.0;
	const float Yaw = ToTarget.SizeSquared() > 1.0 ? ToTarget.Rotation().Yaw : GetAimDirection().Rotation().Yaw;
	const FRotator ShotRotation(0.f, Yaw, 0.f);
	ARRProjectile* Projectile = SpawnShot(Placement, ShotRotation, Spec, GetPierceCount(), 0.f);
	if (!Projectile)
	{
		return;
	}
	if (ARRHomingBullet* Bullet = Cast<ARRHomingBullet>(Projectile))
	{
		Bullet->SetHomingTarget(this, Slot, Target);
	}
	if (IsValid(Projectile) && !Projectile->IsActorBeingDestroyed())
	{
		Projectile->SetLifeSpan(Projectile->GetLifeSpan() * HomingLifetimeScale);
	}
	SpawnMuzzleFlash(ShotRotation);
	PlayShotSound(Placement.Origin);
}

void ARRHomingSmg::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (IsLocking())
	{
		const TArray<ARREnemy*> Found = FindLockCandidates();
		Candidates.Reset();
		for (ARREnemy* Robot : Found)
		{
			FRRHomingLock& Lock = Candidates.AddDefaulted_GetRef();
			Lock.Robot = Robot;
			Lock.Life = Robot->GetPoolLifeCount();
			Lock.LastLocation = Robot->GetActorLocation();
		}
		// A4: no robot in range, no lock progress: the lock starts over until one is there for the full lock time.
		if (Found.IsEmpty() && AutoFire->IsFiring())
		{
			AutoFire->RestartReload();
		}
		PlaceMarkers(Found);
		return;
	}
	PlaceMarkers(GetLockedTargets());
}

void ARRHomingSmg::PlaceMarkers(const TArray<ARREnemy*>& Robots)
{
	UWorld* World = GetWorld();
	int32 Shown = 0;
	for (ARREnemy* Robot : Robots)
	{
		if (!IsValid(Robot) || !LockMarkerClass || !World)
		{
			continue;
		}
		if (!LockMarkers.IsValidIndex(Shown))
		{
			FActorSpawnParameters Params;
			Params.Owner = this;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			ARRLockMarker* NewMarker = World->SpawnActor<ARRLockMarker>(LockMarkerClass, FTransform::Identity, Params);
			if (!NewMarker)
			{
				break;
			}
			LockMarkers.Add(NewMarker);
		}
		ARRLockMarker* Marker = LockMarkers[Shown];
		if (!IsValid(Marker))
		{
			continue;
		}
		const UCapsuleComponent* Body = Robot->GetCapsuleComponent();
		const UCapsuleComponent* HitCapsule = Robot->GetHitCapsule() ? Robot->GetHitCapsule() : Body;
		FVector Location = Robot->GetActorLocation();
		if (Body)
		{
			Location.Z -= Body->GetScaledCapsuleHalfHeight();
		}
		Location.Z += Marker->GetFloorOffset();
		const float Scale = HitCapsule ? HitCapsule->GetScaledCapsuleRadius() / FMath::Max(Marker->GetReferenceRadius(), 1.f) : 1.f;
		Marker->SetActorLocation(Location);
		Marker->SetActorScale3D(FVector(Scale));
		Marker->SetActorHiddenInGame(false);
		++Shown;
	}
	for (int32 Index = Shown; Index < LockMarkers.Num(); ++Index)
	{
		if (IsValid(LockMarkers[Index]) && !LockMarkers[Index]->IsHidden())
		{
			LockMarkers[Index]->SetActorHiddenInGame(true);
		}
	}
}

void ARRHomingSmg::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (ARRLockMarker* Marker : LockMarkers)
	{
		if (IsValid(Marker))
		{
			Marker->Destroy();
		}
	}
	LockMarkers.Reset();
	Super::EndPlay(EndPlayReason);
}
