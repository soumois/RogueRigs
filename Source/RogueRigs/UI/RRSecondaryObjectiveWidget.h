// Rogue Rigs - secondary objective HUD panel (parent of WBP_SecondaryObjective, task-557): counter and completion banner.

#pragma once

#include "CoreMinimal.h"
#include "UI/RRHUDPanelWidget.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "RRSecondaryObjectiveWidget.generated.h"

class UTextBlock;
class UWidget;

/**
 * Secondary objective panel (objective-variants, task-557). Binds URRSecondaryObjectiveSubsystem::OnChanged and OnCompleted of
 * its world at construct and reads the current state there. CounterText = "ARMORED CRATES 1/3" while the level has a secondary
 * objective (CounterPanel collapsed otherwise); at completion BannerText = "ARMORED CRATES COMPLETE  +3 LUCK" and BannerPanel
 * shows for BannerSeconds. Event driven, no tick. Layout, frame and colours are the Blueprint's (riveted HUD plates).
 */
UCLASS(Abstract)
class ROGUERIGS_API URRSecondaryObjectiveWidget : public URRHUDPanelWidget
{
	GENERATED_BODY()

public:
	/** Text the counter shows now (empty when none). */
	UFUNCTION(BlueprintPure, Category = "HUD|Secondary Objective")
	FText GetShownCounter() const { return ShownCounter; }

	/** True while the completion banner is shown. */
	UFUNCTION(BlueprintPure, Category = "HUD|Secondary Objective")
	bool IsBannerShown() const { return bBannerShown; }

	/** Banner text for Label and LuckReward ("ARMORED CRATES COMPLETE  +3 LUCK"). */
	static FText MakeBannerText(const FText& Label, float LuckReward);

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	UFUNCTION()
	void HandleChanged(ERRSecondaryObjectiveType Type, int32 Count, int32 Target);

	UFUNCTION()
	void HandleCompleted(ERRSecondaryObjectiveType Type, float LuckReward);

	/** Display hook after each counter change (Blueprint colour or pulse; optional). */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD|Secondary Objective")
	void OnCounterShown(int32 Count, int32 Target, bool bCompleted);

	/** Display hook when the banner shows (Blueprint animation; optional). */
	UFUNCTION(BlueprintImplementableEvent, Category = "HUD|Secondary Objective")
	void OnBannerShown();

	/** Writes the counter from the subsystem state. */
	void RefreshCounter();

	/** Hides the banner (timer). */
	void HideBanner();

	/** Counter line (optional). */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Secondary Objective", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> CounterText;

	/** Counter plate collapsed without a secondary objective (optional; else CounterText itself). */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Secondary Objective", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> CounterPanel;

	/** Completion banner line (optional). */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Secondary Objective", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> BannerText;

	/** Banner plate shown at completion (optional; else BannerText itself). */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Secondary Objective", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> BannerPanel;

	/** Seconds the banner stays on screen (4, like the horde banner). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD|Secondary Objective", meta = (ClampMin = "0.1"))
	float BannerSeconds = 4.f;

	TWeakObjectPtr<URRSecondaryObjectiveSubsystem> BoundObjective;
	FTimerHandle BannerTimer;
	FText ShownCounter;
	bool bBannerShown = false;
};
