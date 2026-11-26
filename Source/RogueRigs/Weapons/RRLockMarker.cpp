// Rogue Rigs - lock marker: the simple mark the homing SMG shows on each robot it locks.

#include "Weapons/RRLockMarker.h"

#include "Components/SceneComponent.h"
#include "World/RRShadows.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRLockMarker)

ARRLockMarker::ARRLockMarker(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryActorTick.bCanEverTick = false;
	SetActorEnableCollision(false);
	SetHidden(true);

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void ARRLockMarker::PostInitializeComponents()
{
	Super::PostInitializeComponents();
	RRShadows::DisableCastShadows(this);
}
