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
	if (CardButton)
	{
		CardButton->OnClicked.AddUniqueDynamic(this, &URRSaveCardWidget::HandleChosen);
	}
	if (CreateButton)
	{
		CreateButton->OnClicked.AddUniqueDynamic(this, &URRSaveCardWidget::HandleChosen);
	}
	if (TrashButton)
	{
		TrashButton->OnPressed.AddUniqueDynamic(this, &URRSaveCardWidget::HandleTrashPressed);
		TrashButton->OnReleased.AddUniqueDynamic(this, &URRSaveCardWidget::HandleTrashReleased);
	}
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("CardButton"), TEXT("CreateButton"), TEXT("TrashButton")});
	if (SlotNumberText)
	{
		SlotNumberText->SetText(FText::AsNumber(SlotIndex));
	}
	UpdateTrashFill();
}

void URRSaveCardWidget::ShowSlot(const FRRSaveSlotSummary& Summary)
{
	bUsed = Summary.bUsed;
	UsedPanel->SetVisibility(bUsed ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	EmptyPanel->SetVisibility(bUsed ? ESlateVisibility::Collapsed : ESlateVisibility::SelfHitTestInvisible);
	LastSaveValue->SetText(Summary.LastSaveText);
	PlayTimeValue->SetText(Summary.PlayTimeText);
	RunsStartedValue->SetText(Summary.RunsStartedText);
	if (SlotNumberText)
	{
		SlotNumberText->SetText(FText::AsNumber(SlotIndex));
	}
	bTrashHeld = false;
	bTrashForced = false;
	TrashHold = 0.f;
	UpdateTrashFill();
}

UWidget* URRSaveCardWidget::GetMainButton() const
{
	return bUsed ? static_cast<UWidget*>(CardButton) : static_cast<UWidget*>(CreateButton);
}

void URRSaveCardWidget::HandleChosen()
{
	if (URRSavesScreenWidget* Screen = SavesScreen.Get())
	{
		Screen->ChooseSlot(SlotIndex);
	}
}

void URRSaveCardWidget::HandleTrashPressed()
{
	bTrashHeld = true;
	bTrashForced = false;
	TrashHold = 0.f;
	UpdateTrashFill();
}

void URRSaveCardWidget::HandleTrashReleased()
{
	// An early release empties the bar (main-menu gdd).
	bTrashHeld = false;
	TrashHold = 0.f;
	UpdateTrashFill();
}

void URRSaveCardWidget::SetTrashHoldForCapture(float Fraction)
{
	bTrashForced = true;
	bTrashHeld = false;
	TrashHold = FMath::Clamp(Fraction, 0.f, 1.f);
	UpdateTrashFill();
}

void URRSaveCardWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!bTrashHeld || bTrashForced)
	{
		return;
	}
	// A press that left the button without a release event (focus lost) stops the hold.
	if (TrashButton && !TrashButton->IsPressed())
	{
		HandleTrashReleased();
		return;
	}
	TrashHold = FMath::Min(1.f, TrashHold + InDeltaTime / FMath::Max(0.1f, GetDefault<URRMenuSettings>()->TrashHoldSeconds));
	UpdateTrashFill();
	if (TrashHold >= 1.f)
	{
		bTrashHeld = false;
		UE_LOG(LogRogueRigs, Log, TEXT("Saves: trash of slot %d held to the end, delete modal."), SlotIndex);
		if (URRSavesScreenWidget* Screen = SavesScreen.Get())
		{
			Screen->OpenDeleteModal(SlotIndex);
		}
		TrashHold = 0.f;
		UpdateTrashFill();
	}
}

void URRSaveCardWidget::UpdateTrashFill()
{
	if (TrashFill)
	{
		TrashFill->SetPercent(TrashHold);
		TrashFill->SetVisibility(TrashHold > 0.f ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
}
