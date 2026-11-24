// Rogue Rigs - meta upgrade debug console commands (task-593-02, compiled out of shipping): rr.Meta.List, rr.Meta.Buy <Id> [count],
// rr.Meta.Refund, rr.Meta.Grant <Riftstone>.

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Debug/RRCheats.h"
#include "HAL/IConsoleManager.h"
#include "RogueRigs.h"
#include "Save/RRSaveSlotData.h"
#include "Save/RRSaveSubsystem.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"

namespace RRMetaUpgradeDebug
{
	/** rr.Meta.List: logs the balance and each upgrade (level, next cost, current => next). */
	FAutoConsoleCommand ListCommand(
		TEXT("rr.Meta.List"),
		TEXT("rr.Meta.List: logs the Riftstone balance and each meta upgrade of the loaded save slot."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(RRCheats::FindCheatWorld());
			if (!Meta)
			{
				return;
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Meta.List: balance %d, spent %d."), Meta->GetBalance(), Meta->GetSpent());
			for (const FName& Id : Meta->GetUpgradeIds())
			{
				const FRRMetaUpgradeInfo Info = Meta->GetUpgradeInfo(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Meta.List: %s %s, %s => %s, cost %d%s."), *Id.ToString(), *Info.LevelText.ToString(),
					*Info.CurrentValueText.ToString(), *Info.NextValueText.ToString(), Info.NextCost, Info.bMaxed ? TEXT(" (MAX)") : TEXT(""));
			}
		}),
		ECVF_Cheat);

	/** rr.Meta.Buy <Id> [count]: presses Upgrade count times (default 1). */
	FAutoConsoleCommand BuyCommand(
		TEXT("rr.Meta.Buy"),
		TEXT("rr.Meta.Buy <Id> [count]: buys the next level(s) of a meta upgrade (row name of MetaUpgrades.csv)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(RRCheats::FindCheatWorld());
			if (!Meta || Args.Num() < 1)
			{
				return;
			}
			const int32 Count = Args.Num() > 1 ? FMath::Max(1, FCString::Atoi(*Args[1])) : 1;
			int32 Bought = 0;
			for (int32 Index = 0; Index < Count && Meta->Buy(FName(*Args[0])); ++Index)
			{
				++Bought;
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Meta.Buy %s: %d of %d levels bought."), *Args[0], Bought, Count);
		}),
		ECVF_Cheat);

	/** rr.Meta.Refund: presses Refund All. */
	FAutoConsoleCommand RefundCommand(
		TEXT("rr.Meta.Refund"),
		TEXT("rr.Meta.Refund: Refund All (every Riftstone spent back, levels reset)."),
		FConsoleCommandDelegate::CreateLambda([]()
		{
			if (URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(RRCheats::FindCheatWorld()))
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Meta.Refund: %d Riftstone refunded."), Meta->RefundAll());
			}
		}),
		ECVF_Cheat);

	/** rr.Meta.Grant <n>: adds n Riftstone to the loaded slot balance and writes it. */
	FAutoConsoleCommand GrantCommand(
		TEXT("rr.Meta.Grant"),
		TEXT("rr.Meta.Grant <n>: adds n Riftstone to the balance of the loaded save slot."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			URRSaveSubsystem* Save = URRSaveSubsystem::Get(RRCheats::FindCheatWorld());
			URRSaveSlotData* Data = Save ? Save->GetActiveSlotData() : nullptr;
			if (!Data || Args.Num() < 1)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Meta.Grant: no save slot loaded or no amount."));
				return;
			}
			Data->RiftstoneBalance = FMath::Max(0, Data->RiftstoneBalance + FCString::Atoi(*Args[0]));
			Save->WriteActiveSlot(TEXT("rr.Meta.Grant"));
			if (URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(RRCheats::FindCheatWorld()))
			{
				Meta->OnMetaUpgradesChanged.Broadcast(Data->RiftstoneBalance);
			}
		}),
		ECVF_Cheat);
}

#endif
