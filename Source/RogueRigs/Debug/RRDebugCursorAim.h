// Rogue Rigs - rr.Debug.AimCursor (task-588): a fixed mouse cursor for the miner's mouse aim in -game captures, where the real cursor
// of a background window does not reach the game viewport. Development builds only.

#pragma once

#include "CoreMinimal.h"

namespace RRDebugCursorAim
{
#if !UE_BUILD_SHIPPING
	/** True while rr.Debug.AimCursor holds a cursor; OutFraction = its position as a fraction (0..1 from the top left) of the game viewport. */
	ROGUERIGS_API bool GetViewportFraction(FVector2D& OutFraction);
#else
	inline bool GetViewportFraction(FVector2D& OutFraction) { return false; }
#endif
}
