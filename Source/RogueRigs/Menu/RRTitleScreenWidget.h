// Rogue Rigs - title screen (main-menu gdd, task-593-04): menu background, "ROGUE RIGS", pulsing "Press any key to continue";
// any key, mouse button or gamepad button opens the saves screen.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRTitleScreenWidget.generated.h"

class UTextBlock;
class URRSavesScreenWidget;

/**
 * First screen of a launch outside the editor, created by ARRMainMenuPlayerController when no save slot is loaded. Layout in
 * WBP_Title; this class pulses PressKeyText (opacity between URRMenuSettings::TitlePulseMinOpacity and 1 over TitlePulsePeriod)
 * and opens the saves screen over itself on any key down or mouse button down while it has the focus. The saves screen's
 * Escape gives the focus back here.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRTitleScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Opens the saves screen over this title (once; a second call focuses it). Returns it, or null when its class does not load. */
	UFUNCTION(BlueprintCallable, Category = "Title")
	URRSavesScreenWidget* OpenSaves();

	/** Called by the saves screen when it closes on Escape: the title takes the focus again. */
	void HandleSavesClosed();

	/** The open title screen of World, if any (debug commands). */
	static URRTitleScreenWidget* FindOpen(const UWorld* World);

	/** The saves screen opened from here (null when closed). */
	URRSavesScreenWidget* GetSavesScreen() const { return SavesScreen; }

protected:
	/** Focusable, records the open screen. */
	virtual void NativeOnInitialized() override;

	/** Forgets the open screen. */
	virtual void NativeDestruct() override;

	/** Pulse of PressKeyText. */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/** Any key: OpenSaves. */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Any mouse button: OpenSaves. */
	virtual FReply NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent) override;

	/** "Press any key to continue" (pulsed). */
	UPROPERTY(BlueprintReadOnly, Category = "Title", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> PressKeyText;

	/** Saves screen opened from here. */
	UPROPERTY(Transient)
	TObjectPtr<URRSavesScreenWidget> SavesScreen;

	/** Real seconds since construction (pulse phase). */
	double PulseTime = 0.0;

	/** The open title screen (one local player). */
	static TWeakObjectPtr<URRTitleScreenWidget> OpenScreen;
};
