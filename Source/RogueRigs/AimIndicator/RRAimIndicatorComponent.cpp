// Rogue Rigs - aim indicator (gdd aim-indicator): a thin red laser sight from the shown rifle Muzzle along the miner's aim, stopped at the first robot or block, with a red dot where it touches.

#include "AimIndicator/RRAimIndicatorComponent.h"

#include "Settings/RRGameUserSettings.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/CollisionProfile.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Camera/PlayerCameraManager.h"
#include "GameFramework/PlayerController.h"
#include "Enemies/RREnemy.h"
#include "Grid/RRArenaGrid.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "Misc/PackageName.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "Weapons/RRWeapon.h"

const FName URRAimIndicatorComponent::ColorParameterName(TEXT("Color"));
const FName URRAimIndicatorComponent::EmissiveGainParameterName(TEXT("EmissiveGain"));
const FName URRAimIndicatorComponent::OpacityParameterName(TEXT("Opacity"));
const FName URRAimIndicatorComponent::CoreFracParameterName(TEXT("CoreFrac"));
const FName URRAimIndicatorComponent::GlowOpacityParameterName(TEXT("GlowOpacity"));
const FName URRAimIndicatorComponent::TipFadeFracParameterName(TEXT("TipFadeFrac"));
const FName URRAimIndicatorComponent::DotTintParameterName(TEXT("Tint"));
const FName URRAimIndicatorComponent::DotEdgeParameterName(TEXT("EdgeStart"));

namespace RRAimIndicator
{
	/** Default mesh and material resolved once per run (the path each was resolved for, the result, whether the warning was logged). */
	FSoftObjectPath MeshPath;
	TWeakObjectPtr<UObject> Mesh;
	bool bMeshWarned = false;
	FSoftObjectPath MaterialPath;
	TWeakObjectPtr<UObject> Material;
	bool bMaterialWarned = false;
	FSoftObjectPath DotMaterialPath;
	TWeakObjectPtr<UObject> DotMaterial;
	bool bDotMaterialWarned = false;
}

URRAimIndicatorComponent::URRAimIndicatorComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	// After the miner's tick (aim and yaw, TG_PrePhysics), its movement and the hand pose: placed on this frame's Muzzle and aim.
	PrimaryComponentTick.TickGroup = TG_PostPhysics;
	bCanEverAffectNavigation = false;
	LaserLength = TraceReach;
}

UObject* URRAimIndicatorComponent::ResolveAsset(const FSoftObjectPath& Path, const TCHAR* What, FSoftObjectPath& CachedPath, TWeakObjectPtr<UObject>& Cache, bool& bWarned)
{
	// Resolved again when the path changed or the cached asset was collected (editor, between two plays).
	if (CachedPath != Path || !Cache.IsValid())
	{
		CachedPath = Path;
		Cache = nullptr;
		// Check the package first: loading a missing asset makes the engine log its own warning on every try.
		const FString PackageName = Path.GetLongPackageName();
		if (!PackageName.IsEmpty() && FPackageName::DoesPackageExist(PackageName))
		{
			Cache = Path.TryLoad();
		}
		if (!Cache.IsValid() && !bWarned)
		{
			bWarned = true;
			UE_LOG(LogRogueRigs, Warning, TEXT("Aim indicator: %s %s not found; the aim laser is not drawn (task-415-02)."), What, *Path.ToString());
		}
	}
	return Cache.Get();
}

void URRAimIndicatorComponent::BeginPlay()
{
	Super::BeginPlay();

	LaserLength = TraceReach;

	UStaticMesh* PlaneMesh = nullptr;
	UMaterialInterface* LaserMaterial = nullptr;
	{
		using namespace RRAimIndicator;
		PlaneMesh = Cast<UStaticMesh>(ResolveAsset(DefaultMeshPath, TEXT("mesh"), MeshPath, Mesh, bMeshWarned));
		LaserMaterial = Cast<UMaterialInterface>(ResolveAsset(DefaultMaterialPath, TEXT("material"), MaterialPath, Material, bMaterialWarned));
	}

	AActor* Owner = GetOwner();
	if (!PlaneMesh || !LaserMaterial || !Owner)
	{
		// Missing asset: nothing to draw (warned once in ResolveAsset).
		IndicatorMaterialInstance = nullptr;
		SetComponentTickEnabled(false);
		return;
	}

	// Translucent sort: red glow under the pale core, the dot halo over the line, the dot centre on top (task-561).
	LaserMesh = CreatePlane(*Owner, *PlaneMesh, TEXT("AimLaserMesh"), 0);
	CoreMesh = CreatePlane(*Owner, *PlaneMesh, TEXT("AimLaserCoreMesh"), 1);
	IndicatorMaterialInstance = UMaterialInstanceDynamic::Create(LaserMaterial, this);
	LaserMesh->SetMaterial(0, IndicatorMaterialInstance);
	CoreMaterialInstance = UMaterialInstanceDynamic::Create(LaserMaterial, this);
	CoreMesh->SetMaterial(0, CoreMaterialInstance);

	// A missing dot material only removes the end dot (warned once).
	UMaterialInterface* DotMaterial = Cast<UMaterialInterface>(ResolveAsset(DotMaterialPath, TEXT("dot material"),
		RRAimIndicator::DotMaterialPath, RRAimIndicator::DotMaterial, RRAimIndicator::bDotMaterialWarned));
	if (DotMaterial)
	{
		DotHaloMesh = CreatePlane(*Owner, *PlaneMesh, TEXT("AimLaserDotHaloMesh"), 2);
		DotMesh = CreatePlane(*Owner, *PlaneMesh, TEXT("AimLaserDotMesh"), 3);
		DotHaloMaterialInstance = UMaterialInstanceDynamic::Create(DotMaterial, this);
		DotHaloMesh->SetMaterial(0, DotHaloMaterialInstance);
		DotMaterialInstance = UMaterialInstanceDynamic::Create(DotMaterial, this);
		DotMesh->SetMaterial(0, DotMaterialInstance);
	}
	ApplyParameters();

	RefreshIndicator();
}

UStaticMeshComponent* URRAimIndicatorComponent::CreatePlane(AActor& Owner, UStaticMesh& Mesh, const TCHAR* Name, int32 SortPriority)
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
	// Hidden until the first refresh.
	Plane->SetVisibleFlag(false);
	// Placed in world space every tick: the owner's rotation, scale and capsule height never leak into the plane.
	Plane->SetUsingAbsoluteLocation(true);
	Plane->SetUsingAbsoluteRotation(true);
	Plane->SetUsingAbsoluteScale(true);
	Plane->SetStaticMesh(&Mesh);
	Plane->SetupAttachment(this);
	Plane->RegisterComponent();
	return Plane;
}

void URRAimIndicatorComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	for (TObjectPtr<UStaticMeshComponent>* Plane : { &LaserMesh, &CoreMesh, &DotHaloMesh, &DotMesh })
	{
		if (*Plane)
		{
			(*Plane)->DestroyComponent();
			*Plane = nullptr;
		}
	}
	Super::EndPlay(EndPlayReason);
}

void URRAimIndicatorComponent::ApplyParameters()
{
	// M_AimLaser opacity = max(core, GlowOpacity x (1 - d)^2) x Opacity, d = 0 on the line axis and 1 at the plane edge.
	// Glow plane (task-561): no core (CoreFrac 0), red glow peaking at GlowOpacity on the axis. Core plane: all core (CoreFrac 1),
	// pale red at Opacity, no glow.
	if (IndicatorMaterialInstance)
	{
		IndicatorMaterialInstance->SetVectorParameterValue(ColorParameterName, Color);
		IndicatorMaterialInstance->SetScalarParameterValue(EmissiveGainParameterName, EmissiveGain);
		IndicatorMaterialInstance->SetScalarParameterValue(OpacityParameterName, 1.f);
		IndicatorMaterialInstance->SetScalarParameterValue(CoreFracParameterName, 0.f);
		IndicatorMaterialInstance->SetScalarParameterValue(GlowOpacityParameterName, GlowOpacity);
		// No fade at the tip (task-468 Q2): the line ends sharp on the wall, robot or barrel that stops it. M_AimLaser divides by
		// max(TipFadeFrac, 0.0001), so 0 keeps the whole length opaque.
		IndicatorMaterialInstance->SetScalarParameterValue(TipFadeFracParameterName, 0.f);
	}
	if (CoreMaterialInstance)
	{
		CoreMaterialInstance->SetVectorParameterValue(ColorParameterName, CoreColor);
		CoreMaterialInstance->SetScalarParameterValue(EmissiveGainParameterName, EmissiveGain);
		CoreMaterialInstance->SetScalarParameterValue(OpacityParameterName, Opacity);
		CoreMaterialInstance->SetScalarParameterValue(CoreFracParameterName, 1.f);
		CoreMaterialInstance->SetScalarParameterValue(GlowOpacityParameterName, 0.f);
		CoreMaterialInstance->SetScalarParameterValue(TipFadeFracParameterName, 0.f);
	}
	// M_BlobShadow disc opacity = (1 - smoothstep(EdgeStart, 1, 2 x distance(UV, 0.5))) x custom primitive data 0.
	// Halo: soft from the centre out (EdgeStart 0). Centre: opaque with a short soft rim.
	const float HaloDiameter = DotDiameter + 2.f * DotHaloWidth;
	if (DotHaloMaterialInstance && DotHaloMesh)
	{
		DotHaloMaterialInstance->SetVectorParameterValue(DotTintParameterName, Color * DotHaloGain);
		DotHaloMaterialInstance->SetScalarParameterValue(DotEdgeParameterName, 0.f);
		DotHaloMesh->SetCustomPrimitiveDataFloat(DotOpacityDataIndex, DotHaloOpacity);
		DotHaloMesh->SetWorldScale3D(FVector(HaloDiameter / LaserMeshSize, HaloDiameter / LaserMeshSize, 1.f));
	}
	if (DotMaterialInstance && DotMesh)
	{
		DotMaterialInstance->SetVectorParameterValue(DotTintParameterName, DotColor * DotGain);
		DotMaterialInstance->SetScalarParameterValue(DotEdgeParameterName, 0.7f);
		DotMesh->SetCustomPrimitiveDataFloat(DotOpacityDataIndex, 1.f);
		DotMesh->SetWorldScale3D(FVector(DotDiameter / LaserMeshSize, DotDiameter / LaserMeshSize, 1.f));
	}
}

void URRAimIndicatorComponent::PlaceDot(const ARRMiner& Miner, const FVector& End, bool bShow)
{
	if (!DotMesh || !DotHaloMesh)
	{
		return;
	}
	const APlayerController* Controller = Cast<APlayerController>(Miner.GetController());
	if (!bShow || !Controller || !Controller->PlayerCameraManager)
	{
		DotMesh->SetVisibility(false);
		DotHaloMesh->SetVisibility(false);
		return;
	}
	// Camera-facing (plane normal +Z toward the camera), so the game camera sees a round dot; pulled toward the camera so the
	// wall face or the robot body it rests on does not cut it (depth test stays on).
	const FVector ToCamera = -Controller->PlayerCameraManager->GetCameraCacheView().Rotation.Vector();
	const FQuat Rotation = FRotationMatrix::MakeFromZ(ToCamera).ToQuat();
	const FVector Location = End + ToCamera * DotLift;
	DotHaloMesh->SetWorldLocationAndRotation(Location, Rotation);
	DotMesh->SetWorldLocationAndRotation(Location + ToCamera * 0.5f, Rotation);
	DotHaloMesh->SetVisibility(true);
	DotMesh->SetVisibility(true);
}

ARRMiner* URRAimIndicatorComponent::GetOwnerMiner() const
{
	return Cast<ARRMiner>(GetOwner());
}

void URRAimIndicatorComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	RefreshIndicator();
}

bool URRAimIndicatorComponent::FindLaserOrigin(const ARRMiner& Miner, FVector& OutOrigin, float& OutVerticalHalfHeight) const
{
	OutVerticalHalfHeight = 0.f;
	const ARRWeapon* FirstWeapon = nullptr;
	for (const ARRWeapon* Weapon : Miner.GetWeapons())
	{
		if (IsValid(Weapon))
		{
			FirstWeapon = Weapon;
			break;
		}
	}
	if (!FirstWeapon)
	{
		return false;
	}
	if (const ARRWeapon* HandWeapon = FirstWeapon->FindHandWeapon(); HandWeapon && HandWeapon->GetMuzzle())
	{
		// The shown rifle Muzzle, where the shots leave (task-412); the shot capsule height gives the robot sweep its vertical reach.
		OutOrigin = HandWeapon->GetMuzzle()->GetComponentLocation();
		OutVerticalHalfHeight = HandWeapon->GetShotPlacement().CapsuleHalfHeight;
		return true;
	}
	OutOrigin = FirstWeapon->GetShotOrigin();
	return true;
}

float URRAimIndicatorComponent::FindBlockDistance(const ARRArenaGrid& Grid, const FVector& Origin, const FVector& Direction, float MaxDistance) const
{
	// Owner 2026-11-18 (task-561, "Corrige juste le baril"): a barrel stops the line on its drawn body, not on its cell edge.
	// Rock and the other blocks keep the cell face. A line that crosses a barrel cell without touching the body goes on.
	const float BarrelRadius = Grid.GetBarrelBodyRadius();
	const float Step = FMath::Max(Grid.GetCellSize() * 0.05f, 1.f);
	float Start = 0.f;
	for (int32 Barrels = 0; Barrels < 8; ++Barrels)
	{
		const float Clear = Start + Grid.GetClearDistance(Origin + Direction * Start, Direction, MaxDistance - Start);
		if (Clear >= MaxDistance)
		{
			return MaxDistance;
		}
		const FIntPoint Cell = Grid.GetCellAtWorld(Origin + Direction * (Clear + 0.5f));
		if (Grid.GetCellType(Cell) != ERRCellType::Barrel)
		{
			return Clear;
		}
		// 2D ray against the barrel body circle around the cell centre.
		const FVector2D ToCentre = FVector2D(Grid.GetCellCenter(Cell.X, Cell.Y) - Origin);
		const FVector2D Dir2D = FVector2D(Direction).GetSafeNormal();
		const float Along = FVector2D::DotProduct(ToCentre, Dir2D);
		const float MissSq = ToCentre.SizeSquared() - Along * Along;
		if (MissSq <= BarrelRadius * BarrelRadius)
		{
			return FMath::Clamp(Along - FMath::Sqrt(BarrelRadius * BarrelRadius - MissSq), Clear, MaxDistance);
		}
		// Missed the body: walk past this barrel cell and search again.
		Start = Clear + 0.5f;
		while (Start < MaxDistance && Grid.GetCellAtWorld(Origin + Direction * Start) == Cell)
		{
			Start += Step;
		}
		if (Start >= MaxDistance)
		{
			return MaxDistance;
		}
	}
	return Start;
}

float URRAimIndicatorComponent::FindRobotDistance(const ARRMiner& Miner, const FVector& Origin, const FVector& Direction, float VerticalHalfHeight, float MaxDistance) const
{
	const UWorld* World = GetWorld();
	if (!World || MaxDistance <= 0.f)
	{
		return MaxDistance;
	}

	const float Radius = FMath::Max(RobotSweepRadius, 0.f);
	const FCollisionShape Shape = FCollisionShape::MakeCapsule(Radius, FMath::Max(VerticalHalfHeight, Radius));
	// Robots are found by their hit capsule (object type Pawn, the shape the shots hit); other pawns are filtered below.
	const FCollisionObjectQueryParams ObjectParams(ECC_Pawn);
	FCollisionQueryParams Params(SCENE_QUERY_STAT(RRAimLaserRobots), /*bTraceComplex*/ false, &Miner);

	TArray<FHitResult> Hits;
	World->SweepMultiByObjectType(Hits, Origin, Origin + Direction * MaxDistance, FQuat::Identity, ObjectParams, Shape, Params);

	float Nearest = MaxDistance;
	for (const FHitResult& Hit : Hits)
	{
		const ARREnemy* Robot = Cast<ARREnemy>(Hit.GetActor());
		if (!IsValid(Robot) || Robot->IsDead() || Robot->IsDeathPending() || Hit.GetComponent() != Robot->GetHitCapsule())
		{
			continue;
		}
		// Initial overlap (robot on the Muzzle): distance 0.
		Nearest = FMath::Min(Nearest, Hit.bStartPenetrating ? 0.f : Hit.Distance);
	}
	return Nearest;
}

void URRAimIndicatorComponent::RefreshIndicator()
{
	const ARRMiner* Miner = GetOwnerMiner();
	// Options screen Aim indicator toggle off (task-500-03): hidden, read each tick so the change shows at once.
	if (!IndicatorMaterialInstance || !LaserMesh || !IsValid(Miner) || Miner->IsActorBeingDestroyed() || Miner->IsDead()
		|| !URRGameUserSettings::IsGameplayToggleOn(ERRGameplayToggle::AimIndicator))
	{
		HideIndicator();
		return;
	}

	FVector Origin;
	float VerticalHalfHeight = 0.f;
	if (!FindLaserOrigin(*Miner, Origin, VerticalHalfHeight))
	{
		HideIndicator();
		return;
	}
	const FVector Forward = Miner->GetAimDirection().GetSafeNormal2D(UE_SMALL_NUMBER, FVector::ForwardVector);

	// No length cap (task-468): the nearer of the first block cell (rock, ore, barrel; the arena border is rock) and the first
	// living robot on the aim line, searched over TraceReach (past the screen edge when nothing is in the way).
	float Length = TraceReach;
	if (const ARRArenaGrid* Grid = Miner->GetArenaGrid(); IsValid(Grid))
	{
		Length = FMath::Min(Length, FindBlockDistance(*Grid, Origin, Forward, Length));
	}
	Length = FMath::Min(Length, FindRobotDistance(*Miner, Origin, Forward, VerticalHalfHeight, Length));
	LaserLength = FMath::Max(Length, 0.f);

	if (LaserLength <= KINDA_SMALL_NUMBER || LaserMeshSize <= 0.f)
	{
		HideIndicator();
		return;
	}

	// Engine Plane: LaserMeshSize square centred on its pivot in local XY, normal +Z, UV.x = 0 at local -X and 1 at +X (checked
	// on the mesh vertices, task-415-02). Local +X along the aim, flat (horizontal) at the Muzzle height: UV.x = 0 at the Muzzle.
	const FQuat Rotation = FRotationMatrix::MakeFromXZ(Forward, FVector::UpVector).ToQuat();
	const FVector Centre = Origin + Forward * (LaserLength * 0.5f);
	LaserMesh->SetWorldLocationAndRotation(Centre, Rotation);
	LaserMesh->SetWorldScale3D(FVector(LaserLength / LaserMeshSize, Width / LaserMeshSize, 1.f));
	LaserMesh->SetVisibility(true);
	if (CoreMesh)
	{
		// A hair above the glow so the two coplanar planes never fight in depth.
		CoreMesh->SetWorldLocationAndRotation(Centre + FVector(0.f, 0.f, 0.05f), Rotation);
		CoreMesh->SetWorldScale3D(FVector(LaserLength / LaserMeshSize, CoreWidth / LaserMeshSize, 1.f));
		CoreMesh->SetVisibility(true);
	}

	// End dot only where the line touches a robot or a block (task-561): with nothing in the way it runs to TraceReach, off screen.
	PlaceDot(*Miner, Origin + Forward * LaserLength, LaserLength < TraceReach - 1.f);
}

void URRAimIndicatorComponent::HideIndicator()
{
	for (UStaticMeshComponent* Plane : { LaserMesh.Get(), CoreMesh.Get(), DotHaloMesh.Get(), DotMesh.Get() })
	{
		if (Plane)
		{
			Plane->SetVisibility(false);
		}
	}
}
