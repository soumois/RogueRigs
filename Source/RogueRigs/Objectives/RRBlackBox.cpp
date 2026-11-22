// Rogue Rigs - black box wreck display actor (task-558, rules of task-577): wreck mesh, hit flash, health bar, break-apart.

#include "Objectives/RRBlackBox.h"

#include "Components/StaticMeshComponent.h"
#include "Components/WidgetComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/World.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "TimerManager.h"
#include "UI/RRWorldHealthBarWidget.h"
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
	// Actors cast no light shadow (task-472).
	Body->SetCastShadow(false);
	static ConstructorHelpers::FObjectFinder<UStaticMesh> WreckMesh(TEXT("/Game/RogueRigs/Art/BlackBox/SM_BlackBoxPod.SM_BlackBoxPod"));
	if (WreckMesh.Succeeded())
	{
		Body->SetStaticMesh(WreckMesh.Object);
	}

	HealthBar = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBar"));
	HealthBar->SetupAttachment(Root);
	HealthBar->SetWidgetSpace(EWidgetSpace::Screen);
	HealthBar->SetWidgetClass(URRWorldHealthBarWidget::StaticClass());
	HealthBar->SetDrawAtDesiredSize(false);
	HealthBar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	HealthBar->SetCanEverAffectNavigation(false);
	HealthBar->SetCastShadow(false);
	HealthBar->SetHiddenInGame(true);
}

void ARRBlackBox::BeginPlay()
{
	// Values a Blueprint may have changed, applied before the widget component creates its widget.
	Body->SetRelativeScale3D(FVector(FMath::Max(BodyScale, 0.01f)));
	HealthBar->SetRelativeLocation(FVector(0.f, 0.f, HealthBarHeight));
	HealthBar->SetDrawSize(HealthBarSize);
	HealthBar->SetPivot(FVector2D(0.5, 0.5));
	Super::BeginPlay();
}

void ARRBlackBox::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FlashTimer);
	}
	Super::EndPlay(EndPlayReason);
}

void ARRBlackBox::NotifyDamaged_Implementation(float Damage, float HealthLeft, float MaxHealth)
{
	if (bBroken)
	{
		return;
	}
	HealthBarFraction = MaxHealth > 0.f ? FMath::Clamp(HealthLeft / MaxHealth, 0.f, 1.f) : 0.f;
	bHealthBarShown = true;
	HealthBar->SetHiddenInGame(false);
	if (URRWorldHealthBarWidget* Bar = Cast<URRWorldHealthBarWidget>(HealthBar->GetUserWidgetObject()))
	{
		Bar->SetFraction(HealthBarFraction);
	}

	SetFlash(true);
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(FlashTimer, this, &ARRBlackBox::EndFlash, FMath::Max(FlashSeconds, 0.01f), false);
	}
}

void ARRBlackBox::Break_Implementation()
{
	if (bBroken)
	{
		return;
	}
	bBroken = true;
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(FlashTimer);
	}
	SetFlash(false);
	HealthBar->SetHiddenInGame(true);
	SetActorHiddenInGame(true);
	SetLifeSpan(FMath::Max(DestroyDelay, 0.01f));
}

void ARRBlackBox::EnsureFlashMaterials()
{
	if (bFlashMaterialsReady)
	{
		return;
	}
	bFlashMaterialsReady = true;
	for (int32 Index = 0; Index < Body->GetNumMaterials(); ++Index)
	{
		UMaterialInstanceDynamic* Material = Body->CreateDynamicMaterialInstance(Index);
		if (!Material)
		{
			continue;
		}
		FFlashSlot& Slot = FlashSlots.AddDefaulted_GetRef();
		Slot.Material = Material;
		Slot.bHasColor = Material->GetVectorParameterValue(FMaterialParameterInfo(FlashColorParameter), Slot.Color);
		Slot.bHasStrength = Material->GetScalarParameterValue(FMaterialParameterInfo(FlashStrengthParameter), Slot.Strength);
	}
}

void ARRBlackBox::SetFlash(bool bOn)
{
	if (!bOn && !bFlashing)
	{
		return;
	}
	EnsureFlashMaterials();
	bFlashing = bOn;
	for (const FFlashSlot& Slot : FlashSlots)
	{
		UMaterialInstanceDynamic* Material = Slot.Material.Get();
		if (!Material)
		{
			continue;
		}
		if (Slot.bHasColor)
		{
			Material->SetVectorParameterValue(FlashColorParameter, bOn ? FlashColor : Slot.Color);
		}
		if (Slot.bHasStrength)
		{
			Material->SetScalarParameterValue(FlashStrengthParameter, bOn ? FlashStrength : Slot.Strength);
		}
	}
}

void ARRBlackBox::EndFlash()
{
	SetFlash(false);
}
