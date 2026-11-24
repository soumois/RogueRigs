// Rogue Rigs - main menu debug console commands (task-338-01, compiled out of shipping): rr.Menu.NewRun (the New Run button) and
// rr.Menu.Exit (the Exit button). Both call the shared URRMainMenuWidget actions, so they work with or without a menu widget.

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Debug/RRCheats.h"
#include "HAL/IConsoleManager.h"
#include "Menu/RRDeleteSaveModalWidget.h"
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

	/** rr.Menu.AnyKey: presses a key on the title screen (opens the saves screen). */
	FAutoConsoleCommand AnyKeyCommand(
		TEXT("rr.Menu.AnyKey"),
		TEXT("rr.Menu.AnyKey: the title screen 'Press any key' (opens the saves screen)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			URRTitleScreenWidget* Title = URRTitleScreenWidget::FindOpen(RRCheats::FindCheatWorld());
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.AnyKey: %s."), Title && Title->OpenSaves() ? TEXT("saves screen open") : TEXT("no title screen"));
		}),
		ECVF_Cheat);

	/**
	 * rr.Menu.Saves <choose n | hold n fraction | trash n | confirm | cancel | back>: saves screen actions (card or Create Save, trash bar
	 * forced to a fraction for captures, delete modal opened as after a full hold, modal Delete save data or Cancel, Escape).
	 */
	FAutoConsoleCommand SavesCommand(
		TEXT("rr.Menu.Saves"),
		TEXT("rr.Menu.Saves <choose n | hold n fraction | trash n | confirm | cancel | back>: acts on the saves screen."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			URRSavesScreenWidget* Saves = URRSavesScreenWidget::FindOpen(RRCheats::FindCheatWorld());
			if (!Saves || Args.Num() < 1)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Menu.Saves: no saves screen open or no action."));
				return;
			}
			const FString Action = Args[0].ToLower();
			const int32 Slot = Args.Num() > 1 ? FCString::Atoi(*Args[1]) : 0;
			bool bDone = false;
			if (Action == TEXT("choose"))
			{
				bDone = Saves->ChooseSlot(Slot);
			}
			else if (Action == TEXT("hold") && Saves->GetCard(Slot))
			{
				Saves->GetCard(Slot)->SetTrashHoldForCapture(Args.Num() > 2 ? FCString::Atof(*Args[2]) : 0.5f);
				bDone = true;
			}
			else if (Action == TEXT("trash"))
			{
				bDone = Saves->OpenDeleteModal(Slot) != nullptr;
			}
			else if ((Action == TEXT("confirm") || Action == TEXT("cancel")) && Saves->GetDeleteModal())
			{
				Action == TEXT("confirm") ? Saves->GetDeleteModal()->ConfirmDelete() : Saves->GetDeleteModal()->Cancel();
				bDone = true;
			}
			else if (Action == TEXT("back"))
			{
				Saves->Back();
				bDone = true;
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
			UWorld* World = RRCheats::FindCheatWorld();
			const FString Action = Args.Num() > 0 ? Args[0].ToLower() : TEXT("open");
			if (Action == TEXT("open"))
			{
				ARRMainMenuPlayerController* Controller = Cast<ARRMainMenuPlayerController>(UGameplayStatics::GetPlayerController(World, 0));
				URRMainMenuWidget* Menu = Controller ? Controller->GetMainMenuWidget() : nullptr;
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.Upgrades open: %s."), Menu && Menu->OpenUpgrades() ? TEXT("done") : TEXT("no main menu"));
				return;
			}
			URRUpgradesScreenWidget* Screen = URRUpgradesScreenWidget::FindOpen(World);
			if (!Screen)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Menu.Upgrades: no Upgrades screen open."));
				return;
			}
			if (Action == TEXT("select") && Args.Num() > 1)
			{
				Screen->SelectUpgrade(FName(*Args[1]));
			}
			else if (Action == TEXT("buy"))
			{
				Screen->BuySelected();
			}
			else if (Action == TEXT("refund"))
			{
				Screen->RefundAll();
			}
			else if (Action == TEXT("back"))
			{
				Screen->Back();
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Menu.Upgrades %s: done."), *FString::Join(Args, TEXT(" ")));
		}),
		ECVF_Cheat);
}

#endif
