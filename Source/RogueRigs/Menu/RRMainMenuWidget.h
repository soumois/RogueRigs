// Rogue Rigs - C++ base of the main menu screen (WBP_MainMenu, task-338-01): New Run, Upgrades, Saves, Options, Exit.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRMainMenuWidget.generated.h"

class UButton;
class UWorld;

/**
 * Main menu screen (main-menu gdd). Created by ARRMainMenuGameMode for the local player. Layout (title, labels, background)
 * lives in the Blueprint subclass: its New Run button calls StartNewRun, its Exit button QuitGame; the Options button (name
 * OptionsButton) is enabled and bound here and opens the options screen. Set DesiredFocusWidget to the New Run button in the designer:
 * the widget is focusable and forwards its focus there, so Enter starts a run. The debug commands rr.Menu.NewRun and
 * rr.Menu.Exit call the same static functions (StartNewRunInWorld, QuitGameInWorld) without a widget.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRMainMenuWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * New Run button: StartNewRunInWorld (run reset, loading screen, then URRRunSettings::NewRunMapName, L_ArenaM1); the arena
	 * miner then begins level 1. A second call while the travel is pending is ignored. False when no travel was requested.
	 */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	bool StartNewRun();

	/** Exit button: quits the game (UKismetSystemLibrary::QuitGame). */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void QuitGame();

	/** Options button state: true when the options screen class loads (URROptionsWidget::IsOptionsAvailable, task-500-04). */
	UFUNCTION(BlueprintPure, Category = "Menu")
	bool IsOptionsAvailable() const;

	/** Options button: opens the options screen over this menu (URROptionsWidget::OpenOptions). False when refused. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	bool OpenOptions();

	/**
	 * Shared New Run action (widget button and rr.Menu.NewRun): URRRunTransitionSubsystem::StartNewRun on
	 * URRRunSettings::NewRunMapName (ResetRun, loading phase for level 1 with the loading screen, paint wait, OpenLevel; the arena
	 * is held until level 1 is ready, then fades in, task-379-01). False (warning logged) without a world, with an empty map
	 * name, or while a transition already runs (second press).
	 */
	static bool StartNewRunInWorld(UWorld* World);

	/** Shared Exit action (widget button and rr.Menu.Exit): quits the game through player 0's controller of World. */
	static void QuitGameInWorld(UWorld* World);

protected:
	/** Makes the widget focusable, so the UI-only input mode can focus it and forward the focus to DesiredFocusWidget; gives New Run
	 * and Exit the hover growth of ui-button-hover. */
	virtual void NativeOnInitialized() override;

	/** Optional Options button of the layout (name OptionsButton): enabled from IsOptionsAvailable, click calls OpenOptions, focused again when the options screen closes. */
	UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidgetOptional))
	TObjectPtr<UButton> OptionsButton;

	/** OptionsButton click. */
	UFUNCTION()
	void HandleOptionsClicked();

	/** Optional Upgrades button (name UpgradesButton, task-593-07): ARRMainMenuPlayerController::ShowUpgrades. */
	UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidgetOptional))
	TObjectPtr<UButton> UpgradesButton;

	/** UpgradesButton click. */
	UFUNCTION()
	void HandleUpgradesClicked();

	/** Optional Saves button (name SavesButton): ARRMainMenuPlayerController::ShowSaves. */
	UPROPERTY(BlueprintReadOnly, Category = "Menu", meta = (BindWidgetOptional))
	TObjectPtr<UButton> SavesButton;

	/** SavesButton click. */
	UFUNCTION()
	void HandleSavesClicked();

	/** True once StartNewRun requested the travel: guards against a double press. */
	bool bNewRunRequested = false;
};
