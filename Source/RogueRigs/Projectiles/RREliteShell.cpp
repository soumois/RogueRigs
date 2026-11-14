// Rogue Rigs - elite shooter shell (task-556): an orange danger zone on the ground at the aimed point, a shell flying to it (straight and fast with sight, lobbed over rock without), impact at the end of the zone delay.

#include "Projectiles/RREliteShell.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "Enemies/RRShooter.h"
#include "Telegraph/RRGroundTelegraphComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RREliteShell)

ARREliteShell::ARREliteShell(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	GroundTelegraph = CreateDefaultSubobject<URRGroundTelegraphComponent>(TEXT("GroundTelegraph"));
	GroundTelegraph->SetupAttachment(Root);
	GroundTelegraph->SetMode(ERRGroundTelegraphMode::Danger);

	ShellMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ShellMesh"));
	ShellMesh->SetupAttachment(Root);
	ShellMesh->SetUsingAbsoluteLocation(true);
	ShellMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	ShellMesh->SetGenerateOverlapEvents(false);
	ShellMesh->SetCanEverAffectNavigation(false);
	ShellMesh->SetReceivesDecals(false);
	ShellMesh->CastShadow = false;
	ShellMesh->SetVisibleFlag(false);
}

void ARREliteShell::InitShot(ARRShooter* InShooter, const FVector& Origin, const FVector& Center, float InZoneRadius, float InZoneDelay, bool bInLobbed,
	float StraightSpeed, float InLobApexHeight)
{
	Shooter = InShooter;
	LaunchOrigin = Origin;
	ZoneCenter = Center;
	ZoneRadius = FMath::Max(InZoneRadius, 0.f);
	ZoneDelay = FMath::Max(InZoneDelay, 0.f);
	bLobbed = bInLobbed;
	LobApexHeight = FMath::Max(InLobApexHeight, 0.f);
	const double FlightTime = StraightSpeed > 0.f ? FVector::Dist(Origin, Center) / StraightSpeed : 0.0;
	LaunchDelay = bLobbed ? 0.f : static_cast<float>(FMath::Max(0.0, ZoneDelay - FlightTime));
	bLaunched = false;
	bImpacted = false;
	MaxShellHeight = 0.f;
	ShotTime = GetWorld()->GetTimeSeconds();
	SetActorLocation(Center);

	GroundTelegraph->SetRadius(ZoneRadius);
	GroundTelegraph->SetMode(ERRGroundTelegraphMode::Danger);
	GroundTelegraph->SetProgress(0.f);
	GroundTelegraph->Show();
}

float ARREliteShell::GetZoneProgress() const
{
	if (ShotTime < 0.0)
	{
		return 0.f;
	}
	const double Elapsed = GetWorld()->GetTimeSeconds() - ShotTime;
	return ZoneDelay > 0.f ? static_cast<float>(FMath::Clamp(Elapsed / ZoneDelay, 0.0, 1.0)) : 1.f;
}

FVector ARREliteShell::GetShellLocationAt(double Elapsed) const
{
	const double Flight = FMath::Max(static_cast<double>(ZoneDelay - LaunchDelay), UE_KINDA_SMALL_NUMBER);
	const double Alpha = FMath::Clamp((Elapsed - LaunchDelay) / Flight, 0.0, 1.0);
	FVector Location = FMath::Lerp(LaunchOrigin, ZoneCenter, Alpha);
	if (bLobbed)
	{
		// Parabola through both ends, LobApexHeight above the higher end at mid-flight.
		const double Apex = FMath::Max(LaunchOrigin.Z, ZoneCenter.Z) + LobApexHeight;
		const double MidZ = 0.5 * (LaunchOrigin.Z + ZoneCenter.Z);
		Location.Z += 4.0 * (Apex - MidZ) * Alpha * (1.0 - Alpha);
	}
	return Location;
}

void ARREliteShell::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (bImpacted || ShotTime < 0.0)
	{
		return;
	}

	// The zone and the shell vanish with their shooter (ground-telegraph: the signal disappears with its owner).
	ARRShooter* FiringShooter = Shooter.Get();
	if (!FiringShooter || FiringShooter->IsActorBeingDestroyed() || FiringShooter->IsDead())
	{
		Destroy();
		return;
	}

	const double Elapsed = GetWorld()->GetTimeSeconds() - ShotTime;
	GroundTelegraph->SetProgress(GetZoneProgress());

	if (!bLaunched && Elapsed + 1e-4 >= LaunchDelay)
	{
		bLaunched = true;
		LaunchOrigin = FiringShooter->GetAimOrigin();
		ShellMesh->SetVisibility(true);
		OnLaunch(LaunchOrigin, bLobbed);
	}
	if (bLaunched)
	{
		const FVector Location = GetShellLocationAt(Elapsed);
		ShellMesh->SetWorldLocation(Location);
		const FVector Velocity = GetShellLocationAt(Elapsed + 0.02) - Location;
		if (!Velocity.IsNearlyZero())
		{
			ShellMesh->SetWorldRotation(Velocity.Rotation());
		}
		MaxShellHeight = FMath::Max(MaxShellHeight, static_cast<float>(Location.Z - ZoneCenter.Z));
	}

	if (Elapsed + 1e-4 >= ZoneDelay)
	{
		bImpacted = true;
		ShellMesh->SetVisibility(false);
		GroundTelegraph->Hide();
		const bool bHit = FiringShooter->ResolveGroundShotImpact(ZoneCenter, ZoneRadius);
		OnImpact(ZoneCenter, ZoneRadius, bHit);
		Destroy();
	}
}
