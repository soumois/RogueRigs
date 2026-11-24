// Rogue Rigs - delete save confirmation modal (task-593-06). See RRDeleteSaveModalWidget.h.

#include "Menu/RRDeleteSaveModalWidget.h"

#include "Components/Button.h"
#include "Menu/RRSavesScreenWidget.h"
#include "RogueRigs.h"
#include "Save/RRSaveSubsystem.h"
#include "UI/RRButtonHover.h"

void URRDeleteSaveModalWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	if (DeleteButton)
	{
		DeleteButton->OnClicked.AddUniqueDynamic(this, &URRDeleteSaveModalWidget::HandleDeleteClicked);
	}
	if (CancelButton)
	{
		CancelButton->OnClicked.AddUniqueDynamic(this, &URRDeleteSaveModalWidget::HandleCancelClicked);
	}
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("DeleteButton"), TEXT("CancelButton")});
}

void URRDeleteSaveModalWidget::Setup(URRSavesScreenWidget* InScreen, int32 InSlotIndex)
{
	SavesScreen = InScreen;
	SlotIndex = InSlotIndex;
}

void URRDeleteSaveModalWidget::FocusCancel()
{
	if (CancelButton)
	{
		CancelButton->SetKeyboardFocus();
	}
}

void URRDeleteSaveModalWidget::ConfirmDelete()
{
	if (bClosed)
	{
		return;
	}
	URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	const bool bDeleted = Save && Save->DeleteSlot(SlotIndex);
	Close(bDeleted);
}

void URRDeleteSaveModalWidget::Cancel()
{
	if (!bClosed)
	{
		Close(false);
	}
}

void URRDeleteSaveModalWidget::Close(bool bDeleted)
{
	bClosed = true;
	RemoveFromParent();
	if (URRSavesScreenWidget* Screen = SavesScreen.Get())
	{
		Screen->HandleDeleteModalClosed(SlotIndex, bDeleted);
	}
}

void URRDeleteSaveModalWidget::HandleDeleteClicked()
{
	ConfirmDelete();
}

void URRDeleteSaveModalWidget::HandleCancelClicked()
{
	Cancel();
}

FReply URRDeleteSaveModalWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Gamepad_Special_Right)
	{
		Cancel();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
