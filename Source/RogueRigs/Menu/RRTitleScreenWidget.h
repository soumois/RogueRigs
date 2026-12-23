// Rogue Rigs - title screen (main-menu gdd, task-593-04, layout of 2026-12-23): menu background, game logo, pulsing "Press any key to
// continue"; any key, mouse button or gamepad button goes on to the saves screen.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRTitleScreenWidget.generated.h"

/**
 * First screen of a launch outside the editor, shown by ARRMainMenuPlayerController while no save slot is loaded. Layout in
 * WBP_Title; this class pulses PromptText (opacity between URRMenuSettings::TitlePulseMinOpacity and 1 over TitlePulsePeriod).
 */
UCLASS(Abstract)
class ROGUERIGS_API URRTitleScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Called on any key or click. */
	FSimpleDelegate OnContinue;

	/** Shows or hides the logo and the prompt; the background stays (under the blur of the saves screen). */
	void SetTextsVisible(bool bVisible);

protected:
	/** Focusable. */
	virtual void NativeOnInitialized() override;

	/** Pulse of PromptText. */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Any key: OnContinue. */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Any mouse button: OnContinue. */
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	/** Panel of the logo and the prompt. */
	UPROPERTY(BlueprintReadOnly, Category = "Title", meta = (BindWidget))
	TObjectPtr<UWidget> Texts;

	/** "Press any key to continue" (pulsed). */
	UPROPERTY(BlueprintReadOnly, Category = "Title", meta = (BindWidget))
	TObjectPtr<UWidget> PromptText;

	/** Real seconds since construction (pulse phase). */
	double PulseTime = 0.0;
};
