// Rogue Rigs - secondary objective HUD panel (parent of WBP_SecondaryObjective, task-557): counter and completion banner.

#include "UI/RRSecondaryObjectiveWidget.h"

#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Engine/World.h"
#include "TimerManager.h"

FText URRSecondaryObjectiveWidget::MakeBannerText(const FText& Label, float LuckReward)
{
	return FText::Format(NSLOCTEXT("RRSecondaryObjective", "Banner", "{0} COMPLETE  +{1} LUCK"), Label, FText::AsNumber(LuckReward));
}

void URRSecondaryObjectiveWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (UWidget* Banner = BannerPanel ? BannerPanel.Get() : BannerText.Get())
	{
		Banner->SetVisibility(ESlateVisibility::Collapsed);
	}
	URRSecondaryObjectiveSubsystem* Objective = GetWorld() ? GetWorld()->GetSubsystem<URRSecondaryObjectiveSubsystem>() : nullptr;
	if (Objective && BoundObjective.Get() != Objective)
	{
		Objective->OnChanged.AddUniqueDynamic(this, &URRSecondaryObjectiveWidget::HandleChanged);
		Objective->OnCompleted.AddUniqueDynamic(this, &URRSecondaryObjectiveWidget::HandleCompleted);
		BoundObjective = Objective;
	}
	RefreshCounter();
}

void URRSecondaryObjectiveWidget::NativeDestruct()
{
	if (URRSecondaryObjectiveSubsystem* Objective = BoundObjective.Get())
	{
		Objective->OnChanged.RemoveDynamic(this, &URRSecondaryObjectiveWidget::HandleChanged);
		Objective->OnCompleted.RemoveDynamic(this, &URRSecondaryObjectiveWidget::HandleCompleted);
	}
	BoundObjective.Reset();
	if (const UWorld* World = GetWorld())
	{
		World->GetTimerManager().ClearTimer(BannerTimer);
	}
	Super::NativeDestruct();
}

void URRSecondaryObjectiveWidget::HandleChanged(ERRSecondaryObjectiveType Type, int32 Count, int32 Target)
{
	RefreshCounter();
}

void URRSecondaryObjectiveWidget::HandleCompleted(ERRSecondaryObjectiveType Type, float LuckReward)
{
	const URRSecondaryObjectiveSubsystem* Objective = BoundObjective.Get();
	if (BannerText)
	{
		BannerText->SetText(MakeBannerText(Objective ? Objective->GetLabel() : FText::GetEmpty(), LuckReward));
	}
	if (UWidget* Banner = BannerPanel ? BannerPanel.Get() : BannerText.Get())
	{
		Banner->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	}
	bBannerShown = true;
	OnBannerShown();
	if (UWorld* World = GetWorld())
	{
		World->GetTimerManager().SetTimer(BannerTimer, FTimerDelegate::CreateUObject(this, &URRSecondaryObjectiveWidget::HideBanner), BannerSeconds, false);
	}
}

void URRSecondaryObjectiveWidget::RefreshCounter()
{
	const URRSecondaryObjectiveSubsystem* Objective = BoundObjective.Get();
	const bool bActive = Objective && Objective->IsActive();
	ShownCounter = bActive ? Objective->GetCounterText() : FText::GetEmpty();
	if (CounterText)
	{
		CounterText->SetText(ShownCounter);
	}
	if (UWidget* Counter = CounterPanel ? CounterPanel.Get() : CounterText.Get())
	{
		Counter->SetVisibility(bActive ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}
	if (bActive)
	{
		OnCounterShown(Objective->GetCount(), Objective->GetTarget(), Objective->IsCompleted());
	}
}

void URRSecondaryObjectiveWidget::HideBanner()
{
	bBannerShown = false;
	if (UWidget* Banner = BannerPanel ? BannerPanel.Get() : BannerText.Get())
	{
		Banner->SetVisibility(ESlateVisibility::Collapsed);
	}
}
