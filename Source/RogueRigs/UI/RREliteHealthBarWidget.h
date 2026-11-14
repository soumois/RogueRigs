// Rogue Rigs - elite health bar HUD panel (parent of WBP_EliteHealthBar, task-555): shows the elite's name and health at the top of the screen while it lives.

#pragma once

#include "CoreMinimal.h"
#include "UI/RRHUDPanelWidget.h"
#include "RREliteHealthBarWidget.generated.h"

class ARREnemy;
class UProgressBar;
class UTextBlock;
class UWidget;

/**
 * Elite health bar panel (objective-variants, task-555). Binds URRRunFlowSubsystem::OnEliteChanged and OnEliteHealthChanged in
 * BindToRunFlow (native implementation: the Blueprint subclass must not override BindToRunFlow) and reads the current elite there.
 * While an elite lives the panel is shown (SelfHitTestInvisible), EliteNameText = its kind name (ELITE HEAVY), EliteHealthBar
 * percent = Health / MaxHealth; when none lives (before its arrival, after its death, console levels) the panel is collapsed.
 * Event driven, no tick. Layout, colours and the riveted frame are the Blueprint's.
 */
UCLASS(Abstract)
class ROGUERIGS_API URREliteHealthBarWidget : public URRHUDPanelWidget
{
	GENERATED_BODY()

public:
	/** Fraction (0..1) the bar shows now (0 when no elite). */
	UFUNCTION(BlueprintPure, Category = "HUD|Elite")
	float GetShownFraction() const { return ShownFraction; }

	/** True while the panel shows a living elite. */
	UFUNCTION(BlueprintPure, Category = "HUD|Elite")
	bool IsShowingElite() const { return bShowingElite; }

protected:
	/** Collapses the panel until an elite arrives (unless the run flow already has one). */
	virtual void NativeConstruct() override;

	/** Unbinds PreviousRunFlow, binds RunFlow's elite events and shows its current elite (or hides). */
	virtual void BindToRunFlow_Implementation(URRRunFlowSubsystem* RunFlow, URRRunFlowSubsystem* PreviousRunFlow) override;

	/** OnEliteChanged handler: shows the panel with the name (Elite set) or hides it (null). */
	UFUNCTION()
	void HandleEliteChanged(ARREnemy* Elite, FText DisplayName);

	/** OnEliteHealthChanged handler: bar percent = Health / MaxHealth. */
	UFUNCTION()
	void HandleEliteHealthChanged(float Health, float MaxHealth);

	/** Writes visibility, name and percent. */
	void Refresh(bool bShow, const FText& DisplayName, float Fraction);

	/** Health bar (optional): percent = health fraction; fill colour set in the Blueprint (red). */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Elite", meta = (BindWidgetOptional))
	TObjectPtr<UProgressBar> EliteHealthBar;

	/** Name of the elite kind (optional): ELITE HEAVY. */
	UPROPERTY(BlueprintReadOnly, Category = "HUD|Elite", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> EliteNameText;

	/** Fraction shown. */
	float ShownFraction = 0.f;

	/** True while an elite is shown. */
	bool bShowingElite = false;
};
