// Rogue Rigs - rr.Debug.UseClick (task-598): presses a click weapon of the player miner from the console, for -game captures of click weapons.

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Debug/RRCheats.h"
#include "HAL/IConsoleManager.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "Weapons/RRClickWeapon.h"

namespace RRDebugUseClick
{
	/** rr.Debug.UseClick <Slot>: one press of click slot 0 (left click) or 1 (right click), as ARRMiner::UseClickWeapon. */
	FAutoConsoleCommand UseClickCommand(
		TEXT("rr.Debug.UseClick"),
		TEXT("rr.Debug.UseClick [Slot=0]: one press of the player miner's click weapon in slot 0 (left click) or 1 (right click); pair with rr.Debug.AimCursor to fix the aimed spot (visual checks)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			ARRMiner* Miner = RRCheats::FindPlayerMiner(RRCheats::FindCheatWorld());
			if (!Miner)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.UseClick: no player miner."));
				return;
			}
			const int32 Slot = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const ARRClickWeapon* Weapon = Miner->GetClickWeapon(Slot);
			const bool bUsed = Miner->UseClickWeapon(Slot);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.UseClick %d: %s %s."), Slot, *GetNameSafe(Weapon), bUsed ? TEXT("used") : TEXT("not used"));
		}),
		ECVF_Cheat);
}

#endif // !UE_BUILD_SHIPPING
