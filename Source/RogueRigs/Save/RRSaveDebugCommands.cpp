// Rogue Rigs - save slot debug console commands (task-593-01, compiled out of shipping): rr.Save.List, rr.Save.Create <n>,
// rr.Save.Load <n>, rr.Save.Delete <n>, rr.Save.Write.

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Debug/RRCheats.h"
#include "HAL/IConsoleManager.h"
#include "RogueRigs.h"
#include "Save/RRSaveSubsystem.h"

namespace RRSaveDebug
{
	/** Save subsystem of the cheat world's game instance (logs and returns null without one). */
	URRSaveSubsystem* FindSave(const TCHAR* Command)
	{
		URRSaveSubsystem* Save = URRSaveSubsystem::Get(RRCheats::FindCheatWorld());
		if (!Save)
		{
			UE_LOG(LogRogueRigs, Warning, TEXT("%s: no save subsystem."), Command);
		}
		return Save;
	}

	/** First argument as a slot number (0 when missing). */
	int32 SlotArg(const TArray<FString>& Args)
	{
		return Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
	}

	/** rr.Save.List: logs each slot (used or empty, card values) and the loaded slot. */
	FAutoConsoleCommand ListCommand(
		TEXT("rr.Save.List"),
		TEXT("rr.Save.List: logs the 3 save slots (Last Save, Play Time, Runs Started, Aurelite) and the loaded slot."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			if (URRSaveSubsystem* Save = FindSave(TEXT("rr.Save.List")))
			{
				for (const FRRSaveSlotSummary& Slot : Save->ListSlots())
				{
					UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.List: slot %d %s%s"), Slot.SlotIndex, Slot.bUsed ? TEXT("used") : (Slot.bUnreadable ? TEXT("unreadable") : TEXT("empty")),
						Slot.bUsed ? *FString::Printf(TEXT(": Last Save %s, Play Time %s, Runs Started %s, Aurelite %d"), *Slot.LastSaveText.ToString(),
							*Slot.PlayTimeText.ToString(), *Slot.RunsStartedText.ToString(), Slot.AureliteBalance) : TEXT(""));
				}
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.List: loaded slot %d, folder %s."), Save->GetActiveSlotIndex(), *Save->GetSaveDirectory());
			}
		}),
		ECVF_Cheat);

	/** rr.Save.Create <n>: Create Save on slot n (refused when used). */
	FAutoConsoleCommand CreateCommand(
		TEXT("rr.Save.Create"),
		TEXT("rr.Save.Create <1-3>: creates and loads a save in an empty slot."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			if (URRSaveSubsystem* Save = FindSave(TEXT("rr.Save.Create")))
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.Create %d: %s."), SlotArg(Args), Save->CreateSlot(SlotArg(Args)) ? TEXT("done") : TEXT("refused"));
			}
		}),
		ECVF_Cheat);

	/** rr.Save.Load <n>: loads slot n, creating it when empty. */
	FAutoConsoleCommand LoadCommand(
		TEXT("rr.Save.Load"),
		TEXT("rr.Save.Load <1-3>: loads a save slot (created when empty)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			if (URRSaveSubsystem* Save = FindSave(TEXT("rr.Save.Load")))
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.Load %d: %s."), SlotArg(Args), Save->LoadOrCreateSlot(SlotArg(Args)) ? TEXT("done") : TEXT("refused"));
			}
		}),
		ECVF_Cheat);

	/** rr.Save.Delete <n>: deletes slot n. */
	FAutoConsoleCommand DeleteCommand(
		TEXT("rr.Save.Delete"),
		TEXT("rr.Save.Delete <1-3>: deletes a save slot (its file is removed)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			if (URRSaveSubsystem* Save = FindSave(TEXT("rr.Save.Delete")))
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.Delete %d: %s."), SlotArg(Args), Save->DeleteSlot(SlotArg(Args)) ? TEXT("done") : TEXT("refused"));
			}
		}),
		ECVF_Cheat);

	/** rr.Save.Write: writes the loaded slot now. */
	FAutoConsoleCommand WriteCommand(
		TEXT("rr.Save.Write"),
		TEXT("rr.Save.Write: writes the loaded save slot now."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			if (URRSaveSubsystem* Save = FindSave(TEXT("rr.Save.Write")))
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Save.Write: %s."), Save->WriteActiveSlot(TEXT("rr.Save.Write")) ? TEXT("done") : TEXT("no slot loaded"));
			}
		}),
		ECVF_Cheat);
}

#endif
