// Rogue Rigs - ground aim zone of lobbed weapons (gdd aim-indicator, Ground aim zone, task-614): a teal strip on the floor along the aim and one landing circle per lobbed weapon.

#include "AimIndicator/RRGroundAimZoneComponent.h"

#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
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
			UE_LOG(LogRogueRigs, Warning, TEXT("Ground aim zone: mesh %s or material %s not found; the zone is not drawn (task-614)."),
				*MeshPath.ToString(), *MaterialPath.ToString());
		}
		PlaneMesh = nullptr;
		ZoneMaterial = nullptr;
		SetComponentTickEnabled(false);
		return;
	}

	// Translucent sort: the strip under the circles. Shape 0: a flat rectangle at FillOpacity.
	InRangeMesh = CreatePlane(*Owner, TEXT("GroundAimZoneInRange"), 0, InRangeMaterial);
	BeyondRangeMesh = CreatePlane(*Owner, TEXT("GroundAimZoneBeyondRange"), 0, BeyondRangeMaterial);
	InRangeMaterial->SetScalarParameterValue(FillOpacityParameterName, InRangeOpacity);
	BeyondRangeMaterial->SetScalarParameterValue(FillOpacityParameterName, BeyondRangeOpacity);

	RefreshZone();
}

void URRGroundAimZoneComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TArray<TObjectPtr<UStaticMeshComponent>> Planes = CircleMeshes;
	Planes.Add(InRangeMesh);
	Planes.Add(BeyondRangeMesh);
	for (UStaticMeshComponent* Plane : Planes)
	{
		if (Plane)
		{
			Plane->DestroyComponent();
		}
	}
	CircleMeshes.Reset();
	CircleMaterials.Reset();
	InRangeMesh = nullptr;
	BeyondRangeMesh = nullptr;
	Super::EndPlay(EndPlayReason);
}

UStaticMeshComponent* URRGroundAimZoneComponent::CreatePlane(AActor& Owner, const TCHAR* Name, int32 SortPriority, TObjectPtr<UMaterialInstanceDynamic>& OutMaterial)
{
	UStaticMeshComponent* Plane = NewObject<UStaticMeshComponent>(&Owner, MakeUniqueObjectName(&Owner, UStaticMeshComponent::StaticClass(), Name), RF_Transient);
	// Pure visual.
	Plane->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Plane->SetGenerateOverlapEvents(false);
	Plane->SetCanEverAffectNavigation(false);
	Plane->CanCharacterStepUpOn = ECB_No;
	Plane->CastShadow = false;
	Plane->bCastDynamicShadow = false;
	Plane->bReceivesDecals = false;
	Plane->PrimaryComponentTick.bCanEverTick = false;
	Plane->TranslucencySortPriority = SortPriority;
	Plane->SetVisibleFlag(false);
	// Placed in world space every tick: the owner's rotation, scale and capsule height never leak into the plane.
	Plane->SetUsingAbsoluteLocation(true);
	Plane->SetUsingAbsoluteRotation(true);
	Plane->SetUsingAbsoluteScale(true);
	Plane->SetStaticMesh(PlaneMesh);
	Plane->SetupAttachment(this);
	Plane->RegisterComponent();

	OutMaterial = UMaterialInstanceDynamic::Create(ZoneMaterial, this);
	OutMaterial->SetVectorParameterValue(ColorParameterName, Color * EmissiveGain);
	OutMaterial->SetScalarParameterValue(ShapeParameterName, 0.f);
	OutMaterial->SetScalarParameterValue(RingOpacityParameterName, 0.f);
	OutMaterial->SetScalarParameterValue(RingWidthParameterName, 0.f);
	Plane->SetMaterial(0, OutMaterial);
	return Plane;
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
	float LongestRange = 0.f;
	for (const ARRWeapon* Weapon : Miner->GetWeapons())
	{
		if (!IsValid(Weapon) || !Weapon->ShowsGroundAimZone())
		{
			continue;
		}
		bAnyOptedIn = true;
		LongestRange = FMath::Max(LongestRange, Weapon->GetRange());
		FRRGroundAimCircle Circle;
		if (Weapon->GetRadius() > 0.f && Weapon->GetGroundAimLanding(Circle.Centre))
		{
			Circle.Weapon = Weapon;
			Circle.Radius = Weapon->GetRadius();
			Result.Circles.Add(Circle);
		}
	}
	if (!bAnyOptedIn)
	{
		return Result;
	}

	// Floor: under the landing points (the throw's floor under the miner), else the capsule bottom.
	const FVector Location = Miner->GetActorLocation();
	double FloorZ = Location.Z - Miner->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	if (Result.Circles.Num() > 0)
	{
		FloorZ = Result.Circles[0].Centre.Z;
	}

	// Same origin and direction as the throw (RRGrenadeThrow::ComputeLanding): the miner axis, the flattened aim.
	Result.Direction = Miner->GetAimDirection().GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);
	Result.Origin = FVector(Location.X, Location.Y, FloorZ);
	// Throw stop rule (task-614 Q2): the first block (rock, ore, arena walls and cliffs, barrel cells) stops the strip; robots never do.
	Result.StripLength = TraceReach;
	if (const ARRArenaGrid* Grid = Miner->GetArenaGrid(); IsValid(Grid))
	{
		Result.StripLength = FMath::Clamp(Grid->GetClearDistance(Location, Result.Direction, TraceReach), 0.f, TraceReach);
	}
	Result.InRangeLength = FMath::Clamp(LongestRange, 0.f, Result.StripLength);
	Result.bVisible = true;
	return Result;
}

void URRGroundAimZoneComponent::PlaceFlat(UStaticMeshComponent& Plane, const FVector& Centre, const FVector& Direction, float Length, float Width) const
{
	// Engine Plane: PlaneMeshSize square centred on its pivot in local XY, normal +Z; local +X along Direction, flat on the floor.
	const FQuat Rotation = FRotationMatrix::MakeFromXZ(Direction, FVector::UpVector).ToQuat();
	Plane.SetWorldLocationAndRotation(Centre, Rotation);
	Plane.SetWorldScale3D(FVector(Length / PlaneMeshSize, Width / PlaneMeshSize, 1.f));
	Plane.SetVisibility(true);
}

void URRGroundAimZoneComponent::RefreshZone()
{
	Zone = ComputeZone(Cast<ARRMiner>(GetOwner()));
	if (!Zone.bVisible || !InRangeMesh || !BeyondRangeMesh || PlaneMeshSize <= 0.f)
	{
		HideZone();
		return;
	}

	const FVector Lift(0.f, 0.f, FloorLift);
	// Strip: bright part from the miner (StripStartOffset out, off his feet) to the longest Range, dimmer part from there to what stops it.
	const float Start = FMath::Min(StripStartOffset, Zone.InRangeLength);
	const float Bright = Zone.InRangeLength - Start;
	if (Bright > KINDA_SMALL_NUMBER)
	{
		PlaceFlat(*InRangeMesh, Zone.Origin + Lift + Zone.Direction * (Start + Bright * 0.5f), Zone.Direction, Bright, StripWidth);
	}
	else
	{
		InRangeMesh->SetVisibility(false);
	}
	const float Beyond = Zone.StripLength - Zone.InRangeLength;
	if (Beyond > KINDA_SMALL_NUMBER)
	{
		PlaceFlat(*BeyondRangeMesh, Zone.Origin + Lift + Zone.Direction * (Zone.InRangeLength + Beyond * 0.5f), Zone.Direction, Beyond, StripWidth);
	}
	else
	{
		BeyondRangeMesh->SetVisibility(false);
	}

	// Landing circles, a hair above the strip so the two never fight in depth.
	AActor* Owner = GetOwner();
	for (int32 Index = 0; Index < Zone.Circles.Num(); ++Index)
	{
		if (!CircleMeshes.IsValidIndex(Index))
		{
			TObjectPtr<UMaterialInstanceDynamic> Material;
			UStaticMeshComponent* Plane = CreatePlane(*Owner, TEXT("GroundAimZoneCircle"), 1, Material);
			// Shape 1: a ring RingWidth wide inside the edge at RingOpacity over a fill disc at FillOpacity.
			Material->SetScalarParameterValue(ShapeParameterName, 1.f);
			Material->SetScalarParameterValue(FillOpacityParameterName, FillOpacity);
			Material->SetScalarParameterValue(RingOpacityParameterName, RingOpacity);
			CircleMeshes.Add(Plane);
			CircleMaterials.Add(Material);
		}
		const FRRGroundAimCircle& Circle = Zone.Circles[Index];
		// Ring width as a share of the radius (the material measures 1 at the circle edge).
		CircleMaterials[Index]->SetScalarParameterValue(RingWidthParameterName, FMath::Clamp(RingWidth / Circle.Radius, 0.f, 1.f));
		const float Diameter = 2.f * Circle.Radius;
		PlaceFlat(*CircleMeshes[Index], Circle.Centre + Lift + FVector(0.f, 0.f, 0.1f * (Index + 1)), Zone.Direction, Diameter, Diameter);
	}
	for (int32 Index = Zone.Circles.Num(); Index < CircleMeshes.Num(); ++Index)
	{
		CircleMeshes[Index]->SetVisibility(false);
	}
}

void URRGroundAimZoneComponent::HideZone()
{
	for (UStaticMeshComponent* Plane : CircleMeshes)
	{
		if (Plane)
		{
			Plane->SetVisibility(false);
		}
	}
	for (UStaticMeshComponent* Plane : { InRangeMesh.Get(), BeyondRangeMesh.Get() })
	{
		if (Plane)
		{
			Plane->SetVisibility(false);
		}
	}
}
