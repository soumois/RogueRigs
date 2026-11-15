// Rogue Rigs - input mode switches shared by every screen that pauses or shows the cursor (cards, pause menu, end and run-lost screens).

#include "Player/RRInputModes.h"

#include "Components/Widget.h"
#include "GameFramework/PlayerController.h"

namespace RRInputModes
{
	void ShowUICursor(APlayerController& Controller, UWidget* Focus)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		if (Focus)
		{
			InputMode.SetWidgetToFocus(Focus->TakeWidget());
		}
		Controller.SetInputMode(InputMode);
		Controller.SetShowMouseCursor(true);
	}

	void SetUIOnly(APlayerController& Controller, UWidget* Focus)
	{
		FInputModeUIOnly InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		if (Focus)
		{
			InputMode.SetWidgetToFocus(Focus->TakeWidget());
		}
		Controller.SetInputMode(InputMode);
	}

	void PauseWithUICursor(APlayerController& Controller)
	{
		if (!Controller.IsPaused())
		{
			Controller.SetPause(true);
		}
		ShowUICursor(Controller);
	}

	void RestoreGameInput(APlayerController& Controller, bool bShowCursor)
	{
		FInputModeGameOnly InputMode;
		InputMode.SetConsumeCaptureMouseDown(false);
		Controller.SetInputMode(InputMode);
		Controller.SetShowMouseCursor(bShowCursor);
	}

	bool IsCursorShownByDefault(const APlayerController& Controller)
	{
		return Controller.GetClass()->GetDefaultObject<APlayerController>()->bShowMouseCursor;
	}
}
