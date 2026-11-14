// Rogue Rigs - black box wreck display actor (task-558): the 2 x 2 Rig wreck mesh buried in rock, removed when the black box opens.

#include "Objectives/RRBlackBox.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "UObject/ConstructorHelpers.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRBlackBox)

ARRBlackBox::ARRBlackBox()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
	Body->SetupAttachment(Root);
	Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Body->SetCanEverAffectNavigation(false);
	// Actors cast no light shadow (task-472); buried in rock, the wreck needs no blob shadow either.
	Body->SetCastShadow(false);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> WreckMesh(TEXT("/Game/RogueRigs/Art/BlackBoxWreck/SM_BlackBoxWreck.SM_BlackBoxWreck"));
	if (WreckMesh.Succeeded())
	{
		Body->SetStaticMesh(WreckMesh.Object);
	}
}

void ARRBlackBox::Open_Implementation()
{
	if (bOpened)
	{
		return;
	}
	bOpened = true;
	SetActorHiddenInGame(true);
	SetLifeSpan(FMath::Max(DestroyDelay, 0.01f));
}
