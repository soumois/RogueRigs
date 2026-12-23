// Rogue Rigs - main menu debug console commands (task-338-01, compiled out of shipping): rr.Menu.NewRun (the New Run button) and
// rr.Menu.Exit (the Exit button). Both call the shared URRMainMenuWidget actions, so they work with or without a menu widget.

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Debug/RRCheats.h"
#include "HAL/IConsoleManager.h"
#include "Menu/RRMainMenuPlayerController.h"
#include "Menu/RRMainMenuWidget.h"
#include "Menu/RRSaveCardWidget.h"
#include "Menu/RRSavesScreenWidget.h"
#include "Menu/RRTitleScreenWidget.h"
#include "Menu/RRUpgradesScreenWidget.h"
#include "Kismet/GameplayStatics.h"
#include "RogueRigs.h"

namespace RRMainMenuDebug
{
	/** rr.Menu.NewRun: the main menu New Run button (run reset, URRRunSettings::NewRunMapName opened at level 1). */
	FAutoConsoleCommand NewRunCommand(
		TEXT("rr.Menu.NewRun"),
		TEXT("rr.Menu.NewRun: presses the main menu New Run button (run reset, the arena map opens at level 1)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			const bool bAccepted = URRMainMenuWidget::StartNewRunInWorld(RRCheats::FindCheatWorld());
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.NewRun: %s."), bAccepted ? TEXT("accepted") : TEXT("refused"));
		}),
		ECVF_Cheat);

	/** rr.Menu.Exit: the main menu Exit button (quits the game). */
	FAutoConsoleCommand ExitCommand(
		TEXT("rr.Menu.Exit"),
		TEXT("rr.Menu.Exit: presses the main menu Exit button (quits the game)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.Exit: quitting."));
			URRMainMenuWidget::QuitGameInWorld(RRCheats::FindCheatWorld());
		}),
		ECVF_Cheat);

	/** Menu controller of the cheat world (logs and returns null outside the menu map). */
	ARRMainMenuPlayerController* FindController(const TCHAR* Command)
	{
		ARRMainMenuPlayerController* Controller = Cast<ARRMainMenuPlayerController>(UGameplayStatics::GetPlayerController(RRCheats::FindCheatWorld(), 0));
		if (!Controller)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("%s: not in the main menu map."), Command);
		}
		return Controller;
	}

	/** rr.Menu.AnyKey: presses a key on the title screen (opens the saves screen). */
	FAutoConsoleCommand AnyKeyCommand(
		TEXT("rr.Menu.AnyKey"),
		TEXT("rr.Menu.AnyKey: the title screen 'Press any key' (opens the saves screen)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			ARRMainMenuPlayerController* Controller = FindController(TEXT("rr.Menu.AnyKey"));
			const bool bTitle = Controller && Controller->GetTitleScreen();
			if (bTitle)
			{
				Controller->GetTitleScreen()->OnContinue.ExecuteIfBound();
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.AnyKey: %s."), bTitle && Controller->GetSavesScreen() ? TEXT("saves screen open") : TEXT("no title screen"));
		}),
		ECVF_Cheat);

	/**
	 * rr.Menu.Saves <open | choose n | hold n fraction | delete n | confirm | cancel | back>: saves screen actions (menu button, card or
	 * Create Save, delete bar forced to a fraction for captures, confirmation opened as after a full hold, its two buttons, Back).
	 */
	FAutoConsoleCommand SavesCommand(
		TEXT("rr.Menu.Saves"),
		TEXT("rr.Menu.Saves <open | choose n | hold n fraction | delete n | confirm | cancel | back>: acts on the saves screen."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			ARRMainMenuPlayerController* Controller = FindController(TEXT("rr.Menu.Saves"));
			if (!Controller)
			{
				return;
			}
			const FString Action = Args.Num() > 0 ? Args[0].ToLower() : TEXT("open");
			const int32 Slot = Args.Num() > 1 ? FCString::Atoi(*Args[1]) : 0;
			if (Action == TEXT("open"))
			{
				Controller->ShowSaves();
			}
			URRSavesScreenWidget* Saves = Controller->GetSavesScreen();
			bool bDone = Saves && Action == TEXT("open");
			if (Saves && Action == TEXT("choose"))
			{
				bDone = Saves->ChooseSlot(Slot);
			}
			else if (Saves && Action == TEXT("hold") && Saves->GetCard(Slot))
			{
				Saves->GetCard(Slot)->SetDeleteHoldForCapture(Args.Num() > 2 ? FCString::Atof(*Args[2]) : 0.5f);
				bDone = true;
			}
			else if (Saves && Action == TEXT("delete"))
			{
				bDone = Saves->AskDelete(Slot);
			}
			else if (Saves && Action == TEXT("confirm"))
			{
				bDone = Saves->ConfirmDelete();
			}
			else if (Saves && Action == TEXT("cancel"))
			{
				bDone = Saves->CancelDelete();
			}
			else if (Saves && Action == TEXT("back"))
			{
				bDone = Saves->OnBack.ExecuteIfBound();
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.Saves %s: %s."), *FString::Join(Args, TEXT(" ")), bDone ? TEXT("done") : TEXT("refused"));
		}),
		ECVF_Cheat);

	/** rr.Menu.Upgrades <open | select Id | buy | refund | back>: Upgrades screen actions. */
	FAutoConsoleCommand UpgradesCommand(
		TEXT("rr.Menu.Upgrades"),
		TEXT("rr.Menu.Upgrades <open | select Id | buy | refund | back>: acts on the main menu Upgrades screen."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			ARRMainMenuPlayerController* Controller = FindController(TEXT("rr.Menu.Upgrades"));
			if (!Controller)
			{
				return;
			}
			const FString Action = Args.Num() > 0 ? Args[0].ToLower() : TEXT("open");
			if (Action == TEXT("open"))
			{
				Controller->ShowUpgrades();
			}
			URRUpgradesScreenWidget* Screen = Controller->GetUpgradesScreen();
			bool bDone = Screen != nullptr;
			if (Screen && Action == TEXT("select") && Args.Num() > 1)
			{
				Screen->SelectUpgrade(FName(*Args[1]));
			}
			else if (Screen && Action == TEXT("buy"))
			{
				bDone = Screen->BuySelected();
			}
			else if (Screen && Action == TEXT("refund"))
			{
				bDone = Screen->RefundAll() > 0;
			}
			else if (Screen && Action == TEXT("back"))
			{
				bDone = Screen->OnBack.ExecuteIfBound();
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.Upgrades %s: %s."), *FString::Join(Args, TEXT(" ")), bDone ? TEXT("done") : TEXT("refused"));
		}),
		ECVF_Cheat);
}

#endif
