// Rogue Rigs - pickup actor dropped by ore and heal ore blocks and by dying robots: pops out in an arc, rests, then is magnetized into the miner within its pickup radius.

#include "Pickups/RRPickup.h"
#include "Audio/RRAudioSubsystem.h"

#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Damage/RRDamageNumberSubsystem.h"
#include "Engine/StaticMesh.h"
#include "Engine/CollisionProfile.h"
#include "Engine/World.h"
#include "GAS/RRAbilitySystemComponent.h"
#include "GAS/RRGE_Heal.h"
#include "GAS/RRGameplayTags.h"
#include "GAS/RRHealthAttributeSet.h"
#include "Kismet/GameplayStatics.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "PhysicalMaterials/PhysicalMaterial.h"
#include "Pickups/RRPickupSubsystem.h"
#include "Pickups/RRPulseDesync.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Progression/RRProgressionComponent.h"
#include "Projectiles/RRCollisionChannels.h"
#include "RogueRigs.h"
#include "World/RRShadows.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRPickup)

namespace RRPickupPhysics
{
	/** task-229-02: runtime switch of the landing hand-off (stress comparisons); read at each landing. */
	static TAutoConsoleVariable<int32> CVarPickupPhysics(
		TEXT("rr.Pickup.Physics"),
		1,
		TEXT("1: pickups with bPhysicsOnLanding become Chaos rigid bodies when they land. 0: kinematic bounce and rest point (pre task-229 motion; the body stays kinematic)."),
		ECVF_Default);

	/** Time step of the finite difference that gives the arc's velocity at touch-down (one 60 Hz frame). */
	constexpr float LandingVelocityStep = 1.f / 60.f;
}

namespace RRPickupArc
{
	/** task-429-01 safety cap of the drawn deviation (degrees): below 90 every step still closes in on the miner (never orbits). */
	constexpr float MaxAngleDegrees = 80.f;
}

float FRRPickupScalePop::Evaluate(float Elapsed) const
{
	if (!IsEnabled() || Elapsed >= Duration)
	{
		return 1.f;
	}
	const float PeakTime = FMath::Clamp(PeakTimeFraction, 0.01f, 0.99f) * Duration;
	if (Elapsed < PeakTime)
	{
		return FMath::InterpEaseOut(StartScale, PeakScale, FMath::Clamp(Elapsed / PeakTime, 0.f, 1.f), 2.f);
	}
	return FMath::InterpEaseInOut(PeakScale, 1.f, FMath::Clamp((Elapsed - PeakTime) / (Duration - PeakTime), 0.f, 1.f), 2.f);
}

ARRPickup::ARRPickup()
{
	// Moved by URRPickupSubsystem; the actor tick is only the fallback when the subsystem is missing.
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	// task-229-02: physics-only body against the floor and walls (kinematic until landing); Blueprints keep this profile.
	PickupMesh->SetMobility(EComponentMobility::Movable);
	PickupMesh->SetCollisionProfileName(RRCollisionChannels::PickupProfile);
	PickupMesh->SetGenerateOverlapEvents(false);
	PickupMesh->SetNotifyRigidBodyCollision(false);
	PickupMesh->SetCanEverAffectNavigation(false);
	PickupMesh->CanCharacterStepUpOn = ECB_No;
	SetRootComponent(PickupMesh);

	HealEffectClass = URRGE_Heal::StaticClass();
}

void ARRPickup::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	// task-263-01: only the grid rocks cast shadows (from the player light); no mesh of this actor or its Blueprint does.
	RRShadows::DisableCastShadows(this);
}

void ARRPickup::BeginPlay()
{
	Super::BeginPlay();

	// No component of a pickup may block or carry a character (a Blueprint mesh such as the hidden XP trail would otherwise
	// stop the miner or let it climb onto the rock). PickupMesh is the only body: physics only, floor and walls (task-229-02).
	TInlineComponentArray<UPrimitiveComponent*> Primitives(this);
	for (UPrimitiveComponent* Primitive : Primitives)
	{
		Primitive->CanCharacterStepUpOn = ECB_No;
		if (Primitive != PickupMesh)
		{
			Primitive->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		}
	}
	ConfigurePhysicsBody();

	StartLife();
}

void ARRPickup::ConfigurePhysicsBody()
{
	if (!bPhysicsOnLanding || PhysicsCollisionProfile.IsNone())
	{
		PickupMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
		return;
	}
	PickupMesh->SetCollisionProfileName(PhysicsCollisionProfile);
	PickupMesh->SetGenerateOverlapEvents(false);
	PickupMesh->SetNotifyRigidBodyCollision(false);
	PickupMesh->SetLinearDamping(PhysicsLinearDamping);
	PickupMesh->SetAngularDamping(PhysicsAngularDamping);
	PickupMesh->BodyInstance.SetMaxDepenetrationVelocity(PhysicsMaxDepenetrationVelocity);

	URRPickupSubsystem* Pickups = GetWorld() ? GetWorld()->GetSubsystem<URRPickupSubsystem>() : nullptr;
	UPhysicalMaterial* Material = Pickups ? Pickups->FindOrAddPhysicalMaterial(GetClass()) : MakePhysicalMaterial(this);
	PickupMesh->SetPhysMaterialOverride(Material);
}

UPhysicalMaterial* ARRPickup::MakePhysicalMaterial(UObject* Outer) const
{
	// The class is found by path: UPhysicalMaterial::StaticClass would need a link dependency on PhysicsCore (not in RogueRigs.Build.cs).
	UClass* MaterialClass = FindObject<UClass>(nullptr, TEXT("/Script/PhysicsCore.PhysicalMaterial"));
	UPhysicalMaterial* Material = MaterialClass ? static_cast<UPhysicalMaterial*>(NewObject<UObject>(Outer, MaterialClass, NAME_None, RF_Transient)) : nullptr;
	if (!Material)
	{
		return nullptr;
	}
	Material->Friction = PhysicsFriction;
	Material->Restitution = PhysicsRestitution;
	Material->SleepLinearVelocityThreshold = PhysicsSleepLinearThreshold;
	Material->SleepAngularVelocityThreshold = PhysicsSleepAngularThreshold;
	Material->SleepCounterThreshold = PhysicsSleepCounterThreshold;
	return Material;
}

bool ARRPickup::IsSimulatingPhysics() const
{
	return PickupMesh && PickupMesh->IsSimulatingPhysics();
}

bool ARRPickup::CanSimulateOnLanding() const
{
	if (!bPhysicsOnLanding || RRPickupPhysics::CVarPickupPhysics.GetValueOnGameThread() == 0 || !PickupMesh)
	{
		return false;
	}
	const FBodyInstance* Body = PickupMesh->GetBodyInstance();
	return Body && Body->IsValidBodyInstance() && PickupMesh->IsPhysicsCollisionEnabled();
}

void ARRPickup::StartPhysics(const FVector& LinearVelocity, bool bWithSpin)
{
	PickupMesh->SetSimulatePhysics(true);
	PickupMesh->SetPhysicsLinearVelocity(LinearVelocity);
	PickupMesh->SetPhysicsAngularVelocityInRadians(bWithSpin ? SpinAxis * FMath::DegreesToRadians(PopSpinDegPerSec) : FVector::ZeroVector);
}

void ARRPickup::StopPhysics()
{
	if (!IsSimulatingPhysics())
	{
		return;
	}
	PickupMesh->SetPhysicsLinearVelocity(FVector::ZeroVector);
	PickupMesh->SetPhysicsAngularVelocityInRadians(FVector::ZeroVector);
	PickupMesh->SetSimulatePhysics(false);
}

void ARRPickup::StartLife()
{
	if (bLifeStarted)
	{
		return;
	}
	bLifeStarted = true;

	// task-192-01: mesh variant and rest orientation of this life, before the pop moves the actor.
	ApplyLifeLook();

	PopStart = GetActorLocation();
	const float Yaw = bHasPopYaw ? FMath::DegreesToRadians(PopYawDegrees) : FMath::FRandRange(0.f, UE_TWO_PI);
	const float MinDistance = FMath::Min(PopMinDistance, PopMaxDistance);
	const float Distance = FMath::FRandRange(MinDistance, FMath::Max(PopMinDistance, PopMaxDistance));
	PopEnd = PopStart + FVector(FMath::Cos(Yaw) * Distance, FMath::Sin(Yaw) * Distance, HoverHeight);
	PopElapsed = 0.f;
	RestElapsed = 0.f;
	MagnetSpeed = 0.f;
	ResetMagnetArc();
	Phase = ERRPickupPhase::Pop;
	TargetMiner = nullptr;
	// task-229-02: flight spin axis of this life (kinematic until landing; the pool released the body kinematic).
	SpinAxis = FMath::VRand();
	// Glow written to 0 explicitly so a fresh or reused mesh never shows the material default or an old value.
	ResetGlowFade();
	// task-428-01: with bGlowDuringPop the disc fades in over GlowFadeDuration from spawn (camera-facing, shows in the air);
	// otherwise it stays off in the air until landing (task-148-01).
	if (bGlowDuringPop)
	{
		SetGlowFadeTarget(1.f);
	}
	// task-257-02: seeded pulse phase and rate of this life (Ore and Heal only).
	ApplyPulseDesync();
	// task-309-01: the requested scale pop starts at the first motion update, after the pool read the root template scale.
	bScalePopPending = SpawnScalePop.IsEnabled();

	// task-372-01: extractor footprint drops start at rest on their cell, no pop (the rest delay counts from now).
	if (bSpawnAtRest)
	{
		PopEnd = PopStart + FVector(0.f, 0.f, HoverHeight);
		Phase = ERRPickupPhase::Rest;
		SetActorLocation(PopEnd, false, nullptr, ETeleportType::TeleportPhysics);
		SetGlowFadeTarget(1.f);
		if (CanSimulateOnLanding())
		{
			StartPhysics(FVector::ZeroVector, /*bWithSpin*/ false);
		}
	}

	URRPickupSubsystem* Pickups = GetWorld() ? GetWorld()->GetSubsystem<URRPickupSubsystem>() : nullptr;
	if (Pickups)
	{
		Pickups->RegisterPickup(this);
	}
	else
	{
		SetActorTickEnabled(true);
	}
}

void ARRPickup::ApplyLifeLook()
{
	if (MeshVariants.Num() > 0)
	{
		TArray<UStaticMesh*, TInlineAllocator<8>> ValidMeshes;
		for (UStaticMesh* Mesh : MeshVariants)
		{
			if (Mesh)
			{
				ValidMeshes.Add(Mesh);
			}
		}
		if (ValidMeshes.Num() > 0)
		{
			// SetStaticMesh keeps OverrideMaterials and is a no-op when the same mesh is drawn again.
			PickupMesh->SetStaticMesh(ValidMeshes[FMath::RandRange(0, ValidMeshes.Num() - 1)]);
		}
	}

	switch (RestOrientation)
	{
	case ERRPickupRestOrientation::None:
		return;

	case ERRPickupRestOrientation::YawOnly:
		SetActorRotation(FRotator(0.f, FMath::FRandRange(-180.f, 180.f), 0.f));
		return;

	case ERRPickupRestOrientation::Full:
	{
		// Uniform random rotation (Shoemake): no bias toward any pole, unlike three independent uniform angles.
		const float U1 = FMath::FRand();
		const float U2 = FMath::FRandRange(0.f, UE_TWO_PI);
		const float U3 = FMath::FRandRange(0.f, UE_TWO_PI);
		const float A = FMath::Sqrt(1.f - U1);
		const float B = FMath::Sqrt(U1);
		SetActorRotation(FQuat(A * FMath::Sin(U2), A * FMath::Cos(U2), B * FMath::Sin(U3), B * FMath::Cos(U3)).GetNormalized());
		return;
	}
	}
}

void ARRPickup::OnPoolAcquired_Implementation()
{
	// Fresh pool actors started their life in BeginPlay; reused ones start it here, after the caller set their values.
	StartLife();
	TInlineComponentArray<UFXSystemComponent*> Effects(this);
	for (UFXSystemComponent* Effect : Effects)
	{
		if (Effect->bAutoActivate && !Effect->IsActive())
		{
			Effect->Activate(true);
		}
	}
}

void ARRPickup::OnPoolReleased_Implementation()
{
	if (URRPickupSubsystem* Pickups = GetWorld() ? GetWorld()->GetSubsystem<URRPickupSubsystem>() : nullptr)
	{
		Pickups->UnregisterPickup(this);
	}
	SetActorTickEnabled(false);
	bLifeStarted = false;
	// task-229-02: a landed body goes back kinematic, velocities zeroed; the pool resets the transform on the next acquire.
	StopPhysics();

	// Trail (BP_PickupXP TrailFX, activated by OnMagnetStart): particles killed now so a reused cube never shows an old ribbon.
	TInlineComponentArray<UFXSystemComponent*> Effects(this);
	for (UFXSystemComponent* Effect : Effects)
	{
		Effect->DeactivateImmediate();
	}

	// Motion state and magnet latch.
	Phase = ERRPickupPhase::Pop;
	TargetMiner = nullptr;
	PopElapsed = 0.f;
	RestElapsed = 0.f;
	MagnetSpeed = 0.f;
	ResetMagnetArc();
	ResetGlowFade();
	ResetPulseDesync();
	ResetSpawnScalePop();

	// Per-drop values back to the class defaults: the next caller sets its own before OnPoolAcquired (a heal request with
	// HealAmount 0 keeps the class default, as a fresh spawn would).
	const ARRPickup* Defaults = GetDefault<ARRPickup>(GetClass());
	XPAmount = Defaults->XPAmount;
	OreValue = Defaults->OreValue;
	HealAmount = Defaults->HealAmount;
	PopYawDegrees = 0.f;
	bHasPopYaw = false;
	bSpawnAtRest = false;
	SecondaryObjectiveItem = 0;
}

void ARRPickup::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (URRPickupSubsystem* Pickups = GetWorld() ? GetWorld()->GetSubsystem<URRPickupSubsystem>() : nullptr)
	{
		Pickups->UnregisterPickup(this);
	}
	Super::EndPlay(EndPlayReason);
}

void ARRPickup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	ARRMiner* Miner = FindMiner();
	const float Radius = Miner ? Miner->GetPickupRadius() : 0.f;
	UpdateMotion(DeltaSeconds, Miner, FMath::Square(Radius));
}

void ARRPickup::UpdateSpawnScalePop(float DeltaSeconds)
{
	if (!PickupMesh)
	{
		bScalePopPending = false;
		bScalePopRunning = false;
		return;
	}
	if (bScalePopPending)
	{
		bScalePopPending = false;
		bScalePopRunning = true;
		ScalePopElapsed = 0.f;
		ScalePopBaseScale = PickupMesh->GetRelativeScale3D();
	}
	else
	{
		ScalePopElapsed += DeltaSeconds;
	}
	SpawnScaleFactor = SpawnScalePop.Evaluate(ScalePopElapsed);
	if (ScalePopElapsed >= SpawnScalePop.Duration)
	{
		bScalePopRunning = false;
		SpawnScaleFactor = 1.f;
	}
	PickupMesh->SetRelativeScale3D(ScalePopBaseScale * SpawnScaleFactor);
}

void ARRPickup::ResetSpawnScalePop()
{
	if (bScalePopRunning && PickupMesh)
	{
		PickupMesh->SetRelativeScale3D(ScalePopBaseScale);
	}
	SpawnScalePop = FRRPickupScalePop();
	bScalePopPending = false;
	bScalePopRunning = false;
	ScalePopElapsed = 0.f;
	SpawnScaleFactor = 1.f;
}

void ARRPickup::UpdateMotion(float DeltaSeconds, ARRMiner* Miner, float PickupRadiusSquared)
{
	// task-309-01: scale pop of this life (bonus chest chips only), independent of the motion phase.
	if (bScalePopPending || bScalePopRunning)
	{
		UpdateSpawnScalePop(DeltaSeconds);
	}

	// task-148-01: glow fade toward the target set by the last phase change; nothing to do once reached (or bGlowFade off).
	if (bGlowFade && GlowFade != GlowFadeTarget)
	{
		UpdateGlowFade(DeltaSeconds);
	}

	switch (Phase)
	{
	case ERRPickupPhase::Pop:
		// task-195-01: mid-air magnet once PopAttractDelay has elapsed since spawn (PopElapsed is the life time in Pop). A latched
		// pickup drops the rest of its pop and flies straight to the miner; a refused heal keeps popping, then rests.
		if (bAttractDuringPop && PopElapsed >= PopAttractDelay && TryLatchMagnet(Miner, PickupRadiusSquared, DeltaSeconds))
		{
			return;
		}
		if (!UpdatePop(DeltaSeconds))
		{
			return;
		}
		Phase = ERRPickupPhase::Rest;
		// Landed: the glow disc fades in.
		SetGlowFadeTarget(1.f);
		// The rest delay counts from the end of the pop.
		return;

	case ERRPickupPhase::Rest:
		// task-229-02 fall guard: a body that fell through a hole or the floor goes back to its rest point, kinematic.
		if (PhysicsFallLimit > 0.f && GetActorLocation().Z < PopEnd.Z - PhysicsFallLimit && IsSimulatingPhysics())
		{
			StopPhysics();
			SetActorLocation(PopEnd, false, nullptr, ETeleportType::TeleportPhysics);
		}
		// Rest on the floor for AttractDelay after the pop so the drop reads before it flies away; with bAttractDuringPop the
		// wait also ends once PopAttractDelay has elapsed since spawn (task-195-01).
		if (RestElapsed < AttractDelay && !(bAttractDuringPop && GetLifeElapsed() >= PopAttractDelay))
		{
			RestElapsed += DeltaSeconds;
			return;
		}
		TryLatchMagnet(Miner, PickupRadiusSquared, DeltaSeconds);
		return;

	case ERRPickupPhase::Magnet:
		// Latched: keeps flying to the miner it latched onto, even out of radius.
		if (IsValid(TargetMiner))
		{
			FlyToMiner(TargetMiner, DeltaSeconds);
		}
		return;

	case ERRPickupPhase::Collected:
		return;
	}
}

bool ARRPickup::TryLatchMagnet(ARRMiner* Miner, float PickupRadiusSquared, float DeltaSeconds)
{
	if (!Miner || FVector::DistSquared2D(GetActorLocation(), Miner->GetActorLocation()) > PickupRadiusSquared)
	{
		return false;
	}
	// heal-ore: a heal pickup is left alone while the miner is at full health; re-checked every frame, so it latches on the
	// first frame the miner is both damaged and within radius (no event binding, nothing to reset).
	if (IsRefusedByMiner(Miner))
	{
		return false;
	}
	// task-429-01: the hop is only for a pickup taken from the ground (Rest), never for a mid-air latch during the pop.
	const bool bFromGround = Phase == ERRPickupPhase::Rest;
	// task-229-02: the kinematic fly-in takes over from physics.
	StopPhysics();
	if (bArcMagnet)
	{
		StartMagnetArc(Miner, bFromGround);
	}
	TargetMiner = Miner;
	Phase = ERRPickupPhase::Magnet;
	SetGlowFadeTarget(0.f);
	MagnetSpeed = MagnetStartSpeed;
	OnMagnetStart();
	FlyToMiner(Miner, DeltaSeconds);
	return true;
}

bool ARRPickup::UpdatePop(float DeltaSeconds)
{
	PopElapsed += DeltaSeconds;

	// task-229-02: with physics the pop ends at the touch-down of the main arc (the kinematic bounce is left to physics): the
	// body starts from the arc's velocity there (finite difference over one 60 Hz frame), scaled per axis, plus the spin.
	const float ArcEndTime = (1.f - FMath::Clamp(PopBounceFraction, 0.f, 0.9f)) * FMath::Max(PopDuration, 0.f);
	if (PopElapsed >= ArcEndTime && CanSimulateOnLanding())
	{
		const FVector Landing = EvaluatePop(ArcEndTime);
		const float Step = FMath::Min(RRPickupPhysics::LandingVelocityStep, ArcEndTime);
		FVector Velocity = Step > 0.f ? (Landing - EvaluatePop(ArcEndTime - Step)) / Step : FVector::ZeroVector;
		Velocity.X *= LandingHorizontalSpeedScale;
		Velocity.Y *= LandingHorizontalSpeedScale;
		Velocity.Z *= LandingVerticalSpeedScale;
		ApplyPopStep(Landing, DeltaSeconds);
		StartPhysics(Velocity, /*bWithSpin*/ true);
		return true;
	}

	ApplyPopStep(EvaluatePop(PopElapsed), DeltaSeconds);
	return PopDuration <= 0.f || PopElapsed >= PopDuration;
}

FVector ARRPickup::EvaluatePop(float Elapsed) const
{
	const float Alpha = PopDuration > 0.f ? FMath::Clamp(Elapsed / PopDuration, 0.f, 1.f) : 1.f;

	const float BounceFraction = FMath::Clamp(PopBounceFraction, 0.f, 0.9f);
	const float ArcEnd = 1.f - BounceFraction;

	// Vertical: main arc from the spawn Z to the rest Z, then a small bounce on the rest Z. The arc is the symmetric parabola
	// of parameter S in [0, 1]; task-195-01: PopFallTimeRatio remaps the arc time T to S piecewise linearly so that S = 0.5
	// (the apex) is reached at T = 1 / (1 + ratio): rise over that part, fall over the rest (ratio 1 = S equals T, unchanged).
	// The horizontal ease-out runs on the same remapped time, so the spatial path is the symmetric one and only the speed
	// along it changes (fast rise, slow floaty descent).
	float HorizontalAlpha = Alpha;
	float Z = PopEnd.Z;
	if (Alpha < ArcEnd)
	{
		const float T = Alpha / ArcEnd;
		float S = T;
		const float Ratio = FMath::Max(PopFallTimeRatio, 0.1f);
		if (Ratio != 1.f)
		{
			const float ApexTime = 1.f / (1.f + Ratio);
			S = T < ApexTime ? 0.5f * T / ApexTime : 0.5f + 0.5f * (T - ApexTime) / (1.f - ApexTime);
			HorizontalAlpha = S * ArcEnd;
		}
		Z = FMath::Lerp(PopStart.Z, PopEnd.Z, S) + PopArcHeight * 4.f * S * (1.f - S);
	}
	else
	{
		const float T = BounceFraction > 0.f ? (Alpha - ArcEnd) / BounceFraction : 1.f;
		Z = PopEnd.Z + PopBounceHeight * 4.f * T * (1.f - T);
	}

	// Horizontal: ease-out over the whole pop (fast ejection, slows through the bounce).
	const float Horizontal = 1.f - FMath::Square(1.f - HorizontalAlpha);
	FVector Location = PopStart + (PopEnd - PopStart) * FVector(Horizontal, Horizontal, 0.f);
	Location.Z = Z;
	return Location;
}

void ARRPickup::ApplyPopStep(const FVector& Location, float DeltaSeconds)
{
	// Teleport: the kinematic body follows without sweep nor kinematic target (it touches nothing in flight).
	if (PopSpinDegPerSec > 0.f)
	{
		const FQuat Spin(SpinAxis, FMath::DegreesToRadians(PopSpinDegPerSec) * DeltaSeconds);
		SetActorLocationAndRotation(Location, Spin * GetActorQuat(), false, nullptr, ETeleportType::TeleportPhysics);
		return;
	}
	SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
}

ARRMiner* ARRPickup::FindMiner()
{
	if (!TargetMiner)
	{
		TargetMiner = Cast<ARRMiner>(UGameplayStatics::GetPlayerPawn(this, 0));
	}
	return TargetMiner;
}

bool ARRPickup::IsRefusedByMiner(const ARRMiner* Miner) const
{
	if (PickupType != ERRPickupType::Heal || !Miner)
	{
		return false;
	}
	const URRHealthAttributeSet* Health = Miner->GetHealthSet();
	return Health && Health->GetHealth() >= Health->GetMaxHealth();
}

void ARRPickup::ReturnToRest()
{
	Phase = ERRPickupPhase::Rest;
	SetGlowFadeTarget(1.f);
	MagnetSpeed = 0.f;
	ResetMagnetArc();
	// RestElapsed already passed AttractDelay (or the life time passed PopAttractDelay for a mid-air latch): attracted again on the first frame the miner is damaged and in radius.
	// task-229-02: with physics it falls where it is and settles; without, it snaps to its rest height.
	if (CanSimulateOnLanding())
	{
		StartPhysics(FVector::ZeroVector, /*bWithSpin*/ false);
		return;
	}
	FVector Location = GetActorLocation();
	Location.Z = PopEnd.Z;
	SetActorLocation(Location);
}

void ARRPickup::UpdateGlowFade(float DeltaSeconds)
{
	const float Step = GlowFadeDuration > 0.f ? DeltaSeconds / GlowFadeDuration : 1.f;
	GlowFade = FMath::Clamp(GlowFade + FMath::Clamp(GlowFadeTarget - GlowFade, -Step, Step), 0.f, 1.f);
	if (FMath::Abs(GlowFadeTarget - GlowFade) <= UE_KINDA_SMALL_NUMBER)
	{
		GlowFade = GlowFadeTarget;
	}
	PickupMesh->SetCustomPrimitiveDataFloat(GlowFadeDataIndex, GlowFade);
}

void ARRPickup::ResetGlowFade()
{
	if (!bGlowFade)
	{
		return;
	}
	GlowFade = 0.f;
	GlowFadeTarget = 0.f;
	PickupMesh->SetCustomPrimitiveDataFloat(GlowFadeDataIndex, 0.f);
}

void ARRPickup::ApplyPulseDesync()
{
	if (!UsesPulseDesync() || !PickupMesh)
	{
		PulseSpawnId = INDEX_NONE;
		return;
	}
	// Stable id of this life: the world's spawn order of Ore and Heal lives (fresh spawns and pool reuses alike).
	URRPickupSubsystem* Pickups = GetWorld() ? GetWorld()->GetSubsystem<URRPickupSubsystem>() : nullptr;
	PulseSpawnId = Pickups ? Pickups->DrawPulseSpawnId() : LocalLifeCount;
	++LocalLifeCount;
	const uint32 Id = static_cast<uint32>(PulseSpawnId);
	PickupMesh->SetCustomPrimitiveDataFloat(PulsePhaseDataIndex, FRRPulseDesync::Phase(PulseSeed, FRRPulseDesync::PickupDomain, Id));
	PickupMesh->SetCustomPrimitiveDataFloat(PulseRateDataIndex, FRRPulseDesync::Rate(PulseSeed, FRRPulseDesync::PickupDomain, Id, PulseRateMin, PulseRateMax));
}

void ARRPickup::ResetPulseDesync()
{
	PulseSpawnId = INDEX_NONE;
	if (!UsesPulseDesync() || !PickupMesh)
	{
		return;
	}
	PickupMesh->SetCustomPrimitiveDataFloat(PulsePhaseDataIndex, FRRPulseDesync::NeutralPhase);
	PickupMesh->SetCustomPrimitiveDataFloat(PulseRateDataIndex, FRRPulseDesync::NeutralRate);
}

void ARRPickup::FlyToMiner(ARRMiner* Miner, float DeltaSeconds)
{
	// A heal pickup in flight when the miner reaches full health (another heal collected first) is not consumed.
	if (IsRefusedByMiner(Miner))
	{
		ReturnToRest();
		return;
	}

	MagnetSpeed = FMath::Min(MagnetSpeed + MagnetAcceleration * DeltaSeconds, MagnetMaxSpeed);

	// task-429-01: curved flight; bArcMagnet false keeps the straight line below unchanged.
	if (bArcMagnet)
	{
		FlyToMinerArc(Miner, MagnetSpeed * DeltaSeconds);
		return;
	}

	const FVector Target = Miner->GetActorLocation();
	const FVector ToTarget = Target - GetActorLocation();
	const float Distance = ToTarget.Size();
	const float Step = MagnetSpeed * DeltaSeconds;

	if (Distance <= CollectDistance || Distance <= Step)
	{
		SetActorLocation(Target, false, nullptr, ETeleportType::TeleportPhysics);
		Collect(Miner);
		return;
	}

	SetActorLocation(GetActorLocation() + ToTarget / Distance * Step, false, nullptr, ETeleportType::TeleportPhysics);
	if (Distance - Step <= CollectDistance)
	{
		Collect(Miner);
	}
}

void ARRPickup::StartMagnetArc(const ARRMiner* Miner, bool bFromGround)
{
	ResetMagnetArc();
	const FVector Start = GetActorLocation();
	const FVector Target = Miner ? Miner->GetActorLocation() : Start;
	ArcLatchDistance = FVector::Dist(Start, Target);
	ArcLatchDistance2D = FVector::Dist2D(Start, Target);

	// Per-latch draws (pool reuse and a new latch after ReturnToRest draw again).
	const float MinAngle = FMath::Clamp(FMath::Min(ArcAngleMin, ArcAngleMax), 0.f, RRPickupArc::MaxAngleDegrees);
	const float MaxAngle = FMath::Clamp(FMath::Max(ArcAngleMin, ArcAngleMax), 0.f, RRPickupArc::MaxAngleDegrees);
	ArcAngleDegrees = FMath::FRandRange(MinAngle, MaxAngle);
	// A positive yaw turns the heading clockwise seen from above, which swings the pickup counter-clockwise around the miner.
	switch (ArcSideMode)
	{
	case ERRPickupArcSide::Clockwise:
		ArcSideSign = -1.f;
		break;
	case ERRPickupArcSide::CounterClockwise:
		ArcSideSign = 1.f;
		break;
	default:
		ArcSideSign = FMath::RandBool() ? 1.f : -1.f;
		break;
	}
	bArcHop = bFromGround && bArcHopFromGround && ArcHopHeight > 0.f && ArcLatchDistance > UE_KINDA_SMALL_NUMBER;
}

void ARRPickup::ResetMagnetArc()
{
	ArcLatchDistance = 0.f;
	ArcLatchDistance2D = 0.f;
	ArcAngleDegrees = 0.f;
	ArcSideSign = 1.f;
	bArcHop = false;
	ArcProgress = 0.f;
	ArcHopOffset = 0.f;
}

void ARRPickup::FlyToMinerArc(ARRMiner* Miner, float Step)
{
	const FVector Target = Miner->GetActorLocation();
	const FVector Location = GetActorLocation();
	const float Distance = FVector::Dist(Location, Target);
	if (Distance <= CollectDistance || Distance <= Step)
	{
		SetActorLocation(Target, false, nullptr, ETeleportType::TeleportPhysics);
		Collect(Miner);
		return;
	}

	// Straight point: the actor without its hop; it heads at the miner rotated about Z by the straightening deviation.
	const FVector Base = Location - FVector(0.f, 0.f, ArcHopOffset);
	const FVector ToTarget = Target - Base;
	const float BaseDistance = ToTarget.Size();
	if (BaseDistance <= UE_KINDA_SMALL_NUMBER)
	{
		SetActorLocation(Target, false, nullptr, ETeleportType::TeleportPhysics);
		Collect(Miner);
		return;
	}
	const float Remaining2D = FVector::Dist2D(Base, Target);
	const float Ratio = ArcLatchDistance2D > UE_KINDA_SMALL_NUMBER ? FMath::Clamp(Remaining2D / ArcLatchDistance2D, 0.f, 1.f) : 0.f;
	const float Angle = ArcSideSign * ArcAngleDegrees * FMath::Pow(Ratio, FMath::Max(ArcStraighten, 0.1f));
	const FVector Direction = (ToTarget / BaseDistance).RotateAngleAxis(Angle, FVector::UpVector);

	// Speed along the path stays MagnetSpeed: the straight point advances less while the hop climbs or falls (first-order
	// hop rate per uu of straight travel = hop derivative x closing rate cos(Angle) / latch distance).
	float BaseStep = Step;
	if (bArcHop)
	{
		const float HopSlope = ArcHopHeight * 4.f * (1.f - 2.f * ArcProgress) * FMath::Cos(FMath::DegreesToRadians(Angle)) / ArcLatchDistance;
		BaseStep = Step / FMath::Sqrt(FMath::Max(1.f + 2.f * HopSlope * Direction.Z + FMath::Square(HopSlope), UE_KINDA_SMALL_NUMBER));
	}
	const FVector NewBase = Base + Direction * BaseStep;
	if (bArcHop)
	{
		// Progress never decreases (a miner walking away holds the hop instead of dropping it), reaches 1 at the miner.
		const float Progress = FMath::Clamp(1.f - FVector::Dist(NewBase, Target) / ArcLatchDistance, 0.f, 1.f);
		ArcProgress = FMath::Max(ArcProgress, Progress);
		ArcHopOffset = ArcHopHeight * 4.f * ArcProgress * (1.f - ArcProgress);
	}
	const FVector NewLocation = NewBase + FVector(0.f, 0.f, ArcHopOffset);
	SetActorLocation(NewLocation, false, nullptr, ETeleportType::TeleportPhysics);
	if (FVector::Dist(NewLocation, Target) <= CollectDistance)
	{
		Collect(Miner);
	}
}

void ARRPickup::Collect(ARRMiner* Miner)
{
	if (Phase == ERRPickupPhase::Collected)
	{
		return;
	}
	Phase = ERRPickupPhase::Collected;
	SetGlowFadeTarget(0.f);

	const FVector Location = GetActorLocation();
	UE_LOG(LogRogueRigs, Verbose, TEXT("ARRPickup: %s collected by %s."), *UEnum::GetValueAsString(PickupType), *GetNameSafe(Miner));

	if (Miner)
	{
		// Secondary objective item (task-558, black box data chip): its pickup counts on the level's counter.
		if (SecondaryObjectiveItem != 0)
		{
			if (URRSecondaryObjectiveSubsystem* Objective = GetWorld() ? GetWorld()->GetSubsystem<URRSecondaryObjectiveSubsystem>() : nullptr)
			{
				Objective->ReportItemDone(static_cast<ERRSecondaryObjectiveType>(SecondaryObjectiveItem));
			}
		}
		if (PickupType == ERRPickupType::XP && Miner->GetProgression())
		{
			Miner->GetProgression()->AddXP(XPAmount);
		}
		if (PickupType == ERRPickupType::XP)
		{
			URRAudioSubsystem::PlayEvent(this, TEXT("XPPickup"));
		}
		if (PickupType == ERRPickupType::Ore)
		{
			// task-515: own event, on the XP pickup sound for now (one table line to swap).
			URRAudioSubsystem::PlayEvent(this, TEXT("OrePickup"));
		}
		if (PickupType == ERRPickupType::Heal)
		{
			ApplyHeal(Miner);
		}
		if (PickupType == ERRPickupType::Ore && OreValue > 0 && bAurelite)
		{
			// Aurelite (task-593-03): the run stock, credited to the save slot at the run end.
			if (URRRunFlowSubsystem* RunFlow = GetWorld() ? GetWorld()->GetSubsystem<URRRunFlowSubsystem>() : nullptr)
			{
				RunFlow->AddAurelite(OreValue);
			}
			// Amber "+N" above the capsule top, like the ore number.
			URRDamageNumberSubsystem* Numbers = GetWorld() ? GetWorld()->GetSubsystem<URRDamageNumberSubsystem>() : nullptr;
			if (Numbers && Miner->GetCapsuleComponent())
			{
				const float CapsuleTop = Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
				Numbers->AddAurelite(Miner->GetActorLocation() + FVector(0.f, 0.f, CapsuleTop + HealNumberHeight), static_cast<float>(OreValue));
			}
		}
		else if (PickupType == ERRPickupType::Ore && OreValue > 0)
		{
			// Ore counter (ore-economy): the run flow owns the carried count.
			if (URRRunFlowSubsystem* RunFlow = GetWorld() ? GetWorld()->GetSubsystem<URRRunFlowSubsystem>() : nullptr)
			{
				RunFlow->AddCarriedOre(OreValue);
			}
			// Ore number (task-430-02): "<Duskite icon> +OreValue" above the capsule top, one per chunk.
			URRDamageNumberSubsystem* Numbers = GetWorld() ? GetWorld()->GetSubsystem<URRDamageNumberSubsystem>() : nullptr;
			if (Numbers && Miner->GetCapsuleComponent())
			{
				const float CapsuleTop = Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
				Numbers->AddOre(Miner->GetActorLocation() + FVector(0.f, 0.f, CapsuleTop + HealNumberHeight), static_cast<float>(OreValue));
			}
		}
		Miner->NotifyPickupCollected(PickupType, Location);
	}
	OnCollected(Location);
	// task-092-01: pool pickups go back to the pool (OnPoolReleased unregisters them, safe inside the subsystem loop).
	URRActorPoolSubsystem* Pool = GetWorld() ? GetWorld()->GetSubsystem<URRActorPoolSubsystem>() : nullptr;
	if (Pool && Pool->IsPoolMember(this) && !Pool->IsIdle(this))
	{
		Pool->Release(this);
		return;
	}
	Destroy();
}

void ARRPickup::ApplyHeal(ARRMiner* Miner) const
{
	URRAbilitySystemComponent* ASC = Miner ? Miner->GetRRAbilitySystemComponent() : nullptr;
	if (!ASC || !HealEffectClass || HealAmount <= 0.f || Miner->IsDead())
	{
		return;
	}
	const FGameplayEffectSpecHandle Spec = ASC->MakeOutgoingSpec(HealEffectClass, 1.f, ASC->MakeEffectContext());
	if (!Spec.IsValid())
	{
		return;
	}
	const float HealthBefore = ASC->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute());
	Spec.Data->SetSetByCallerMagnitude(RRGameplayTags::Data_Heal, HealAmount);
	ASC->ApplyGameplayEffectSpecToSelf(*Spec.Data.Get());

	// Heal number (task-324-02): the HP actually gained (clamped at MaxHealth), nothing when 0, above the capsule top.
	const float Gained = ASC->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute()) - HealthBefore;
	URRDamageNumberSubsystem* Numbers = GetWorld() ? GetWorld()->GetSubsystem<URRDamageNumberSubsystem>() : nullptr;
	if (Numbers && Gained > 0.f)
	{
		const float CapsuleTop = Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		Numbers->AddHeal(Miner->GetActorLocation() + FVector(0.f, 0.f, CapsuleTop + HealNumberHeight), Gained);
	}
}
