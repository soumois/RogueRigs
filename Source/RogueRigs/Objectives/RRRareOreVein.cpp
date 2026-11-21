// Rogue Rigs - rare ore vein display actor (task-579): vein look, beacon, removal when dug.

#include "Objectives/RRRareOreVein.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRRareOreVein)

ARRRareOreVein::ARRRareOreVein()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	auto MakeMeshComponent = [this, Root](FName Name)
	{
		UStaticMeshComponent* Component = CreateDefaultSubobject<UStaticMeshComponent>(Name);
		Component->SetupAttachment(Root);
		Component->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Component->SetCanEverAffectNavigation(false);
		// Actors cast no light shadow (task-472).
		Component->SetCastShadow(false);
		return Component;
	};

	// Placeholder look until the owner's Meshy mesh (task-579-04): a crystal cluster in the chip magenta, on the wall face (+X) near
	// the rock top (cell 67 uu, rock top 153 uu).
	Body = MakeMeshComponent(TEXT("Body"));
	Body->SetRelativeLocation(FVector(30.f, 0.f, 110.f));
	Body->SetRelativeScale3D(FVector(1.6f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> VeinMesh(TEXT("/Game/RogueRigs/Art/OreChunk/SM_OreChunk_01.SM_OreChunk_01"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> VeinMaterial(TEXT("/Game/RogueRigs/Art/BlackBoxWreck/MI_BlackBox_Chip.MI_BlackBox_Chip"));
	if (VeinMesh.Succeeded())
	{
		Body->SetStaticMesh(VeinMesh.Object);
		if (VeinMaterial.Succeeded())
		{
			for (int32 Slot = 0; Slot < VeinMesh.Object->GetStaticMaterials().Num(); ++Slot)
			{
				Body->SetMaterial(Slot, VeinMaterial.Object);
			}
		}
	}

	// The shared blinking white beacon of secondary objective items, above the rock top.
	Beacon = MakeMeshComponent(TEXT("Beacon"));
	Beacon->SetRelativeLocation(FVector(0.f, 0.f, 175.f));
	Beacon->SetRelativeScale3D(FVector(0.18f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> BeaconMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BeaconMaterial(TEXT("/Game/RogueRigs/Art/ArmoredCrate/MI_ObjectiveBeacon.MI_ObjectiveBeacon"));
	if (BeaconMesh.Succeeded())
	{
		Beacon->SetStaticMesh(BeaconMesh.Object);
		if (BeaconMaterial.Succeeded())
		{
			Beacon->SetMaterial(0, BeaconMaterial.Object);
		}
	}
}

void ARRRareOreVein::Dig_Implementation()
{
	if (bDug)
	{
		return;
	}
	bDug = true;
	SetActorHiddenInGame(true);
	SetLifeSpan(FMath::Max(DestroyDelay, 0.01f));
}
