// Rogue Rigs - shooter robot: closes in to its hold distance and never backs away from the miner, fires dodgeable shots with grid line of sight while on screen, telegraphs each shot with a targeting laser (C++ state machine Approach, Hold, Reposition, Aim, Dead).

#include "Enemies/RRShooter.h"

#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Damage/RRGE_DamageFlat.h"
#include "Enemies/RREnemySpawner.h"
#include "Engine/World.h"
#include "FlowField/RREnemyMovementComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Player/RRMiner.h"
#include "Projectiles/RREliteShell.h"
#include "Projectiles/RREnemyProjectile.h"
#include "RogueRigs.h"
#include "World/RRWorld.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRShooter)

ARRShooter::ARRShooter(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	StatsRowName = TEXT("Shooter");
	// XP burst on death (task-027-01): the row XPValue split over 6 cubes.
	XPCubeCount = 6;
	// The movement arrives at the preferred distance itself (the ring is the engage range).
	ArrivalRangeRatio = 1.f;
	// Baked clips (task-284-05): walk = clip 0 while moving; rest = clip 2 held (rows 31..46, rest pose, not used by the aim
	// and fire clips 1 and 3 of task-287) while stopped.
	RestClipId = 2.f;
	DamageEffectClass = URRGE_DamageFlat::StaticClass();
	ProjectileClass = ARREnemyProjectile::StaticClass();
	GroundShotShellClass = ARREliteShell::StaticClass();

	// 1.0 x the miner's capsule (enemy-shooter size, provisional). Editable in the Blueprint.
	GetCapsuleComponent()->InitCapsuleSize(34.f, 88.f);

	// Muzzle 50 uu above the floor (the weapons' shot height, below the block height) and 40 uu in front.
	MuzzlePoint = CreateDefaultSubobject<USceneComponent>(TEXT("MuzzlePoint"));
	MuzzlePoint->SetupAttachment(GetCapsuleComponent());
	MuzzlePoint->SetRelativeLocation(FVector(40.f, 0.f, -88.f + 50.f));

	LaserBeam = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LaserBeam"));
	LaserBeam->SetupAttachment(MuzzlePoint);
	LaserBeam->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	LaserBeam->SetGenerateOverlapEvents(false);
	LaserBeam->SetCanEverAffectNavigation(false);
	LaserBeam->CastShadow = false;
	LaserBeam->SetVisibleFlag(false);
}

void ARRShooter::BeginPlay()
{
	Super::BeginPlay();

	EnemyMovement->SetArrivalDistance(Stats.PreferredDistance * ArrivalRangeRatio);
	// Within the hold distance every flow-field step is stripped of its away-from-the-miner part (it never backs away).
	EnemyMovement->SetDirectionFilter([this](const FVector& Direction, const FVector& Goal)
	{
		return FVector::Dist2D(GetActorLocation(), Goal) <= GetRingOuterDistance() ? MakeNonRetreatingDirection(Direction, Goal) : Direction;
	});
	EnterState(ERRShooterState::Approach);
}

AActor* ARRShooter::GetAimTarget() const
{
	return State == ERRShooterState::Aim ? AimTarget.Get() : nullptr;
}

FVector ARRShooter::GetAimOrigin() const
{
	return MuzzlePoint->GetComponentLocation();
}

FVector ARRShooter::GetAimTargetPoint() const
{
	const FVector Origin = GetAimOrigin();
	const AActor* Target = AimTarget.IsValid() ? static_cast<const AActor*>(AimTarget.Get()) : CachedTarget.Get();
	if (!Target)
	{
		return Origin;
	}
	const FVector TargetLocation = Target->GetActorLocation();
	return FVector(TargetLocation.X, TargetLocation.Y, Origin.Z);
}

float ARRShooter::GetLaserLength() const
{
	const FVector Origin = GetAimOrigin();
	const FVector Point = GetAimTargetPoint();
	const float Distance = FVector::Dist2D(Origin, Point);
	const ARRArenaGrid* Grid = CachedGrid.Get();
	return Grid ? Grid->GetClearDistance(Origin, Point - Origin, Distance) : Distance;
}

bool ARRShooter::IsOnScreen() const
{
	FBox2D Rectangle(ForceInit);
	if (bHasViewOverride)
	{
		Rectangle = ViewOverride;
	}
	else
	{
		const ARRArenaGrid* Grid = CachedGrid.IsValid() ? CachedGrid.Get() : RRWorld::FindArenaGrid(GetWorld());
		const AActor* CameraOwner = CachedTarget.IsValid() ? CachedTarget.Get() : RRWorld::FindLivingMiner(GetWorld());
		if (!Grid || !ARREnemySpawner::ComputeCameraViewRectangle(GetWorld(), Grid->GetActorLocation().Z, CameraOwner, Rectangle))
		{
			return false;
		}
	}
	return Rectangle.bIsValid && Rectangle.IsInsideOrOn(FVector2D(GetActorLocation()));
}

void ARRShooter::SetViewRectangleOverride(FBox2D Rectangle)
{
	ViewOverride = Rectangle;
	bHasViewOverride = true;
}

void ARRShooter::EnterState(ERRShooterState NewState)
{
	const bool bWasAiming = State == ERRShooterState::Aim && NewState != ERRShooterState::Aim;
	if (bWasAiming)
	{
		LaserBeam->SetVisibility(false);
		AimTarget.Reset();
		OnAimEnd();
	}
	State = NewState;
	MarkStateStart();

	if (NewState == ERRShooterState::Dead)
	{
		// The base death stops the movement.
		return;
	}
	if (NewState == ERRShooterState::Reposition)
	{
		// Detour without sight: walk the flow field like a chaser, no arrival stop, until sight returns.
		EnemyMovement->SetArrivalDistance(0.f);
	}
	// The flow field drives Approach and Reposition; Hold and Aim stand still.
	const bool bMoving = NewState == ERRShooterState::Approach || NewState == ERRShooterState::Reposition;
	SetMovementActive(bMoving);

	// Clips (task-287-02): a movement change already wrote the walk loop; Aim stays stopped, so its clip goes here.
	if (NewState == ERRShooterState::Aim)
	{
		PlayClip(AimClipId, 0.0);
	}
	else if (bWasAiming && !bMoving && !bLeavingAimForShot)
	{
		// Cancelled aim (or no target): back to the rest pose. A shot plays the fire clip instead (Fire).
		PlayMovementClip();
	}
}

void ARRShooter::UpdateBehavior(float DeltaSeconds)
{
	if (State == ERRShooterState::Dead)
	{
		return;
	}

	ARRMiner* Target = FindTarget();
	if (!Target)
	{
		bHasSight = false;
		if (State != ERRShooterState::Hold)
		{
			EnterState(ERRShooterState::Hold);
		}
		return;
	}

	const FVector Location = GetActorLocation();
	const FVector TargetLocation = Target->GetActorLocation();
	const float Distance = FVector::Dist2D(Location, TargetLocation);
	const ARRArenaGrid* Grid = GetGrid();
	bHasSight = Grid && Distance <= Stats.AttackRange && Grid->HasLineOfSight(Location, TargetLocation);
	if (IsElite())
	{
		UpdateEliteBehavior(Target, Distance);
		return;
	}
	const bool bCanFire = bHasSight && IsOnScreen();
	const double Now = GetWorld()->GetTimeSeconds();

	if (State == ERRShooterState::Aim)
	{
		if (!bCanFire || AimTarget.Get() != Target)
		{
			// Sight, range or screen lost: the aim is cancelled without a shot (the cadence is not consumed).
			EnterState(ERRShooterState::Hold);
		}
		else
		{
			FaceTarget(Target);
			if (HasStateLasted(Stats.WindUp))
			{
				// OnAimEnd, then the shot and OnFire (order unchanged); the fire clip replaces the rest pose.
				bLeavingAimForShot = true;
				EnterState(ERRShooterState::Hold);
				bLeavingAimForShot = false;
				Fire(Target);
			}
			else
			{
				UpdateLaserBeam();
			}
			return;
		}
	}
	else if (bCanFire && Now + TimeTolerance >= GetNextAimTime())
	{
		StartAim(Target);
		return;
	}

	UpdateMovement(Target, Distance);
}

void ARRShooter::UpdateMovement(const ARRMiner* Target, float Distance)
{
	const float PreferredDistance = Stats.PreferredDistance;
	const float OuterDistance = GetRingOuterDistance();

	switch (State)
	{
	case ERRShooterState::Approach:
		// With sight it stops at the preferred distance; without sight it keeps closing in until it sees the target.
		EnemyMovement->SetArrivalDistance(bHasSight ? PreferredDistance * ArrivalRangeRatio : 0.f);
		// Arrived (the movement stops at the preferred distance) or already inside it.
		if (bHasSight && (Distance <= PreferredDistance || EnemyMovement->HasArrived()))
		{
			EnterState(ERRShooterState::Hold);
		}
		else if (!bHasSight && Distance <= OuterDistance)
		{
			// In range without sight: detour around the rock along the flow field.
			EnterState(ERRShooterState::Reposition);
		}
		break;

	case ERRShooterState::Hold:
		if (Distance > OuterDistance)
		{
			EnterState(ERRShooterState::Approach);
		}
		else if (!bHasSight)
		{
			EnterState(ERRShooterState::Reposition);
		}
		// With sight it stays put, however close the miner comes (it never backs away).
		break;

	case ERRShooterState::Reposition:
		if (Distance > OuterDistance)
		{
			EnterState(ERRShooterState::Approach);
		}
		else if (bHasSight)
		{
			// Sight regained: stop here and fire.
			EnterState(ERRShooterState::Hold);
		}
		break;

	case ERRShooterState::Aim:
	case ERRShooterState::Dead:
		break;
	}
}

float ARRShooter::GetRingOuterDistance() const
{
	return FMath::Min(Stats.PreferredDistance + Stats.PreferredDistanceTolerance, Stats.AttackRange);
}

double ARRShooter::GetNextAimTime() const
{
	if (ShotCount == 0)
	{
		return 0.0;
	}
	// The aim is part of the interval: continuous shots are 1 / AttackRate apart.
	const double Interval = Stats.AttackRate > 0.f ? 1.0 / Stats.AttackRate : 0.0;
	return LastShotTime + FMath::Max(0.0, Interval - Stats.WindUp);
}

void ARRShooter::StartAim(ARRMiner* Target)
{
	EnterState(ERRShooterState::Aim);
	AimTarget = Target;
	LastAimStartTime = GetWorld()->GetTimeSeconds();
	FaceTarget(Target);
	UpdateLaserBeam();
	OnAimStart(Target);
}

void ARRShooter::Fire(const ARRMiner* Target)
{
	++ShotCount;
	LastShotTime = GetWorld()->GetTimeSeconds();
	// Recoil, back to the aim pose by FireClipDuration; its end returns to the movement clip (OnAnimClipEnded).
	PlayClip(FireClipId, FireClipDuration);

	if (!ProjectileClass || Stats.ProjectileSpeed <= 0.f)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no shot fired (projectile class %s, speed %.0f)."), *GetName(), *GetNameSafe(ProjectileClass), Stats.ProjectileSpeed);
		OnFire();
		return;
	}

	const FVector Origin = GetAimOrigin();
	const FVector TargetLocation = Target->GetActorLocation();
	FVector Direction = FVector(TargetLocation.X - Origin.X, TargetLocation.Y - Origin.Y, 0.f).GetSafeNormal();
	if (Direction.IsNearlyZero())
	{
		Direction = GetActorForwardVector();
	}
	const float Lifetime = Stats.AttackRange / Stats.ProjectileSpeed;
	ARRProjectile::SpawnProjectile(GetWorld(), ProjectileClass, FTransform(Direction.Rotation(), Origin), this, this,
		MakeDamageSpec(DamageEffectClass, Stats.Damage), Stats.ProjectileSpeed, Lifetime);
	OnFire();
}

void ARRShooter::UpdateEliteBehavior(ARRMiner* Target, float Distance)
{
	const double Now = GetWorld()->GetTimeSeconds();
	if (State == ERRShooterState::Aim)
	{
		// Committed: the zone is down, the robot waits facing it until the straight shell leaves.
		FaceLocation(GroundShotCenter);
		if (Now + TimeTolerance >= GroundShotAimEndTime)
		{
			bLeavingAimForShot = true;
			EnterState(ERRShooterState::Hold);
			bLeavingAimForShot = false;
			PlayClip(FireClipId, FireClipDuration);
			OnFire();
		}
		return;
	}

	const bool bReady = ShotCount == 0 || Now + TimeTolerance >= LastShotTime + GroundShotInterval;
	if (bReady && Distance <= Stats.AttackRange && IsOnScreen())
	{
		FireGroundShot(Target);
		if (State == ERRShooterState::Aim)
		{
			return;
		}
	}
	UpdateMovement(Target, Distance);
}

void ARRShooter::FireGroundShot(ARRMiner* Target)
{
	const UWorld* World = GetWorld();
	const double Now = World->GetTimeSeconds();
	++ShotCount;
	LastShotTime = Now;

	// The zone lies on the floor at the miner's position at the shot (the grid's floor height; the miner's feet without a grid).
	const FVector TargetLocation = Target->GetActorLocation();
	const ARRArenaGrid* Grid = CachedGrid.Get();
	const float FloorZ = Grid ? static_cast<float>(Grid->GetActorLocation().Z)
		: static_cast<float>(TargetLocation.Z - Target->GetSimpleCollisionHalfHeight());
	GroundShotCenter = FVector(TargetLocation.X, TargetLocation.Y, FloorZ);
	FaceLocation(GroundShotCenter);

	// Arm to the launch angle (task-565): the launch origin turns with the arm, so the angle is computed again from it.
	// A few passes converge (the muzzle moves little with the angle); the last origin is the one of the last angle.
	SetArmPitch(0.f);
	FRRLobArc Arc;
	for (int32 Pass = 0; Pass < 4; ++Pass)
	{
		Arc = ARREliteShell::ComputeLobArc(GetGroundShotLaunchOrigin(), GroundShotCenter, GroundShotLobSpeed, GroundShotLobGravity, GroundShotMinApexHeight);
		SetArmPitch(Arc.LaunchPitchDegrees);
	}
	const FVector LaunchOrigin = GetGroundShotLaunchOrigin();

	ARREliteShell* Shell = nullptr;
	if (GroundShotShellClass)
	{
		FActorSpawnParameters Params;
		Params.Owner = this;
		Params.Instigator = this;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		Shell = GetWorld()->SpawnActor<ARREliteShell>(GroundShotShellClass, GroundShotCenter, FRotator::ZeroRotator, Params);
	}
	if (!Shell)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no elite ground shot (shell class %s)."), *GetName(), *GetNameSafe(GroundShotShellClass));
		PlayClip(FireClipId, FireClipDuration);
		OnFire();
		return;
	}
	Shell->InitShot(this, LaunchOrigin, GroundShotCenter, GroundShotRadius, GroundShotDelay, GroundShotLobSpeed, GroundShotLobGravity, GroundShotMinApexHeight);
	LastGroundShot = Shell;
	UE_LOG(LogRogueRigs, Verbose, TEXT("%s: elite ground shot %d at t=%.3f, flight %.2f s, apex %.0f uu, pitch %.1f deg, launch in %.2f s, zone in %.2f s."),
		*GetName(), ShotCount, Now, Shell->GetArc().FlightTime, Shell->GetArc().ApexHeight, Arc.LaunchPitchDegrees, Shell->GetLaunchDelay(), Shell->GetZoneShowDelay());

	if (Shell->GetLaunchDelay() > 0.f)
	{
		// Short flight: aim pose, arm raised, until the shell leaves (no laser: the zone is the telegraph).
		GroundShotAimEndTime = Now + Shell->GetLaunchDelay();
		EnterState(ERRShooterState::Aim);
		AimTarget = Target;
		LastAimStartTime = Now;
		OnAimStart(Target);
	}
	else
	{
		// Flight at least the fill: the shell leaves now, the zone appears later.
		PlayClip(FireClipId, FireClipDuration);
		OnFire();
	}
}

FVector ARRShooter::GetGroundShotLaunchOrigin() const
{
	// SetArmPitch turns MuzzlePoint with the arm: the muzzle is the launch point.
	return GetAimOrigin();
}

void ARRShooter::SetArmPitch(float Degrees)
{
	const bool bWasRaised = !FMath::IsNearlyZero(ArmPitchDegrees);
	const bool bRaise = !FMath::IsNearlyZero(Degrees);
	if (!bWasRaised && bRaise)
	{
		// Rest muzzle of the aim pose (the Blueprint may move it, e.g. OnBecameElite): kept to turn it and to restore it.
		MuzzleRestLocation = MuzzlePoint->GetRelativeLocation();
	}
	ArmPitchDegrees = bRaise ? Degrees : 0.f;
	if (bRaise)
	{
		// Shoulder in the capsule's frame: mesh origin on the floor (capsule bottom), scaled like the elite body.
		const FVector Pivot = GroundShotArmPivot * GetEliteVisualScale() - FVector(0.f, 0.f, GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight());
		const FVector Offset = MuzzleRestLocation - Pivot;
		double Sin = 0.0;
		double Cos = 1.0;
		FMath::SinCos(&Sin, &Cos, FMath::DegreesToRadians(static_cast<double>(Degrees)));
		// Pitch up about the robot's right axis: forward turns toward up (the body material turns the arm the same way).
		MuzzlePoint->SetRelativeLocation(Pivot + FVector(Offset.X * Cos - Offset.Z * Sin, Offset.Y, Offset.X * Sin + Offset.Z * Cos));
	}
	else if (bWasRaised)
	{
		MuzzlePoint->SetRelativeLocation(MuzzleRestLocation);
	}
	if (AnimatedMesh)
	{
		AnimatedMesh->SetCustomPrimitiveDataFloat(ArmPitchDataIndex, FMath::DegreesToRadians(ArmPitchDegrees));
	}
}

bool ARRShooter::ResolveGroundShotImpact(const FVector& Center, float Radius)
{
	if (IsDead())
	{
		return false;
	}
	ARRMiner* Target = FindTarget();
	if (!Target || FVector::Dist2D(Target->GetActorLocation(), Center) > Radius)
	{
		return false;
	}
	// Only the miner: no terrain damage, no robot damage (task-556 Q3).
	return ApplyDamageSpecTo(Target->GetAbilitySystemComponent(), DamageEffectClass, Stats.Damage);
}

void ARRShooter::FaceLocation(const FVector& Location)
{
	const FVector ToLocation = Location - GetActorLocation();
	if (!ToLocation.IsNearlyZero())
	{
		SetActorRotation(FRotator(0.f, ToLocation.Rotation().Yaw, 0.f));
	}
}

void ARRShooter::FaceTarget(const AActor* Target)
{
	if (!Target)
	{
		return;
	}
	const FVector ToTarget = Target->GetActorLocation() - GetActorLocation();
	if (!ToTarget.IsNearlyZero())
	{
		SetActorRotation(FRotator(0.f, ToTarget.Rotation().Yaw, 0.f));
	}
}

void ARRShooter::UpdateLaserBeam()
{
	const FVector Origin = GetAimOrigin();
	FVector Direction = GetAimTargetPoint() - Origin;
	Direction.Z = 0.f;
	Direction = Direction.GetSafeNormal();
	if (Direction.IsNearlyZero())
	{
		Direction = GetActorForwardVector();
	}
	const float Length = GetLaserLength();
	const float Thickness = LaserThickness / LaserMeshSize;
	LaserBeam->SetWorldLocationAndRotation(Origin + Direction * (Length * 0.5f), Direction.Rotation());
	LaserBeam->SetWorldScale3D(FVector(FMath::Max(Length, KINDA_SMALL_NUMBER) / LaserMeshSize, Thickness, Thickness));
	LaserBeam->SetVisibility(Length > 0.f);
}

FVector ARRShooter::MakeNonRetreatingDirection(const FVector& Direction, const FVector& TargetLocation) const
{
	const FVector Location = GetActorLocation();
	const FVector Away = FVector(Location.X - TargetLocation.X, Location.Y - TargetLocation.Y, 0.f).GetSafeNormal();
	const double AwayPart = FVector::DotProduct(Direction, Away);
	if (Away.IsNearlyZero() || AwayPart <= 0.0)
	{
		return Direction;
	}
	// Slide around the target instead: the tangential part, nudged inward so the distance never grows.
	const FVector Tangent = Direction - Away * AwayPart;
	if (Tangent.IsNearlyZero(1.e-3))
	{
		return FVector::ZeroVector;
	}
	return (Tangent.GetSafeNormal() - Away * RepositionInwardBias).GetSafeNormal();
}

ARRArenaGrid* ARRShooter::GetGrid()
{
	if (!CachedGrid.IsValid())
	{
		CachedGrid = RRWorld::FindArenaGrid(GetWorld());
	}
	return CachedGrid.Get();
}

void ARRShooter::HandleDeath(AActor* DeathInstigator)
{
	if (State != ERRShooterState::Dead)
	{
		EnterState(ERRShooterState::Dead);
	}
	Super::HandleDeath(DeathInstigator);
	// The base death shows every mesh again; the laser stays off.
	LaserBeam->SetVisibility(false);
}

void ARRShooter::ResetForNewLife()
{
	Super::ResetForNewLife();
	AimTarget.Reset();
	bHasSight = false;
	bHasViewOverride = false;
	LastShotTime = -1.0;
	LastAimStartTime = -1.0;
	ShotCount = 0;
	LaserBeam->SetVisibility(false);
	SetArmPitch(0.f);
	EnemyMovement->SetArrivalDistance(Stats.PreferredDistance * ArrivalRangeRatio);
	EnterState(ERRShooterState::Approach);
}

void ARRShooter::OnAnimClipEnded()
{
	if (State == ERRShooterState::Dead)
	{
		// Death leaves the clip (base rule).
		return;
	}
	// End of the fire clip: the arm comes back from the launch angle (task-565).
	SetArmPitch(0.f);
	Super::OnAnimClipEnded();
}

void ARRShooter::ResetStateMachine()
{
	if (State != ERRShooterState::Dead)
	{
		EnterState(ERRShooterState::Approach);
	}
}
