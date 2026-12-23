// Rogue Rigs - player controller of the main menu map (task-338-01): mouse cursor shown, UI-only input focused on the menu;
// New Run loading screen over the menu (task-379-01).

#include "Menu/RRMainMenuPlayerController.h"

#include "Engine/World.h"
#include "Menu/RRMainMenuGameMode.h"
#include "Menu/RRMainMenuWidget.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRSavesScreenWidget.h"
#include "Menu/RRTitleScreenWidget.h"
#include "Menu/RRUpgradesScreenWidget.h"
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
	if (Save && Save->HasActiveSlot())
	{
		ShowMainMenu();
	}
	else
	{
		ShowTitle();
	}
	SetShowMouseCursor(true);
}

template <typename T>
void ARRMainMenuPlayerController::CloseScreen(TObjectPtr<T>& Screen)
{
	if (Screen)
	{
		Screen->RemoveFromParent();
		Screen = nullptr;
	}
}

void ARRMainMenuPlayerController::SetMainMenuState(bool bVisible, bool bInteractive)
{
	if (MainMenuWidget)
	{
		MainMenuWidget->SetVisibility(!bVisible ? ESlateVisibility::Collapsed
			: (bInteractive ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::HitTestInvisible));
	}
}

void ARRMainMenuPlayerController::ShowTitle()
{
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->TitleScreenWidgetClass.LoadSynchronous();
	if (!TitleWidget)
	{
		TitleWidget = Class ? CreateWidget<URRTitleScreenWidget>(this, Class) : nullptr;
		if (!TitleWidget)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("%s: no title screen (class %s does not load); main menu at once."), *GetName(), *Settings->TitleScreenWidgetClass.ToString());
			ShowMainMenu();
			return;
		}
		TitleWidget->OnContinue.BindUObject(this, &ARRMainMenuPlayerController::ShowSaves);
		TitleWidget->AddToViewport(Settings->TitleZOrder);
	}
	CloseScreen(SavesWidget);
	CloseScreen(UpgradesWidget);
	SetMainMenuState(/*bVisible*/ false, /*bInteractive*/ false);
	TitleWidget->SetTextsVisible(true);
	RRInputModes::SetUIOnly(*this, TitleWidget);
	UE_LOG(LogRogueRigs, Log, TEXT("title screen shown (%s)."), *TitleWidget->GetClass()->GetName());
}

void ARRMainMenuPlayerController::ShowSaves()
{
	if (SavesWidget)
	{
		return;
	}
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->SavesScreenWidgetClass.LoadSynchronous();
	URRSavesScreenWidget* Screen = Class ? CreateWidget<URRSavesScreenWidget>(this, Class) : nullptr;
	if (!Screen)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: no saves screen (class %s does not load); main menu at once."), *GetName(), *Settings->SavesScreenWidgetClass.ToString());
		ShowMainMenu();
		return;
	}
	CloseScreen(UpgradesWidget);
	SetMainMenuState(/*bVisible*/ !TitleWidget, /*bInteractive*/ false);
	if (TitleWidget)
	{
		// The background stays under the blur, without the logo behind the cards.
		TitleWidget->SetTextsVisible(false);
	}
	SavesWidget = Screen;
	SavesWidget->OnSaveSelected.BindUObject(this, &ARRMainMenuPlayerController::ShowMainMenu);
	SavesWidget->OnBack.BindUObject(this, &ARRMainMenuPlayerController::HandleSavesBack);
	SavesWidget->AddToViewport(Settings->SavesZOrder);
	RRInputModes::SetUIOnly(*this, SavesWidget);
	UE_LOG(LogRogueRigs, Log, TEXT("saves screen shown (%s)."), *SavesWidget->GetClass()->GetName());
}

void ARRMainMenuPlayerController::HandleSavesBack()
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (Save && Save->HasActiveSlot())
	{
		ShowMainMenu();
		return;
	}
	ShowTitle();
}

void ARRMainMenuPlayerController::ShowMainMenu()
{
	CloseScreen(TitleWidget);
	CloseScreen(SavesWidget);
	CloseScreen(UpgradesWidget);
	if (!MainMenuWidget)
	{
		if (ARRMainMenuGameMode* GameMode = GetWorld() ? GetWorld()->GetAuthGameMode<ARRMainMenuGameMode>() : nullptr)
		{
			MainMenuWidget = GameMode->CreateMainMenuWidget(this);
		}
	}
	SetMainMenuState(/*bVisible*/ true, /*bInteractive*/ true);
	RRInputModes::SetUIOnly(*this, MainMenuWidget);
}

void ARRMainMenuPlayerController::ShowUpgrades()
{
	if (UpgradesWidget)
	{
		return;
	}
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->UpgradesScreenWidgetClass.LoadSynchronous();
	URRUpgradesScreenWidget* Screen = Class && Save && Save->HasActiveSlot() ? CreateWidget<URRUpgradesScreenWidget>(this, Class) : nullptr;
	if (!Screen)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("%s: upgrades screen refused (%s)."), *GetName(), Class ? TEXT("no save slot loaded") : TEXT("class does not load"));
		return;
	}
	CloseScreen(TitleWidget);
	CloseScreen(SavesWidget);
	SetMainMenuState(/*bVisible*/ true, /*bInteractive*/ false);
	UpgradesWidget = Screen;
	UpgradesWidget->OnBack.BindUObject(this, &ARRMainMenuPlayerController::HandleUpgradesBack);
	UpgradesWidget->AddToViewport(Settings->UpgradesZOrder);
	RRInputModes::SetUIOnly(*this, UpgradesWidget);
	UE_LOG(LogRogueRigs, Log, TEXT("upgrades screen shown (%s)."), *UpgradesWidget->GetClass()->GetName());
}

void ARRMainMenuPlayerController::HandleUpgradesBack()
{
	ShowMainMenu();
	if (UWidget* Button = MainMenuWidget ? MainMenuWidget->GetWidgetFromName(TEXT("UpgradesButton")) : nullptr)
	{
		Button->SetFocus();
	}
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
	CloseScreen(TitleWidget);
	CloseScreen(SavesWidget);
	CloseScreen(UpgradesWidget);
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
