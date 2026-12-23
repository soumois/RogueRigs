// Rogue Rigs - saves screen (task-593-05). See RRSavesScreenWidget.h.

#include "Menu/RRSavesScreenWidget.h"

#include "Components/Button.h"
#include "Components/PanelWidget.h"
#include "Components/TextBlock.h"
#include "Framework/Application/SlateApplication.h"
#include "InputCoreTypes.h"
#include "Menu/RRSaveCardWidget.h"
#include "RogueRigs.h"
#include "Save/RRSaveSubsystem.h"
#include "UI/RRButtonHover.h"

void URRSavesScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	for (UWidget* Child : SlotsRow->GetAllChildren())
	{
		if (URRSaveCardWidget* Card = Cast<URRSaveCardWidget>(Child))
		{
			Card->Setup(this, Cards.Add(Card) + 1);
		}
	}
	BackButton->OnClicked.AddUniqueDynamic(this, &URRSavesScreenWidget::HandleBackClicked);
	ConfirmDeleteButton->OnClicked.AddUniqueDynamic(this, &URRSavesScreenWidget::HandleDeleteConfirmed);
	ConfirmCancelButton->OnClicked.AddUniqueDynamic(this, &URRSavesScreenWidget::HandleDeleteCancelled);
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("BackButton"), TEXT("ConfirmDeleteButton"), TEXT("ConfirmCancelButton")});
	ConfirmDialog->SetVisibility(ESlateVisibility::Collapsed);
	Refresh();
}

void URRSavesScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetNavigation();
}

URRSaveCardWidget* URRSavesScreenWidget::GetCard(int32 SlotIndex) const
{
	return Cards.IsValidIndex(SlotIndex - 1) ? Cards[SlotIndex - 1].Get() : nullptr;
}

void URRSavesScreenWidget::Refresh()
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	for (URRSaveCardWidget* Card : Cards)
	{
		Card->ShowSlot(Save ? Save->GetSlotSummary(Card->GetSlotIndex()) : FRRSaveSlotSummary());
	}
	SetNavigation();
}

void URRSavesScreenWidget::SetNavigation()
{
	for (int32 Index = 0; Index < Cards.Num(); ++Index)
	{
		UButton* Main = Cards[Index]->GetMainButton();
		UButton* Delete = Cards[Index]->GetDeleteButton();
		UButton* Left = Cards[FMath::Max(Index - 1, 0)]->GetMainButton();
		UButton* Right = Cards[FMath::Min(Index + 1, Cards.Num() - 1)]->GetMainButton();
		for (UButton* Button : { Main, Delete })
		{
			if (Button)
			{
				Button->SetNavigationRuleExplicit(EUINavigation::Left, Left);
				Button->SetNavigationRuleExplicit(EUINavigation::Right, Right);
				Button->SetNavigationRuleExplicit(EUINavigation::Up, Main);
				Button->SetNavigationRuleExplicit(EUINavigation::Down, Button == Main && Delete && Delete != Main ? Delete : BackButton.Get());
			}
		}
	}
	if (!Cards.IsEmpty())
	{
		BackButton->SetNavigationRuleExplicit(EUINavigation::Up, Cards[Cards.Num() / 2]->GetMainButton());
	}
	for (const EUINavigation Direction : { EUINavigation::Up, EUINavigation::Down, EUINavigation::Left, EUINavigation::Right })
	{
		ConfirmDeleteButton->SetNavigationRuleExplicit(Direction, Direction == EUINavigation::Right ? ConfirmCancelButton : ConfirmDeleteButton);
		ConfirmCancelButton->SetNavigationRuleExplicit(Direction, Direction == EUINavigation::Left ? ConfirmDeleteButton : ConfirmCancelButton);
	}
}

FReply URRSavesScreenWidget::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (PendingDelete != 0)
	{
		ConfirmCancelButton->SetFocus();
	}
	else if (const URRSaveCardWidget* Card = GetCard(Save ? FMath::Max(Save->GetActiveSlotIndex(), 1) : 1))
	{
		Card->GetMainButton()->SetFocus();
	}
	return FReply::Handled();
}

FReply URRSavesScreenWidget::NativeOnPreviewKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (InKeyEvent.IsRepeat() && FSlateApplication::Get().GetNavigationActionFromKey(InKeyEvent) == EUINavigationAction::Accept)
	{
		return FReply::Handled();
	}
	return Super::NativeOnPreviewKeyDown(InGeometry, InKeyEvent);
}

FReply URRSavesScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Gamepad_Special_Right)
	{
		if (!CancelDelete())
		{
			OnBack.ExecuteIfBound();
		}
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

bool URRSavesScreenWidget::ChooseSlot(int32 SlotIndex)
{
	URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (PendingDelete != 0 || !Save)
	{
		return false;
	}
	if (!Save->LoadOrCreateSlot(SlotIndex))
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Saves: slot %d refused."), SlotIndex);
		Refresh();
		return false;
	}
	UE_LOG(LogRogueRigs, Log, TEXT("Saves: slot %d loaded, opening the main menu."), SlotIndex);
	OnSaveSelected.ExecuteIfBound();
	return true;
}

bool URRSavesScreenWidget::AskDelete(int32 SlotIndex)
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (PendingDelete != 0 || !GetCard(SlotIndex) || !Save || !Save->IsSlotUsed(SlotIndex))
	{
		return false;
	}
	PendingDelete = SlotIndex;
	ConfirmQuestion->SetText(FText::FromString(FString::Printf(TEXT("Delete save %d?"), SlotIndex)));
	SlotsRow->SetIsEnabled(false);
	BackButton->SetIsEnabled(false);
	ConfirmDialog->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	ConfirmCancelButton->SetFocus();
	UE_LOG(LogRogueRigs, Log, TEXT("Saves: delete confirmation of slot %d."), SlotIndex);
	return true;
}

void URRSavesScreenWidget::CloseDialog()
{
	const URRSaveCardWidget* Card = GetCard(PendingDelete);
	PendingDelete = 0;
	ConfirmDialog->SetVisibility(ESlateVisibility::Collapsed);
	SlotsRow->SetIsEnabled(true);
	BackButton->SetIsEnabled(true);
	if (Card)
	{
		Card->GetMainButton()->SetFocus();
	}
}

bool URRSavesScreenWidget::ConfirmDelete()
{
	URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (PendingDelete == 0 || !Save)
	{
		return false;
	}
	Save->DeleteSlot(PendingDelete);
	Refresh();
	CloseDialog();
	return true;
}

bool URRSavesScreenWidget::CancelDelete()
{
	if (PendingDelete == 0)
	{
		return false;
	}
	CloseDialog();
	return true;
}

void URRSavesScreenWidget::HandleDeleteConfirmed()
{
	ConfirmDelete();
}

void URRSavesScreenWidget::HandleDeleteCancelled()
{
	CancelDelete();
}

void URRSavesScreenWidget::HandleBackClicked()
{
	OnBack.ExecuteIfBound();
}
