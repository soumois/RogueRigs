// Rogue Rigs - C++ base of the end-of-level stats screen (WBP_Intermission, task-206-04, task-317-01): level recap and the Next
// level button.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Run/RRRunTransitionSubsystem.h"
#include "UI/RRScreenEntrance.h"
#include "RRIntermissionWidget.generated.h"

class UTextBlock;

/**
 * End-of-level stats screen (intermission gdd, task-317-01). Created by ARRPlayerController (IntermissionWidgetClass) on
 * URRRunTransitionSubsystem::OnIntermissionStarted, game paused, and removed on OnShopScreenStarted, OnRunWonScreenStarted or
 * OnLoadingStarted. Layout and text live in the Blueprint subclass: implement OnRecapShown (recap: ore, kills per robot type,
 * damage per weapon, bRunWon); the Next level button calls NextLevel (levels 1-3: the cards shop screen, URRShopScreenWidget;
 * last level: the run won end screen). The shop lives on URRShopScreenWidget. No gameplay logic here.
 * Appearance (task-547, intermission gdd): the shared entrance of the death screen (URRScreenEntrance), started right after
 * OnRecapShown on the parts named in EntranceParts; a key or click skips it; ContinueButton cannot be pressed before its end state.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRIntermissionWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	URRIntermissionWidget(const FObjectInitializer& ObjectInitializer);

	/** Stores Recap and calls OnRecapShown (the controller calls it right after AddToViewport). */
	void ShowRecap(const FRRIntermissionRecap& InRecap);

	/** Next level button: URRRunTransitionSubsystem::NextLevel (shop screen, or the run won end screen). False outside the stats phase. */
	UFUNCTION(BlueprintCallable, Category = "Run|Transition")
	bool NextLevel();

	/** Legacy button (task-316 single screen): NextLevel on the stats phase, else URRRunTransitionSubsystem::Continue. */
	UFUNCTION(BlueprintCallable, Category = "Run|Transition")
	bool Continue();

	/** Recap given to ShowRecap (also readable at Construct: the subsystem's recap until ShowRecap runs). */
	UFUNCTION(BlueprintPure, Category = "Run|Transition")
	FRRIntermissionRecap GetRecap() const;

protected:
	/** Gives ContinueButton the mouse hover of ui-button-hover (task-485-04). */
	virtual void NativeOnInitialized() override;

	/** Puts the entrance parts back to their rest state. */
	virtual void NativeDestruct() override;

	/** Advances the entrance (real time, also while paused). */
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime) override;

	/**
	 * Fill the recap texts: finished level, ore secured this level, run total, level count, KillsByRobotType (DisplayName, Count),
	 * DamageByWeapon (DisplayName, Damage), bRunWon. Implement in Blueprint.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Run|Transition")
	void OnRecapShown(const FRRIntermissionRecap& InRecap);

	/** Optional Aurelite figure of OreRow (name AureliteValue): the run's total; once won the credited amount, "48 (+8)". */
	UPROPERTY(BlueprintReadOnly, Category = "Run|Transition", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> AureliteValue;

	/** Recap given to ShowRecap. */
	UPROPERTY(Transient)
	FRRIntermissionRecap Recap;

	/** True once ShowRecap ran. */
	bool bHasRecap = false;

	/** Widgets the shared entrance drives (title group, frame and its content, ContinueButton). */
	UPROPERTY(EditDefaultsOnly, Category = "Run|Transition")
	FRRScreenEntranceParts EntranceParts;

	/** The shared entrance effect of this screen. */
	UPROPERTY(Transient)
	TObjectPtr<URRScreenEntrance> Entrance;
};
