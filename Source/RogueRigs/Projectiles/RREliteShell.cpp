// Rogue Rigs - elite shooter shell (task-556, task-565): an orange danger zone on the ground at the aimed point and a shell always lobbed to it at a constant horizontal speed, landing as the zone circle fills.

#include "Projectiles/RREliteShell.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "Enemies/RRShooter.h"
#include "Telegraph/RRGroundTelegraphComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RREliteShell)

namespace RREliteShellPrivate
{
	/** Shortest flight (s): a target right under the muzzle still gets a (very quick) arc instead of a division by zero. */
	constexpr float MinFlightTime = 0.05f;

	/** Samples of the arc used to measure its length when placing the aim dots. */
	constexpr int32 AimArcSamples = 128;
}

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

	AimArc = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("AimArc"));
	AimArc->SetupAttachment(Root);
	AimArc->SetUsingAbsoluteLocation(true);
	AimArc->SetUsingAbsoluteRotation(true);
	AimArc->SetUsingAbsoluteScale(true);
	AimArc->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	AimArc->SetGenerateOverlapEvents(false);
	AimArc->SetCanEverAffectNavigation(false);
	AimArc->SetReceivesDecals(false);
	AimArc->CastShadow = false;
	AimArc->SetVisibleFlag(false);
}

FRRLobArc ARREliteShell::ComputeLobArcForTime(const FVector& Origin, const FVector& Center, float FlightTime, float InReferenceGravity, float InMinApexHeight)
{
	FRRLobArc Result;
	const double Flight = FMath::Max(static_cast<double>(FlightTime), static_cast<double>(RREliteShellPrivate::MinFlightTime));
	const double Dz = Center.Z - Origin.Z;
	const double RefGravity = FMath::Max(static_cast<double>(InReferenceGravity), 1.0);

	// Natural arc under the reference gravity, then the apex raised to the minimum (and over a higher landing point).
	const double NaturalVz = (Dz + 0.5 * RefGravity * Flight * Flight) / Flight;
	const double NaturalApex = NaturalVz > 0.0 ? NaturalVz * NaturalVz / (2.0 * RefGravity) : 0.0;
	const double Apex = FMath::Max3(NaturalApex, static_cast<double>(FMath::Max(InMinApexHeight, 0.f)), FMath::Max(Dz, 0.0));

	// z(t) = vz t - g t^2 / 2 peaks at Apex and ends at Dz at Flight: sqrt(g) = (sqrt(2 Apex) + sqrt(2 (Apex - Dz))) / Flight.
	const double RootUp = FMath::Sqrt(2.0 * Apex);
	const double RootDown = FMath::Sqrt(FMath::Max(2.0 * (Apex - Dz), 0.0));
	const double SqrtGravity = (RootUp + RootDown) / Flight;

	Result.FlightTime = static_cast<float>(Flight);
	Result.HorizontalSpeed = static_cast<float>(FVector::Dist2D(Origin, Center) / Flight);
	Result.Gravity = static_cast<float>(SqrtGravity * SqrtGravity);
	Result.VerticalSpeed = static_cast<float>(RootUp * SqrtGravity);
	Result.ApexHeight = static_cast<float>(Apex);
	Result.LaunchPitchDegrees = static_cast<float>(FMath::RadiansToDegrees(FMath::Atan2(static_cast<double>(Result.VerticalSpeed), static_cast<double>(Result.HorizontalSpeed))));
	return Result;
}

FRRLobArc ARREliteShell::ComputeLobArc(const FVector& Origin, const FVector& Center, float HorizontalSpeed, float InReferenceGravity, float InMinApexHeight)
{
	const double Distance = FVector::Dist2D(Origin, Center);
	const float FlightTime = HorizontalSpeed > 0.f ? static_cast<float>(Distance / HorizontalSpeed) : 0.f;
	return ComputeLobArcForTime(Origin, Center, FlightTime, InReferenceGravity, InMinApexHeight);
}

void ARREliteShell::InitShot(ARRShooter* InShooter, const FVector& Origin, const FVector& Center, float InZoneRadius, float InZoneDelay,
	float InHorizontalSpeed, float InReferenceGravity, float InMinApexHeight)
{
	Shooter = InShooter;
	LaunchOrigin = Origin;
	ZoneCenter = Center;
	ZoneRadius = FMath::Max(InZoneRadius, 0.f);
	ZoneDelay = FMath::Max(InZoneDelay, 0.f);
	ReferenceGravity = InReferenceGravity;
	MinApexHeight = FMath::Max(InMinApexHeight, 0.f);
	Arc = ComputeLobArc(Origin, Center, InHorizontalSpeed, ReferenceGravity, MinApexHeight);
	// Impact = commit + max(flight, zone delay): a short flight waits for the circle, a long one leaves before it appears.
	LaunchDelay = FMath::Max(0.f, ZoneDelay - Arc.FlightTime);
	ZoneShowDelay = FMath::Max(0.f, Arc.FlightTime - ZoneDelay);
	bLaunched = false;
	bZoneShown = false;
	bImpacted = false;
	MaxShellHeight = 0.f;
	ShotTime = GetWorld()->GetTimeSeconds();
	SetActorLocation(Center);

	GroundTelegraph->SetRadius(ZoneRadius);
	GroundTelegraph->SetMode(ERRGroundTelegraphMode::Danger);
	GroundTelegraph->SetProgress(0.f);
	UpdateAimArc();
	AimArc->SetVisibility(false);
	if (ZoneShowDelay <= 0.f)
	{
		bZoneShown = GroundTelegraph->Show();
		AimArc->SetVisibility(true);
	}
}

FVector ARREliteShell::GetArcPointAt(double FlightElapsed) const
{
	const double Flight = FMath::Max(static_cast<double>(Arc.FlightTime), UE_KINDA_SMALL_NUMBER);
	const double Time = FMath::Clamp(FlightElapsed, 0.0, Flight);
	// Constant horizontal speed; parabola in Z from the launch point.
	FVector Location = FMath::Lerp(LaunchOrigin, ZoneCenter, Time / Flight);
	Location.Z = LaunchOrigin.Z + Arc.VerticalSpeed * Time - 0.5 * Arc.Gravity * Time * Time;
	return Location;
}

void ARREliteShell::UpdateAimArc()
{
	const double Flight = FMath::Max(static_cast<double>(Arc.FlightTime), UE_KINDA_SMALL_NUMBER);
	const double Spacing = FMath::Max(static_cast<double>(AimArcDotSpacing), 1.0);
	const float Scale = AimArcDotSize / FMath::Max(AimArcMeshSize, 1.f);
	const float ZoneScale = Scale * FMath::Max(AimArcZoneDotScale, 1.f);
	const double Elapsed = ShotTime >= 0.0 ? GetWorld()->GetTimeSeconds() - ShotTime : 0.0;
	// March: the row moves away from the cannon; a dot leaves the launch point every Spacing / speed seconds.
	const double Phase = FMath::Fmod(FMath::Max(Elapsed, 0.0) * FMath::Max(static_cast<double>(AimArcMarchSpeed), 0.0), Spacing);
	const double ZoneRadiusSq = static_cast<double>(ZoneRadius) * ZoneRadius;
	auto MakeDot = [&](const FVector& Location)
	{
		const bool bInZone = FVector::DistSquared2D(Location, ZoneCenter) <= ZoneRadiusSq;
		return FTransform(FQuat::Identity, Location, FVector(bInZone ? ZoneScale : Scale));
	};

	// Arc length by samples; dots at Phase, Phase + Spacing, ... of arc length (none in the first half step, inside the
	// cannon), then a fixed dot on the zone centre: the arc always ends where the shell lands.
	TArray<FTransform> Dots;
	double Travelled = 0.0;
	double NextDot = Phase < Spacing * 0.5 ? Phase + Spacing : Phase;
	FVector Previous = GetArcPointAt(0.0);
	for (int32 Sample = 1; Sample <= RREliteShellPrivate::AimArcSamples; ++Sample)
	{
		const FVector Point = GetArcPointAt(Flight * Sample / RREliteShellPrivate::AimArcSamples);
		const double Step = FVector::Dist(Previous, Point);
		while (Step > 0.0 && Travelled + Step >= NextDot)
		{
			Dots.Add(MakeDot(FMath::Lerp(Previous, Point, (NextDot - Travelled) / Step)));
			NextDot += Spacing;
		}
		Travelled += Step;
		Previous = Point;
	}
	// A last moving dot too close to the centre gives way to the centre dot.
	while (Dots.Num() > 0 && FVector::Dist(Dots.Last().GetLocation(), ZoneCenter) < Spacing * 0.5)
	{
		Dots.Pop();
	}
	Dots.Add(MakeDot(ZoneCenter));

	if (Dots.Num() == AimArc->GetInstanceCount())
	{
		AimArc->BatchUpdateInstancesTransforms(0, Dots, true, true);
	}
	else
	{
		AimArc->ClearInstances();
		AimArc->AddInstances(Dots, false, true);
	}
}

int32 ARREliteShell::GetAimArcDotCount() const
{
	return AimArc->GetInstanceCount();
}

FVector ARREliteShell::GetAimArcDotLocation(int32 Index) const
{
	FTransform Transform;
	return AimArc->GetInstanceTransform(Index, Transform, true) ? Transform.GetLocation() : FVector::ZeroVector;
}

bool ARREliteShell::IsAimArcVisible() const
{
	return AimArc->IsVisible();
}

float ARREliteShell::GetZoneProgress() const
{
	if (ShotTime < 0.0)
	{
		return 0.f;
	}
	const double Elapsed = GetWorld()->GetTimeSeconds() - ShotTime - ZoneShowDelay;
	return ZoneDelay > 0.f ? static_cast<float>(FMath::Clamp(Elapsed / ZoneDelay, 0.0, 1.0)) : 1.f;
}

FVector ARREliteShell::GetShellLocationAt(double Elapsed) const
{
	const double Flight = FMath::Max(static_cast<double>(Arc.FlightTime), UE_KINDA_SMALL_NUMBER);
	const double Time = FMath::Clamp(Elapsed - LaunchDelay, 0.0, Flight);
	return GetArcPointAt(Time);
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
	if (!bZoneShown && Elapsed + 1e-4 >= ZoneShowDelay)
	{
		bZoneShown = GroundTelegraph->Show();
		AimArc->SetVisibility(true);
	}
	GroundTelegraph->SetProgress(GetZoneProgress());

	if (!bLaunched && Elapsed + 1e-4 >= LaunchDelay)
	{
		bLaunched = true;
		// The arm may have turned since the commit: the arc starts from the launch origin now, same flight time.
		LaunchOrigin = FiringShooter->GetGroundShotLaunchOrigin();
		Arc = ComputeLobArcForTime(LaunchOrigin, ZoneCenter, Arc.FlightTime, ReferenceGravity, MinApexHeight);
		// At the muzzle before OnLaunch: a trail activated there starts at the muzzle, not at the zone centre.
		ShellMesh->SetWorldLocation(LaunchOrigin);
		ShellMesh->SetVisibility(true);
		OnLaunch(LaunchOrigin, true);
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
		MaxShellHeight = FMath::Max(MaxShellHeight, static_cast<float>(Location.Z - LaunchOrigin.Z));
	}

	if (bZoneShown)
	{
		UpdateAimArc();
	}

	if (Elapsed + 1e-4 >= GetImpactDelay())
	{
		bImpacted = true;
		ShellMesh->SetVisibility(false);
		AimArc->SetVisibility(false);
		GroundTelegraph->Hide();
		const bool bHit = FiringShooter->ResolveGroundShotImpact(ZoneCenter, ZoneRadius);
		OnImpact(ZoneCenter, ZoneRadius, bHit);
		Destroy();
	}
}
