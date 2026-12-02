// Rogue Rigs - rare ore vein display actor (task-579): vein look, removal when dug.

#include "Objectives/RRRareOreVein.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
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

	// Crew-built vein (task-579-03, Tools/art/blender/rare_ore.py): faceted emerald crystals growing out of the top and faces of the
	// grid's own rock cell; pivot at the cell centre on the floor top, +X = the wall face to the floor. Materials are on the mesh slots.
	Body = MakeMeshComponent(TEXT("Body"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> VeinMesh(TEXT("/Game/RogueRigs/Art/RareOre/SM_RareOreVein_01.SM_RareOreVein_01"));
	if (VeinMesh.Succeeded())
	{
		Body->SetStaticMesh(VeinMesh.Object);
	}
	// No beacon (owner 2026-12-02: "retire juste la light qui clignote"): the glowing crystals mark the vein.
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
