// Rogue Rigs - input mode switches shared by every screen that pauses or shows the cursor (cards, pause menu, end and run-lost screens).

#pragma once

#include "CoreMinimal.h"

class APlayerController;
class UWidget;

/**
 * Two input setups used across the game (sys-player): UI on top of the game (clicks and keys reach the widgets, cursor shown,
 * never hidden on capture nor locked to the viewport) and back to gameplay (the project's capture mode, DefaultInput.ini:
 * CapturePermanently_IncludingInitialMouseDown). One place so every screen behaves the same.
 */
namespace RRInputModes
{
	/** UI input on top of the game with the cursor shown; keyboard focus on Focus when given. */
	ROGUERIGS_API void ShowUICursor(APlayerController& Controller, UWidget* Focus = nullptr);

	/** UI-only input (menus and loading screen: no gameplay input), mouse not locked; keyboard focus on Focus when given. Cursor unchanged. */
	ROGUERIGS_API void SetUIOnly(APlayerController& Controller, UWidget* Focus = nullptr);

	/** Pauses (when not paused yet: actors, timers and subsystems stop, the controller and UMG keep running), then ShowUICursor. */
	ROGUERIGS_API void PauseWithUICursor(APlayerController& Controller);

	/** Back to gameplay input (capture mode, the mouse-down that captures is not consumed); cursor shown when bShowCursor. */
	ROGUERIGS_API void RestoreGameInput(APlayerController& Controller, bool bShowCursor);

	/** Cursor visibility of Controller's class default (APlayerController::bShowMouseCursor of the CDO). */
	ROGUERIGS_API bool IsCursorShownByDefault(const APlayerController& Controller);
}
