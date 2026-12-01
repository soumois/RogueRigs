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

	// Crew-built vein seam (task-579-03, Tools/art/blender/rare_ore.py): emerald plates set into the faces and the top of the grid's own
	// rock cell; pivot at the cell centre on the floor top, +X = the wall face to the floor. Materials are on the mesh slots.
	Body = MakeMeshComponent(TEXT("Body"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> VeinMesh(TEXT("/Game/RogueRigs/Art/RareOre/SM_RareOreVein_01.SM_RareOreVein_01"));
	if (VeinMesh.Succeeded())
	{
		Body->SetStaticMesh(VeinMesh.Object);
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
