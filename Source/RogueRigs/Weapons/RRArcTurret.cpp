// Rogue Rigs - arc turret: a placed turret that pulses its damage on every robot within its Radius in grid line of sight.

#include "Weapons/RRArcTurret.h"

#include "AbilitySystemComponent.h"
#include "Enemies/RREnemy.h"
#include "Components/MeshComponent.h"
#include "EngineUtils.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Misc/App.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "RogueRigs.h"
#include "Weapons/RRTurretLauncher.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRArcTurret)

ARRArcTurret::ARRArcTurret(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void ARRArcTurret::BeginPlay()
{
	Super::BeginPlay();
	if (OrbMaterialSlot.IsNone())
	{
		return;
	}
	TInlineComponentArray<UMeshComponent*> Meshes(this);
	for (UMeshComponent* Mesh : Meshes)
	{
		const int32 SlotIndex = Mesh->GetMaterialIndex(OrbMaterialSlot);
		if (SlotIndex != INDEX_NONE)
		{
			OrbMaterial = Mesh->CreateDynamicMaterialInstance(SlotIndex);
			break;
		}
	}
	if (OrbMaterial)
	{
		OrbMaterial->SetScalarParameterValue(OrbFlashParameter, 0.f);
	}
}

void ARRArcTurret::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateOrbFlash(DeltaSeconds);
}

float ARRArcTurret::OrbFlashAlpha(float Elapsed, float Duration)
{
	if (Duration <= 0.f || Elapsed < 0.f || Elapsed >= Duration)
	{
		return 0.f;
	}
	const float Rise = Duration * OrbFlashRiseFraction;
	return Elapsed < Rise ? Elapsed / Rise : 1.f - (Elapsed - Rise) / (Duration - Rise);
}

void ARRArcTurret::StartOrbFlash()
{
	OrbFlashElapsed = 0.f;
}

void ARRArcTurret::UpdateOrbFlash(float DeltaSeconds)
{
	if (OrbFlashElapsed < 0.f)
	{
		return;
	}
	OrbFlashElapsed += DeltaSeconds;
	OrbFlashValue = OrbFlashPeak * OrbFlashAlpha(OrbFlashElapsed, OrbFlashDuration);
	if (OrbFlashElapsed >= OrbFlashDuration)
	{
		OrbFlashElapsed = -1.f;
		OrbFlashValue = 0.f;
	}
	if (OrbMaterial)
	{
		OrbMaterial->SetScalarParameterValue(OrbFlashParameter, OrbFlashValue);
	}
}

bool ARRArcTurret::InitFromLauncher(const ARRTurretLauncher& Launcher)
{
	const bool bArmedNow = Super::InitFromLauncher(Launcher);
	// The pulse reach is the Radius column; targeting (IsValidTarget, FindNearestTarget) reads Range.
	Range = AreaRadius;
	if (AreaRadius <= 0.f)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: Radius %.1f is not positive; the arc turret never pulses."), *GetName(), AreaRadius);
	}
	return bArmedNow;
}

TArray<ARREnemy*> ARRArcTurret::FindPulseTargets() const
{
	TArray<ARREnemy*> Targets;
	const UWorld* World = GetWorld();
	if (!World || Range <= 0.f)
	{
		return Targets;
	}
	const FVector Origin = GetTargetingOrigin();
	const double RangeSquared = FMath::Square(static_cast<double>(Range));
	for (TActorIterator<ARREnemy> It(World); It; ++It)
	{
		ARREnemy* Enemy = *It;
		// Cheap distance filter first; the sight check (grid walk) in IsValidTarget.
		if (FVector::DistSquared2D(Origin, Enemy->GetActorLocation()) <= RangeSquared && IsValidTarget(Enemy))
		{
			Targets.Add(Enemy);
		}
	}
	return Targets;
}

void ARRArcTurret::FireOnce()
{
	const TArray<ARREnemy*> Targets = FindPulseTargets();
	if (Targets.IsEmpty())
	{
		return;
	}
	// The head faces the locked robot (no visible effect on the placeholder body, kept for a later mesh).
	UpdateHeadYaw();

	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the pulse"));
	const FVector Origin = GetTargetingOrigin();
	TArray<FVector> HitLocations;
	HitLocations.Reserve(Targets.Num());
	for (ARREnemy* Enemy : Targets)
	{
		HitLocations.Add(Enemy->GetActorLocation());
		UAbilitySystemComponent* TargetASC = Enemy->GetAbilitySystemComponent();
		if (!TargetASC || !Spec.IsValid())
		{
			continue;
		}
		// Death debris fly away from the turret (enemy-death); recorded before a possibly lethal hit.
		Enemy->RecordHitDirection(Enemy->GetActorLocation() - Origin);
		// One application per robot: the damage execution rolls the crit for each one.
		TargetASC->ApplyGameplayEffectSpecToSelf(*Spec.Data);
		++PulseHitCount;
	}
	++ShotCount;
	const FVector ArcOrigin = Muzzle->GetComponentLocation();
	SpawnPulseLook(ArcOrigin, HitLocations);
	StartOrbFlash();
	OnArcPulse(ArcOrigin, HitLocations, Range);
}

void ARRArcTurret::SpawnPulseLook(const FVector& ArcOrigin, const TArray<FVector>& HitLocations) const
{
	// Niagara never runs without rendering (-nullrhi, commandlets).
	UWorld* World = GetWorld();
	if (!World || !FApp::CanEverRender())
	{
		return;
	}
	if (ArcSystem)
	{
		for (const FVector& End : HitLocations)
		{
			if (UNiagaraComponent* Arc = UNiagaraFunctionLibrary::SpawnSystemAtLocation(World, ArcSystem, ArcOrigin, FRotator::ZeroRotator,
				FVector::OneVector, true, false))
			{
				Arc->SetVariableVec3(ArcEndParameter, End);
				Arc->Activate(true);
			}
		}
	}
	if (RingSystem)
	{
		if (UNiagaraComponent* Ring = UNiagaraFunctionLibrary::SpawnSystemAtLocation(World, RingSystem,
			GetActorLocation() + FVector(0.f, 0.f, RingHeight), FRotator::ZeroRotator, FVector::OneVector, true, false))
		{
			Ring->SetVariableFloat(RingRadiusParameter, Range);
			Ring->Activate(true);
		}
	}
}
