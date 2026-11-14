// Rogue Rigs - armored crate display actor (task-557): the 2 x 2 crate mesh and its shadow over the grid crate cells, removed when the crate opens.

#include "Objectives/RRArmoredCrate.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"
#include "World/RRBlobShadowComponent.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRArmoredCrate)

ARRArmoredCrate::ARRArmoredCrate()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(Root);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Body->SetCanEverAffectNavigation(false);
	// Actors cast no light shadow (task-472): the blob shadow lies under the crate.
	Body->SetCastShadow(false);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CrateMesh(TEXT("/Game/RogueRigs/Art/ArmoredCrate/SM_ArmoredCrate.SM_ArmoredCrate"));
	if (CrateMesh.Succeeded())
	{
		Body->SetStaticMesh(CrateMesh.Object);
	}

	Shadow = CreateDefaultSubobject<URRBlobShadowComponent>(TEXT("Shadow"));
	Shadow->SetupAttachment(Root);
	Shadow->SetRelativeLocation(FVector(0.f, 0.f, Shadow->GetFloorOffset()));
	Shadow->SetFootprintDiameter(134.f);
}

void ARRArmoredCrate::Open_Implementation()
{
	if (bOpened)
	{
		return;
	}
	bOpened = true;
	SetActorHiddenInGame(true);
	SetLifeSpan(FMath::Max(DestroyDelay, 0.01f));
}
