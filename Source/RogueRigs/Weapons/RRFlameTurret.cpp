// Rogue Rigs - flame turret: a placed turret that turns its flame cone on the nearest robot and burns every robot inside the cone.

#include "Weapons/RRFlameTurret.h"

#include "Engine/World.h"
#include "Materials/MaterialInterface.h"
#include "RogueRigs.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRFlameLookComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRFlameTurret)

ARRFlameTurret::ARRFlameTurret(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	ProjectileClass = nullptr;

	FlameLook = CreateDefaultSubobject<URRFlameLookComponent>(TEXT("FlameLook"));
	FlameLook->SetupAttachment(Root);
}

bool ARRFlameTurret::InitFromLauncher(const ARRTurretLauncher& Launcher)
{
	const bool bArmedNow = Super::InitFromLauncher(Launcher);
	// The flame needs no bullet: the launcher's projectile class is not used.
	ProjectileClass = nullptr;
	if (Range <= 0.f || SpreadDeg <= 0.f)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: Range %.1f or SpreadDeg %.1f is not positive; the flame turret hits nothing."),
			*GetName(), Range, SpreadDeg);
	}
	return bArmedNow;
}

FRRFlameCone ARRFlameTurret::GetFlameCone() const
{
	FRRFlameCone Cone;
	Cone.Origin = GetShotOrigin();
	// A rock between the turret centre and the nozzle blocks too: the sight starts on the turret axis.
	Cone.SightOrigin = GetTargetingOrigin();
	Cone.Direction = GetAimDirection();
	Cone.Range = Range;
	Cone.HalfAngleDeg = SpreadDeg;
	return Cone;
}

TArray<ARREnemy*> ARRFlameTurret::FindFlameTargets() const
{
	return RRFlameCone::FindTargets(GetWorld(), GetFlameCone(), ArenaGrid.Get());
}

bool ARRFlameTurret::IsSpraying() const
{
	return bArmed && Target.IsValid() && AutoFire && AutoFire->IsFiring();
}

void ARRFlameTurret::FireOnce()
{
	if (GetWorld() == nullptr || Range <= 0.f || !IsValidTarget(Target.Get()))
	{
		return;
	}
	// The auto-fire may run before this tick's head turn: aim the nozzle first so the cone axis is current.
	UpdateHeadYaw();
	const FRRFlameCone Cone = GetFlameCone();
	const FGameplayEffectSpecHandle Spec = MakeShotDamageSpec(TEXT("the flame"));
	++ShotCount;
	FlameHitCount += RRFlameCone::ApplyTick(RRFlameCone::FindTargets(GetWorld(), Cone, ArenaGrid.Get()), Spec, Cone.Origin);
}

void ARRFlameTurret::BeginPlay()
{
	// The look is a world-space instanced mesh: keep it out of the blob shadow fit (ARRTurret::BeginPlay skips hidden meshes).
	if (FlameLook)
	{
		FlameLook->SetVisibility(false);
	}
	Super::BeginPlay();
	if (FlameLook)
	{
		FlameLook->SetVisibility(true);
		if (FlameMaterial)
		{
			FlameLook->SetMaterial(0, FlameMaterial);
		}
	}
}

void ARRFlameTurret::Tick(float DeltaSeconds)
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
