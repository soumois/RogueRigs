// Rogue Rigs - placeholder flame look: cartoon flame puffs flying through a cone while its weapon sprays (instanced meshes, no Niagara).

#include "Weapons/RRFlameLookComponent.h"

#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRFlameLookComponent)

URRFlameLookComponent::URRFlameLookComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
	// After the owner moved and aimed this frame (the owner sets the cone in its own tick).
	PrimaryComponentTick.TickGroup = TG_PostUpdateWork;

	// Instances are world transforms: the component stays at the world identity whatever it is attached to.
	SetUsingAbsoluteLocation(true);
	SetUsingAbsoluteRotation(true);
	SetUsingAbsoluteScale(true);

	SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	SetGenerateOverlapEvents(false);
	SetCanEverAffectNavigation(false);
	CastShadow = false;
	bCastDynamicShadow = false;
	NumCustomDataFloats = 1;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		SetStaticMesh(SphereMesh.Object);
	}
}

void URRFlameLookComponent::SetCone(const FVector& Origin, float Yaw, float Range, float HalfAngleDeg)
{
	ConeOrigin = Origin;
	ConeYaw = Yaw;
	ConeRange = FMath::Max(Range, 0.f);
	ConeHalfAngleDeg = FMath::Clamp(HalfAngleDeg, 0.f, 89.f);
}

void URRFlameLookComponent::SetSpraying(bool bInSpraying)
{
	if (bSpraying != bInSpraying)
	{
		bSpraying = bInSpraying;
		EmitCarry = 0.f;
	}
}

int32 URRFlameLookComponent::GetLivePuffCount() const
{
	return Puffs.Num();
}

TArray<FVector> URRFlameLookComponent::GetLivePuffLocations() const
{
	TArray<FVector> Result;
	Result.Reserve(Puffs.Num());
	for (const FPuff& Puff : Puffs)
	{
		Result.Add(PuffTransform(Puff).GetLocation());
	}
	return Result;
}

FTransform URRFlameLookComponent::PuffTransform(const FPuff& Puff) const
{
	const float T = Puff.Lifetime > 0.f ? FMath::Clamp(Puff.Age / Puff.Lifetime, 0.f, 1.f) : 1.f;
	const float Distance = ConeRange * T;
	const float HalfAngleRad = FMath::DegreesToRadians(ConeHalfAngleDeg);
	const float HalfWidthAtEnd = ConeRange * FMath::Tan(HalfAngleRad);
	const float Yaw = ConeYaw + Puff.AngleShare * FillShare * ConeHalfAngleDeg;
	const FVector Flat = FRotator(0.f, Yaw, 0.f).Vector();
	const float Height = Puff.HeightShare * HeightShare * HalfWidthAtEnd * T;
	const FVector Location = ConeOrigin + Flat * Distance + FVector(0.f, 0.f, Height);

	const float EndDiameter = FMath::Max(2.f * HalfWidthAtEnd * EndDiameterShare, StartDiameter);
	float Diameter = FMath::Lerp(StartDiameter, EndDiameter, T) * Puff.SizeFactor;
	const float ShrinkStart = 1.f - ShrinkShare;
	if (T > ShrinkStart)
	{
		Diameter *= FMath::Clamp((1.f - T) / ShrinkShare, 0.f, 1.f);
	}
	// Engine sphere: 100 uu across at scale 1; stretched a little along the flight.
	const float Scale = Diameter / 100.f;
	return FTransform(FRotator(0.f, Yaw, 0.f), Location, FVector(Scale * 1.3f, Scale, Scale));
}

void URRFlameLookComponent::EnsureInstances()
{
	const int32 Missing = MaxPuffs - GetInstanceCount();
	if (Missing <= 0)
	{
		return;
	}
	TArray<FTransform> Hidden;
	Hidden.Init(FTransform(FQuat::Identity, FVector::ZeroVector, FVector::ZeroVector), Missing);
	AddInstances(Hidden, /*bShouldReturnIndices*/ false, /*bWorldSpace*/ false);
}

void URRFlameLookComponent::AdvancePuffs(float DeltaTime)
{
	// Age and drop the finished puffs.
	for (int32 Index = Puffs.Num() - 1; Index >= 0; --Index)
	{
		Puffs[Index].Age += DeltaTime;
		if (Puffs[Index].Age >= Puffs[Index].Lifetime)
		{
			Puffs.RemoveAtSwap(Index);
		}
	}
	// Emit the puffs due this frame, spread over the frame so they do not bunch at the apex.
	if (bSpraying && ConeRange > 0.f)
	{
		EmitCarry += PuffsPerSecond * DeltaTime;
		const int32 Due = FMath::FloorToInt32(EmitCarry);
		EmitCarry -= Due;
		for (int32 Emit = 0; Emit < Due && Puffs.Num() < MaxPuffs; ++Emit)
		{
			FPuff& Puff = Puffs.AddDefaulted_GetRef();
			Puff.Lifetime = PuffLifetime * (1.f + FMath::FRandRange(-LifetimeJitter, LifetimeJitter));
			Puff.Age = Due > 0 ? DeltaTime * (static_cast<float>(Emit) / Due) : 0.f;
			Puff.AngleShare = FMath::FRandRange(-1.f, 1.f);
			Puff.HeightShare = FMath::FRandRange(-1.f, 1.f);
			Puff.SizeFactor = FMath::FRandRange(0.8f, 1.2f);
		}
	}

	if (Puffs.IsEmpty() && bIdleWritten)
	{
		return;
	}
	EnsureInstances();
	const int32 Count = GetInstanceCount();
	TArray<FTransform> Transforms;
	Transforms.Reserve(Count);
	for (int32 Index = 0; Index < Count; ++Index)
	{
		if (Puffs.IsValidIndex(Index))
		{
			const FPuff& Puff = Puffs[Index];
			Transforms.Add(PuffTransform(Puff));
			SetCustomDataValue(Index, 0, Puff.Lifetime > 0.f ? FMath::Clamp(Puff.Age / Puff.Lifetime, 0.f, 1.f) : 1.f, false);
		}
		else
		{
			Transforms.Add(FTransform(FQuat::Identity, ConeOrigin, FVector::ZeroVector));
		}
	}
	BatchUpdateInstancesTransforms(0, Transforms, /*bWorldSpace*/ false, /*bMarkRenderStateDirty*/ true, /*bTeleport*/ true);
	bIdleWritten = Puffs.IsEmpty();
}

void URRFlameLookComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AdvancePuffs(DeltaTime);
}
