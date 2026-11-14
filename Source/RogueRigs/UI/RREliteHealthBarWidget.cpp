// Rogue Rigs - elite health bar HUD panel (parent of WBP_EliteHealthBar, task-555): shows the elite's name and health at the top of the screen while it lives.

#include "UI/RREliteHealthBarWidget.h"

#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Enemies/RREnemy.h"
#include "Objectives/RRRunFlowSubsystem.h"

void URREliteHealthBarWidget::NativeConstruct()
{
	Super::NativeConstruct();
	const URRRunFlowSubsystem* RunFlow = GetRunFlow();
	float Health = 0.f;
	float MaxHealth = 0.f;
	const bool bAlive = RunFlow && RunFlow->GetEliteHealth(Health, MaxHealth);
	Refresh(bAlive, bAlive ? RunFlow->GetEliteDisplayName() : FText::GetEmpty(), MaxHealth > 0.f ? Health / MaxHealth : 0.f);
}

void URREliteHealthBarWidget::BindToRunFlow_Implementation(URRRunFlowSubsystem* RunFlow, URRRunFlowSubsystem* PreviousRunFlow)
{
	Super::BindToRunFlow_Implementation(RunFlow, PreviousRunFlow);
	if (PreviousRunFlow)
	{
		PreviousRunFlow->OnEliteChanged.RemoveDynamic(this, &URREliteHealthBarWidget::HandleEliteChanged);
		PreviousRunFlow->OnEliteHealthChanged.RemoveDynamic(this, &URREliteHealthBarWidget::HandleEliteHealthChanged);
	}
	float Health = 0.f;
	float MaxHealth = 0.f;
	bool bAlive = false;
	if (RunFlow)
	{
		RunFlow->OnEliteChanged.AddUniqueDynamic(this, &URREliteHealthBarWidget::HandleEliteChanged);
		RunFlow->OnEliteHealthChanged.AddUniqueDynamic(this, &URREliteHealthBarWidget::HandleEliteHealthChanged);
		bAlive = RunFlow->GetEliteHealth(Health, MaxHealth);
	}
	Refresh(bAlive, bAlive ? RunFlow->GetEliteDisplayName() : FText::GetEmpty(), MaxHealth > 0.f ? Health / MaxHealth : 0.f);
}

void URREliteHealthBarWidget::HandleEliteChanged(ARREnemy* Elite, FText DisplayName)
{
	const bool bAlive = Elite != nullptr;
	const float Fraction = bAlive && Elite->GetMaxHealth() > 0.f ? Elite->GetHealth() / Elite->GetMaxHealth() : 0.f;
	Refresh(bAlive, DisplayName, Fraction);
}

void URREliteHealthBarWidget::HandleEliteHealthChanged(float Health, float MaxHealth)
{
	if (bShowingElite)
	{
		Refresh(true, EliteNameText ? EliteNameText->GetText() : FText::GetEmpty(), MaxHealth > 0.f ? Health / MaxHealth : 0.f);
	}
}

void URREliteHealthBarWidget::Refresh(bool bShow, const FText& DisplayName, float Fraction)
{
	bShowingElite = bShow;
	ShownFraction = bShow ? FMath::Clamp(Fraction, 0.f, 1.f) : 0.f;
	SetVisibility(bShow ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	if (EliteNameText && bShow)
	{
		EliteNameText->SetText(DisplayName);
	}
	if (EliteHealthBar)
	{
		EliteHealthBar->SetPercent(ShownFraction);
	}
}
