// Rogue Rigs - rr.Debug.AimCursor (task-588): a fixed mouse cursor for the miner's mouse aim in -game captures.

#include "Debug/RRDebugCursorAim.h"

#if !UE_BUILD_SHIPPING

#include "HAL/IConsoleManager.h"
#include "RogueRigs.h"

namespace RRDebugCursorAim
{
	namespace
	{
		bool bActive = false;
		FVector2D Fraction = FVector2D::ZeroVector;
	}

	bool GetViewportFraction(FVector2D& OutFraction)
	{
		OutFraction = Fraction;
		return bActive;
	}

	/** rr.Debug.AimCursor <fx> <fy> | off: the miner's mouse aim reads this viewport point instead of the real cursor (ARRMiner::UpdateMouseAim). */
	FAutoConsoleCommand AimCursorCommand(
		TEXT("rr.Debug.AimCursor"),
		TEXT("rr.Debug.AimCursor <fx> <fy> | off: the player miner's mouse aim uses the cursor at the fraction (fx, fy) of the game viewport (0..1 from the top left) instead of the real cursor, until off (visual checks of the aim laser and the robot under the cursor)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			if (Args.Num() < 2)
			{
				bActive = false;
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.AimCursor: off, the real cursor aims again."));
				return;
			}
			bActive = true;
			Fraction = FVector2D(FCString::Atof(*Args[0]), FCString::Atof(*Args[1]));
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.AimCursor: mouse aim at viewport fraction (%.3f, %.3f)."), Fraction.X, Fraction.Y);
		}),
		ECVF_Cheat);
}

#endif // !UE_BUILD_SHIPPING
