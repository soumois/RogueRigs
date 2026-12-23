// Rogue Rigs - player controller of the main menu map (task-338-01): mouse cursor shown, UI-only input focused on the menu;
// New Run loading screen over the menu (task-379-01).

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RRMainMenuPlayerController.generated.h"

class URRLoadingScreenWidget;
class URRMainMenuWidget;
class URRRunTransitionSubsystem;
class URRSavesScreenWidget;
class URRTitleScreenWidget;
class URRUpgradesScreenWidget;

/**
 * Controller of the main menu (main-menu gdd): shows the mouse cursor and, for the local player, asks ARRMainMenuGameMode to
 * create the menu widget at BeginPlay, then sets a UI-only input mode focused on it (the widget forwards the focus to its
 * DesiredFocusWidget, the New Run button, so Enter starts a run). No gameplay input. On
 * URRRunTransitionSubsystem::OnLoadingStarted (New Run, task-379-01) it shows the game mode's loading screen above the menu and
 * the menu stops taking input; the widget lives until the travel destroys the menu world.
 * Screens over the menu (main-menu gdd): the title while no save slot is loaded, the saves screen over the title or the menu, the
 * upgrades screen over the menu. Closing one gives the focus back to the screen under it.
 */
UCLASS()
class ROGUERIGS_API ARRMainMenuPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	/** Shows the mouse cursor and enables click events. */
	ARRMainMenuPlayerController();

	/** Loading screen shown after New Run (null before, or without ARRMainMenuGameMode::LoadingScreenWidgetClass). */
	UFUNCTION(BlueprintPure, Category = "Menu")
	URRLoadingScreenWidget* GetLoadingScreenWidget() const { return LoadingScreenWidget; }

	/** Closes every screen over the main menu, creates its widget (once) and focuses it. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowMainMenu();

	/** Title screen ("Press any key to continue"); the menu when its class does not load. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowTitle();

	/** Saves screen over the title (no slot loaded yet) or over the menu. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowSaves();

	/** Upgrades screen over the menu; refused (logged) without a loaded slot. */
	UFUNCTION(BlueprintCallable, Category = "Menu")
	void ShowUpgrades();

	/** Title screen while shown (null otherwise). */
	URRTitleScreenWidget* GetTitleScreen() const { return TitleWidget; }

	/** Saves screen while shown (null otherwise). */
	URRSavesScreenWidget* GetSavesScreen() const { return SavesWidget; }

	/** Upgrades screen while shown (null otherwise). */
	URRUpgradesScreenWidget* GetUpgradesScreen() const { return UpgradesWidget; }

	/** Main menu widget (null before ShowMainMenu). */
	URRMainMenuWidget* GetMainMenuWidget() const { return MainMenuWidget; }

protected:
	/** Local player only: creates the menu widget through the game mode, sets the UI-only input mode, binds the loading start. */
	virtual void BeginPlay() override;

	/** Unbinds the transition subsystem. */
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/** OnLoadingStarted callback (New Run): loading screen over the menu, menu input off. */
	UFUNCTION()
	void HandleLoadingStarted(int32 LevelIndex, const FString& LayoutName);

	/** Back on the saves screen: the menu with a loaded slot, else the title. */
	void HandleSavesBack();

	/** Back on the upgrades screen: the menu, focus on its Upgrades button. */
	void HandleUpgradesBack();

	/** Removes Screen from the viewport and forgets it. */
	template <typename T>
	static void CloseScreen(TObjectPtr<T>& Screen);

	/** Menu drawn (under the blur of a screen) or hidden, never clickable while a screen is over it. */
	void SetMainMenuState(bool bVisible, bool bInteractive);

	/** Title screen while shown. */
	UPROPERTY(Transient)
	TObjectPtr<URRTitleScreenWidget> TitleWidget;

	/** Saves screen while shown. */
	UPROPERTY(Transient)
	TObjectPtr<URRSavesScreenWidget> SavesWidget;

	/** Upgrades screen while shown. */
	UPROPERTY(Transient)
	TObjectPtr<URRUpgradesScreenWidget> UpgradesWidget;

	/** Menu widget created by the first ShowMainMenu. */
	UPROPERTY(Transient)
	TObjectPtr<URRMainMenuWidget> MainMenuWidget;

	/** Loading screen created on OnLoadingStarted. */
	UPROPERTY(Transient)
	TObjectPtr<URRLoadingScreenWidget> LoadingScreenWidget;

	/** Transition subsystem bound at BeginPlay. */
	TWeakObjectPtr<URRRunTransitionSubsystem> BoundTransition;
};
