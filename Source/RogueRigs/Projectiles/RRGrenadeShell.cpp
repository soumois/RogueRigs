// Rogue Rigs - grenade shell: the thrown grenade of the grenade weapon, flies a fixed arc to its landing point and explodes there in a radius.

#include "Projectiles/RRGrenadeShell.h"

#include "AbilitySystemComponent.h"
#include "Audio/RRDistanceSound.h"
#include "Enemies/RREnemy.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Explosions/RRExplosionFX.h"
#include "Explosions/RRExplosionSubsystem.h"
#include "Grid/RRArenaGrid.h"
#include "Misc/PackageName.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "RogueRigs.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRGrenadeShell)

ARRGrenadeShell::ARRGrenadeShell(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Root")));
	SetActorEnableCollision(false);

	// The cartoon explosion of the barrel and the kamikaze (task-596 Q7: the existing look sized to Radius).
	ExplosionFXClass = TSoftClassPtr<ARRExplosionFX>(FSoftObjectPath(TEXT("/Game/RogueRigs/Blueprints/FX/BP_ExplosionFX_Barrel.BP_ExplosionFX_Barrel_C")));
}

void ARRGrenadeShell::Launch(const FVector& InStart, const FVector& InLanding, float InFlightTime, float InApexHeight, const FGameplayEffectSpecHandle& InDamageSpec,
	float InRadius, float InBlockDamage, ARRArenaGrid* InGrid)
{
	Start = InStart;
	Landing = InLanding;
	FlightTime = FMath::Max(InFlightTime, 0.f);
	ApexHeight = FMath::Max(InApexHeight, 0.f);
	DamageSpec = InDamageSpec;
	Radius = FMath::Max(InRadius, 0.f);
	BlockDamage = FMath::Max(InBlockDamage, 0.f);
	Grid = InGrid;
	Elapsed = 0.f;
	bLaunched = true;
	SetActorLocation(Start);

	TumbleAxis = FVector::ZeroVector;
	TumbleDriftAxis = FVector::ZeroVector;
	TumbleSpeed = 0.f;
	if (bTumble)
	{
		// Per throw: random start orientation, spin axis and speed; the drift axis is perpendicular to the spin axis.
		SetActorRotation(FQuat(FMath::VRand(), FMath::FRandRange(0.f, UE_TWO_PI)));
		TumbleAxis = FMath::VRand();
		const float SpeedMin = FMath::Max(TumbleSpeedMin, 0.f);
		TumbleSpeed = FMath::FRandRange(SpeedMin, FMath::Max(TumbleSpeedMax, SpeedMin));
		TumbleDriftAxis = FVector::CrossProduct(TumbleAxis, FMath::VRand()).GetSafeNormal();
		if (TumbleDriftAxis.IsNearlyZero())
		{
			TumbleDriftAxis = TumbleAxis.GetSafeNormal().ToOrientationQuat().GetRightVector();
		}
	}
}

void ARRGrenadeShell::StepTumble(float DeltaSeconds)
{
	if (TumbleSpeed <= 0.f || DeltaSeconds <= 0.f)
	{
		return;
	}
	if (TumbleAxisDrift > 0.f)
	{
		TumbleAxis = FQuat(TumbleDriftAxis, FMath::DegreesToRadians(TumbleAxisDrift * DeltaSeconds)).RotateVector(TumbleAxis).GetSafeNormal();
	}
	AddActorWorldRotation(FQuat(TumbleAxis, FMath::DegreesToRadians(TumbleSpeed * DeltaSeconds)));
}

FVector ARRGrenadeShell::GetFlightPoint(float Alpha) const
{
	const float A = FMath::Clamp(Alpha, 0.f, 1.f);
	// Straight line plus a parabola bump: 0 at both ends, ApexHeight at mid flight.
	return FMath::Lerp(Start, Landing, A) + FVector(0.f, 0.f, 4.f * ApexHeight * A * (1.f - A));
}

void ARRGrenadeShell::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!bLaunched || bExploded)
	{
		return;
	}
	Elapsed += DeltaSeconds;
	const float Alpha = FlightTime > 0.f ? Elapsed / FlightTime : 1.f;
	SetActorLocation(GetFlightPoint(Alpha));
	StepTumble(DeltaSeconds);
	if (Alpha >= 1.f)
	{
		Explode();
	}
}

TArray<ARREnemy*> ARRGrenadeShell::FindRobotsInRadius() const
{
	TArray<ARREnemy*> Robots;
	const UWorld* World = GetWorld();
	if (!World || Radius <= 0.f)
	{
		return Robots;
	}
	const double RadiusSquared = FMath::Square(static_cast<double>(Radius));
	for (TActorIterator<ARREnemy> It(World); It; ++It)
	{
		ARREnemy* Enemy = *It;
		if (IsValid(Enemy) && !Enemy->IsActorBeingDestroyed() && !Enemy->IsDead() && !URRActorPoolSubsystem::IsPooledIdle(Enemy)
			&& FVector::DistSquared2D(Enemy->GetActorLocation(), Landing) <= RadiusSquared)
		{
			Robots.Add(Enemy);
		}
	}
	return Robots;
}

void ARRGrenadeShell::Explode()
{
	if (bExploded)
	{
		return;
	}
	bExploded = true;
	SetActorLocation(Landing);

	// Robots only (never the miner); collected first, a hit can kill and recycle a robot.
	const TArray<ARREnemy*> Robots = FindRobotsInRadius();
	for (ARREnemy* Robot : Robots)
	{
		UAbilitySystemComponent* TargetASC = IsValid(Robot) ? Robot->GetAbilitySystemComponent() : nullptr;
		if (!TargetASC || !DamageSpec.IsValid())
		{
			continue;
		}
		// Death debris fly away from the blast (enemy-death); recorded before a possibly lethal hit.
		Robot->RecordHitDirection(Robot->GetActorLocation() - Landing);
		// One application per robot: the damage execution rolls the crit for each one.
		TargetASC->ApplyGameplayEffectSpecToSelf(*DamageSpec.Data);
		++RobotsHit;
	}

	DamageBlocks();
	SpawnExplosionLook();
	if (!ExplosionSoundEvent.IsNone())
	{
		FRRExplosionSound(ExplosionSoundEvent, Radius).PlayAt(this, Landing);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("%s: exploded at %s (radius %.0f, %d robots hit)"), *GetName(), *Landing.ToString(), Radius, RobotsHit);

	OnGrenadeExploded(Landing, Radius);
	OnExploded.Broadcast(Landing, Radius);
	Destroy();
}

void ARRGrenadeShell::DamageBlocks() const
{
	ARRArenaGrid* CurrentGrid = Grid.Get();
	if (!CurrentGrid || BlockDamage <= 0.f || Radius <= 0.f)
	{
		return;
	}
	// Barrels and black boxes take the hit like a bullet (task-596 Q7); no other block is touched.
	const float CellSize = FMath::Max(CurrentGrid->GetCellSize(), 1.f);
	const int32 Reach = FMath::CeilToInt32(Radius / CellSize) + 1;
	const FIntPoint CenterCell = CurrentGrid->GetCellAtWorld(Landing);
	const double RadiusSquared = FMath::Square(static_cast<double>(Radius));
	TSet<int32> BlackBoxesHit;
	for (int32 DY = -Reach; DY <= Reach; ++DY)
	{
		for (int32 DX = -Reach; DX <= Reach; ++DX)
		{
			const FIntPoint Cell = CenterCell + FIntPoint(DX, DY);
			// Outside the grid: Void, skipped below.
			const ERRCellType Type = CurrentGrid->GetCellType(Cell);
			if ((Type != ERRCellType::Barrel && Type != ERRCellType::BlackBox)
				|| FVector::DistSquared2D(CurrentGrid->GetCellCenter(Cell.X, Cell.Y), Landing) > RadiusSquared)
			{
				continue;
			}
			if (Type == ERRCellType::Barrel)
			{
				CurrentGrid->ApplyShotDamage(Cell, BlockDamage);
			}
			else if (Type == ERRCellType::BlackBox)
			{
				bool bAlreadyHit = false;
				BlackBoxesHit.Add(CurrentGrid->GetBlackBoxId(Cell), &bAlreadyHit);
				if (!bAlreadyHit)
				{
					CurrentGrid->ApplyShotDamage(Cell, BlockDamage);
				}
			}
		}
	}
}

void ARRGrenadeShell::SpawnExplosionLook() const
{
	UWorld* World = GetWorld();
	if (!World || ExplosionFXClass.IsNull())
	{
		return;
	}
	UClass* FXClass = ExplosionFXClass.Get();
	if (!FXClass && FPackageName::DoesPackageExist(ExplosionFXClass.ToSoftObjectPath().GetLongPackageName()))
	{
		FXClass = ExplosionFXClass.LoadSynchronous();
	}
	if (!FXClass || FXClass->HasAnyClassFlags(CLASS_Abstract))
	{
		return;
	}
	const URRExplosionSubsystem* Explosions = World->GetSubsystem<URRExplosionSubsystem>();
	const float VisualRadius = Explosions ? Explosions->GetVisualRadius(Radius) : Radius;
	const float HoldSeconds = Explosions ? Explosions->GetVisualHoldSeconds() : 0.1f;
	const FTransform SpawnTransform(Landing);
	ARRExplosionFX* FX = World->SpawnActorDeferred<ARRExplosionFX>(FXClass, SpawnTransform, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
	if (FX)
	{
		FX->SetRadius(VisualRadius);
		FX->SetHoldSeconds(HoldSeconds);
		FX->FinishSpawning(SpawnTransform);
	}
}
