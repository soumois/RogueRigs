// Rogue Rigs - save slot card (task-593-05). See RRSaveCardWidget.h.

#include "Menu/RRSaveCardWidget.h"

#include "Components/Button.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRSavesScreenWidget.h"
#include "RogueRigs.h"
#include "UI/RRButtonHover.h"

void URRSaveCardWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SaveButton->OnClicked.AddUniqueDynamic(this, &URRSaveCardWidget::HandleChosen);
	CreateButton->OnClicked.AddUniqueDynamic(this, &URRSaveCardWidget::HandleChosen);
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("SaveButton"), TEXT("CreateButton")});
	// The bar and the label lie over the button: the whole group grows.
	URRButtonHoverSubsystem::Attach(DeleteButton, /*bBrightenPlate*/ true, DeleteGroup);
}

void URRSaveCardWidget::Setup(URRSavesScreenWidget* InScreen, int32 InSlotIndex)
{
	SavesScreen = InScreen;
	SlotIndex = InSlotIndex;
}

void URRSaveCardWidget::ShowSlot(const FRRSaveSlotSummary& Summary)
{
	HeldSeconds = 0.f;
	bHoldForced = false;
	DeleteFill->SetPercent(0.f);

	auto Show = [](UWidget* Widget, bool bShown, ESlateVisibility Shown = ESlateVisibility::Visible)
	{
		Widget->SetVisibility(bShown ? Shown : ESlateVisibility::Collapsed);
	};
	const bool bHasFile = Summary.bUsed || Summary.bUnreadable;
	Show(SaveButton, Summary.bUsed);
	Show(CreateButton, !bHasFile);
	Show(DeleteGroup, bHasFile, ESlateVisibility::SelfHitTestInvisible);
	Show(UnreadableText, Summary.bUnreadable, ESlateVisibility::HitTestInvisible);

	const int64 Seconds = static_cast<int64>(Summary.PlayTimeSeconds);
	NumberText->SetText(FText::AsNumber(SlotIndex));
	PlayTimeValue->SetText(FText::FromString(FString::Printf(TEXT("%lld:%02lld:%02lld"), Seconds / 3600, Seconds / 60 % 60, Seconds % 60)));
	RunsValue->SetText(Summary.RunsStartedText);
	LastSavedDate->SetText(FText::FromString(Summary.LastSaveAt.ToFormattedString(TEXT("%d %b %Y"))));
	LastSavedTime->SetText(FText::FromString(Summary.LastSaveAt.ToFormattedString(TEXT("%H:%M"))));
}

UButton* URRSaveCardWidget::GetMainButton() const
{
	return SaveButton->IsVisible() ? SaveButton : (CreateButton->IsVisible() ? CreateButton : DeleteButton);
}

UButton* URRSaveCardWidget::GetDeleteButton() const
{
	return DeleteGroup->IsVisible() ? DeleteButton : nullptr;
}

void URRSaveCardWidget::HandleChosen()
{
	if (URRSavesScreenWidget* Screen = SavesScreen.Get())
	{
		Screen->ChooseSlot(SlotIndex);
	}
}

void URRSaveCardWidget::SetDeleteHoldForCapture(float Fraction)
{
	bHoldForced = true;
	DeleteFill->SetPercent(FMath::Clamp(Fraction, 0.f, 1.f));
}

void URRSaveCardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!DeleteButton->IsPressed())
	{
		// An early release empties the bar (main-menu gdd).
		HeldSeconds = 0.f;
	}
	else if (HeldSeconds >= 0.f)
	{
		HeldSeconds += InDeltaTime;
		bHoldForced = false;
	}
	if (bHoldForced)
	{
		return;
	}
	const float HoldSeconds = FMath::Max(0.1f, GetDefault<URRMenuSettings>()->TrashHoldSeconds);
	DeleteFill->SetPercent(FMath::Clamp(HeldSeconds / HoldSeconds, 0.f, 1.f));
	if (HeldSeconds >= HoldSeconds)
	{
		HeldSeconds = -1.f;
		UE_LOG(LogRogueRigs, Log, TEXT("Saves: delete button of slot %d held to the end."), SlotIndex);
		if (URRSavesScreenWidget* Screen = SavesScreen.Get())
		{
			Screen->AskDelete(SlotIndex);
		}
	}
}
