// Rogue Rigs - player controller of the main menu map (task-338-01): mouse cursor shown, UI-only input focused on the menu;
// New Run loading screen over the menu (task-379-01).

#include "Menu/RRMainMenuPlayerController.h"

#include "Engine/World.h"
#include "Menu/RRMainMenuGameMode.h"
#include "Menu/RRMainMenuWidget.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRTitleScreenWidget.h"
#include "Save/RRSaveSubsystem.h"
#include "Player/RRInputModes.h"
#include "RogueRigs.h"
#include "Run/RRRunTransitionSubsystem.h"
#include "UI/RRLoadingScreenWidget.h"

ARRMainMenuPlayerController::ARRMainMenuPlayerController()
{
	bShowMouseCursor = true;
	bEnableClickEvents = true;
}

void ARRMainMenuPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalPlayerController() || !GetLocalPlayer())
	{
		return;
	}

	if (URRRunTransitionSubsystem* Transition = URRRunTransitionSubsystem::Get(this))
	{
		BoundTransition = Transition;
		Transition->OnLoadingStarted.AddUniqueDynamic(this, &ARRMainMenuPlayerController::HandleLoadingStarted);
	}

	// A slot already loaded (back from a run) opens the menu; otherwise the title screen, then the saves screen.
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if ((Save && Save->HasActiveSlot()) || !ShowTitleScreen())
	{
		ShowMainMenu();
	}
	SetShowMouseCursor(true);
}

bool ARRMainMenuPlayerController::ShowTitleScreen()
{
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->TitleScreenWidgetClass.LoadSynchronous();
	URRTitleScreenWidget* Title = Class ? CreateWidget<URRTitleScreenWidget>(this, Class) : nullptr;
	if (!Title)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no title screen (class %s does not load); main menu at once."), *GetName(), *Settings->TitleScreenWidgetClass.ToString());
		return false;
	}
	Title->AddToViewport(Settings->TitleZOrder);
	RRInputModes::SetUIOnly(*this, Title);
	UE_LOG(LogRogueRigs, Log, TEXT("title screen shown (%s)."), *Title->GetClass()->GetName());
	return true;
}

void ARRMainMenuPlayerController::ShowMainMenu()
{
	if (!MainMenuWidget)
	{
		if (ARRMainMenuGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ARRMainMenuGameMode>() : nullptr)
		{
			MainMenuWidget = GameMode->CreateMainMenuWidget(this);
		}
	}
	RRInputModes::SetUIOnly(*this, MainMenuWidget);
}

void ARRMainMenuPlayerController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (URRRunTransitionSubsystem* Transition = BoundTransition.Get())
	{
		Transition->OnLoadingStarted.RemoveDynamic(this, &ARRMainMenuPlayerController::HandleLoadingStarted);
	}
	BoundTransition.Reset();
	Super::EndPlay(EndPlayReason);
}

void ARRMainMenuPlayerController::HandleLoadingStarted(int32 LevelIndex, const FString& LayoutName)
{
	// The menu stays drawn under the loading screen but takes no click or key any more (no second New Run).
	if (MainMenuWidget)
	{
		MainMenuWidget->SetIsEnabled(false);
		MainMenuWidget->SetVisibility(ESlateVisibility::HitTestInvisible);
	}

	ARRMainMenuGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ARRMainMenuGameMode>() : nullptr;
	if (!LoadingScreenWidget && GameMode)
	{
		LoadingScreenWidget = GameMode->CreateLoadingScreenWidget(this);
	}
	if (!LoadingScreenWidget)
	{
		UE_LOG(LogRogueRigs, Log, TEXT("%s: New Run loading of level %d without a loading screen (%s)."), *GetName(), LevelIndex,
			GameMode ? TEXT("LoadingScreenWidgetClass not set or not created") : TEXT("no main menu game mode"));
		return;
	}
	LoadingScreenWidget->ShowLoading(LevelIndex, LayoutName);

	RRInputModes::SetUIOnly(*this, LoadingScreenWidget);
	UE_LOG(LogRogueRigs, Log, TEXT("%s: loading screen shown over the main menu for level %d (layout %s, progress %s)."), *GetName(), LevelIndex, *LayoutName,
		LoadingScreenWidget->IsLoadingProgressMeasured() ? TEXT("measured") : TEXT("not measured"));
}
