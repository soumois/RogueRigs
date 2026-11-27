// Rogue Rigs - ground aim marker of lobbed weapons (gdd aim-indicator, Ground aim marker, task-616, look task-617; was the ground aim zone of task-614): a teal ring with the owner crosshair inside, on the floor at the cursor distance along the aim.

#include "AimIndicator/RRGroundAimZoneComponent.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Misc/PackageName.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "Weapons/RRWeapon.h"

const FName URRGroundAimZoneComponent::ColorParameterName(TEXT("Color"));
const FName URRGroundAimZoneComponent::ShapeParameterName(TEXT("Shape"));
const FName URRGroundAimZoneComponent::FillOpacityParameterName(TEXT("FillOpacity"));
const FName URRGroundAimZoneComponent::RingOpacityParameterName(TEXT("RingOpacity"));
const FName URRGroundAimZoneComponent::RingWidthParameterName(TEXT("RingWidth"));
const FName URRGroundAimZoneComponent::CrosshairScaleParameterName(TEXT("CrosshairScale"));
const FName URRGroundAimZoneComponent::CrosshairGainParameterName(TEXT("CrosshairGain"));

namespace RRGroundAimZone
{
	/** One warning per run for a missing mesh or material. */
	bool bWarned = false;

	UObject* LoadIfExists(const FSoftObjectPath& Path)
	{
		// Check the package first: loading a missing asset makes the engine log its own warning on every try.
		const FString PackageName = Path.GetLongPackageName();
		return !PackageName.IsEmpty() && FPackageName::DoesPackageExist(PackageName) ? Path.TryLoad() : nullptr;
	}

	/** Floor under the miner, as the throws measure it (ARRWeapon::GetFloorZUnderMiner): capsule bottom, lowered by the walkable floor gap. */
	double FloorZUnder(const ARRMiner& Miner)
	{
		const UCapsuleComponent* Capsule = Miner.GetCapsuleComponent();
		double FloorZ = Capsule->GetComponentLocation().Z - Capsule->GetScaledCapsuleHalfHeight();
		const UCharacterMovementComponent* Movement = Miner.GetCharacterMovement();
		if (Movement && Movement->IsMovingOnGround() && Movement->CurrentFloor.IsWalkableFloor())
		{
			FloorZ -= Movement->CurrentFloor.FloorDist;
		}
		return FloorZ;
	}
}

URRGroundAimZoneComponent::URRGroundAimZoneComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	// After the miner's tick (aim, TG_PrePhysics) and its movement: placed on this frame's position and aim.
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
	bCanEverAffectNavigation = false;
}

void URRGroundAimZoneComponent::BeginPlay()
{
	Super::BeginPlay();

	PlaneMesh = Cast<UStaticMesh>(RRGroundAimZone::LoadIfExists(MeshPath));
	ZoneMaterial = Cast<UMaterialInterface>(RRGroundAimZone::LoadIfExists(MaterialPath));
	AActor* Owner = GetOwner();
	if (!PlaneMesh || !ZoneMaterial || !Owner)
	{
		if (!RRGroundAimZone::bWarned)
		{
			RRGroundAimZone::bWarned = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("Ground aim marker: mesh %s or material %s not found; the marker is not drawn (task-616)."),
				*MeshPath.ToString(), *MaterialPath.ToString());
		}
		PlaneMesh = nullptr;
		ZoneMaterial = nullptr;
		SetComponentTickEnabled(false);
		return;
	}

	MarkerMesh = NewObject<UStaticMeshComponent>(Owner, MakeUniqueObjectName(Owner, UStaticMeshComponent::StaticClass(), TEXT("GroundAimMarker")), RF_Transient);
	// Pure visual.
	MarkerMesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	MarkerMesh->SetGenerateOverlapEvents(false);
	MarkerMesh->SetCanEverAffectNavigation(false);
	MarkerMesh->CanCharacterStepUpOn = ECB_No;
	MarkerMesh->CastShadow = false;
	MarkerMesh->bCastDynamicShadow = false;
	MarkerMesh->bReceivesDecals = false;
	MarkerMesh->PrimaryComponentTick.bCanEverTick = false;
	MarkerMesh->SetVisibleFlag(false);
	// Placed in world space every tick: the owner's rotation, scale and capsule height never leak into the plane.
	MarkerMesh->SetUsingAbsoluteLocation(true);
	MarkerMesh->SetUsingAbsoluteRotation(true);
	MarkerMesh->SetUsingAbsoluteScale(true);
	MarkerMesh->SetStaticMesh(PlaneMesh);
	MarkerMesh->SetupAttachment(this);
	MarkerMesh->RegisterComponent();

	// Shape 2 (task-617): the ring RingWidth wide inside the edge (as a share of the radius: the material measures 1 at the edge) over a
	// fill disc, plus the owner crosshair inside it as a mask, all in Color.
	MarkerMaterial = UMaterialInstanceDynamic::Create(ZoneMaterial, this);
	MarkerMaterial->SetVectorParameterValue(ColorParameterName, Color * EmissiveGain);
	MarkerMaterial->SetScalarParameterValue(ShapeParameterName, CrosshairShape);
	MarkerMaterial->SetScalarParameterValue(RingWidthParameterName, FMath::Clamp(RingWidth / (0.5f * MarkerDiameter), 0.f, 1.f));
	MarkerMaterial->SetScalarParameterValue(CrosshairScaleParameterName, CrosshairScale);
	MarkerMaterial->SetScalarParameterValue(CrosshairGainParameterName, CrosshairGain);
	MarkerMesh->SetMaterial(0, MarkerMaterial);
	ApplyRangeState(true);

	RefreshZone();
}

void URRGroundAimZoneComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (MarkerMesh)
	{
		MarkerMesh->DestroyComponent();
	}
	MarkerMesh = nullptr;
	MarkerMaterial = nullptr;
	Super::EndPlay(EndPlayReason);
}

void URRGroundAimZoneComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	RefreshZone();
}

FRRGroundAimZone URRGroundAimZoneComponent::ComputeZone(const ARRMiner* Miner) const
{
	FRRGroundAimZone Result;
	if (!IsValid(Miner) || Miner->IsActorBeingDestroyed() || Miner->IsDead())
	{
		return Result;
	}
	bool bAnyOptedIn = false;
	for (const ARRWeapon* Weapon : Miner->GetWeapons())
	{
		bAnyOptedIn |= IsValid(Weapon) && Weapon->ShowsGroundAimZone();
	}
	if (!bAnyOptedIn)
	{
		return Result;
	}
	Result.LongestRange = Miner->GetLongestLobbedRange();

	// Same origin and direction as the throw (RRGrenadeThrow::ComputeLanding): the miner axis, the flattened aim.
	const FVector Location = Miner->GetActorLocation();
	Result.Direction = Miner->GetAimDirection().GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
	Result.Origin = FVector(Location.X, Location.Y, RRGroundAimZone::FloorZUnder(*Miner));

	// Cursor distance (task-616 Q1, Q7): the mouse floor point projected on the aim line, the gamepad virtual cursor, else the longest
	// Range (rr.Debug.Aim). Never capped by Range.
	FVector CursorPoint;
	float StickDistance = 0.f;
	if (Miner->GetMouseAimPoint(CursorPoint))
	{
		const FVector ToCursor(CursorPoint.X - Location.X, CursorPoint.Y - Location.Y, 0.f);
		Result.AimDistance = FMath::Max(static_cast<float>(FVector::DotProduct(ToCursor, Result.Direction)), 0.f);
	}
	else if (Miner->GetStickAimDistance(StickDistance))
	{
		Result.AimDistance = StickDistance;
		Result.bVirtualCursor = true;
	}
	else
	{
		Result.AimDistance = Result.LongestRange;
	}

	// Throw stop rule (task-614 Q2, kept): the first block (rock, ore, arena walls and cliffs, barrel cells) stops the marker, its edge
	// touching the face; robots never do (a grenade flies over them).
	Result.Distance = Result.AimDistance;
	if (const ARRArenaGrid* Grid = Miner->GetArenaGrid(); IsValid(Grid))
	{
		const float Clear = Grid->GetClearDistance(Location, Result.Direction, Result.AimDistance);
		if (Clear < Result.AimDistance - KINDA_SMALL_NUMBER)
		{
			Result.Distance = FMath::Max(Clear - 0.5f * MarkerDiameter, 0.f);
			Result.bStoppedOnBlock = true;
		}
	}
	Result.bInRange = Result.Distance <= Result.LongestRange + KINDA_SMALL_NUMBER;
	Result.Centre = Result.Origin + Result.Direction * Result.Distance;
	Result.bVisible = true;
	return Result;
}

void URRGroundAimZoneComponent::PlaceMarker(const FVector& Centre)
{
	// Engine Plane: PlaneMeshSize square centred on its pivot in local XY, normal +Z; flat on the floor. Fixed to the screen axes
	// (task-617 Q3): the plane yaw is the camera yaw, so the crosshair bars point up, down, left and right on screen whatever the aim.
	const UCameraComponent* Camera = GetOwner() ? GetOwner()->FindComponentByClass<UCameraComponent>() : nullptr;
	const float Yaw = Camera ? Camera->GetComponentRotation().Yaw : 0.f;
	MarkerMesh->SetWorldLocationAndRotation(Centre, FRotator(0.f, Yaw, 0.f));
	const float Scale = MarkerDiameter / PlaneMeshSize;
	MarkerMesh->SetWorldScale3D(FVector(Scale, Scale, 1.f));
	MarkerMesh->SetVisibility(true);
}

void URRGroundAimZoneComponent::ApplyRangeState(bool bInRange)
{
	const int32 State = bInRange ? 1 : 0;
	if (!MarkerMaterial || State == AppliedRangeState)
	{
		return;
	}
	AppliedRangeState = State;
	// Ring opacity, also the peak of the crosshair mask (its black stays transparent); the fill follows the same factor.
	const float Scale = bInRange ? 1.f : BeyondRangeOpacityScale;
	AppliedOpacity = MarkerOpacity * Scale;
	MarkerMaterial->SetScalarParameterValue(RingOpacityParameterName, AppliedOpacity);
	MarkerMaterial->SetScalarParameterValue(FillOpacityParameterName, FillOpacity * Scale);
}

void URRGroundAimZoneComponent::RefreshZone()
{
	Zone = ComputeZone(Cast<ARRMiner>(GetOwner()));
	if (!Zone.bVisible || !MarkerMesh || PlaneMeshSize <= 0.f)
	{
		HideZone();
		return;
	}
	ApplyRangeState(Zone.bInRange);
	PlaceMarker(Zone.Centre + FVector(0.f, 0.f, FloorLift));
}

void URRGroundAimZoneComponent::HideZone()
{
	if (MarkerMesh)
	{
		MarkerMesh->SetVisibility(false);
	}
}
