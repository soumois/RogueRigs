// Rogue Rigs - saves screen (task-593-05). See RRSavesScreenWidget.h.

#include "Menu/RRSavesScreenWidget.h"

#include "Menu/RRDeleteSaveModalWidget.h"
#include "Menu/RRMainMenuPlayerController.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRSaveCardWidget.h"
#include "Menu/RRTitleScreenWidget.h"
#include "RogueRigs.h"
#include "Save/RRSaveSubsystem.h"

TWeakObjectPtr<URRSavesScreenWidget> URRSavesScreenWidget::OpenScreen;

void URRSavesScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	OpenScreen = this;
	for (URRSaveCardWidget* Card : { Card1.Get(), Card2.Get(), Card3.Get() })
	{
		if (Card)
		{
			Card->SetSavesScreen(this);
		}
	}
	Refresh();
}

void URRSavesScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	if (URRSaveCardWidget* Card = GetCard(1))
	{
		if (UWidget* Button = Card->GetMainButton())
		{
			Button->SetKeyboardFocus();
		}
	}
}

void URRSavesScreenWidget::NativeDestruct()
{
	if (OpenScreen.Get() == this)
	{
		OpenScreen.Reset();
	}
	Super::NativeDestruct();
}

URRSavesScreenWidget* URRSavesScreenWidget::FindOpen(const UWorld* World)
{
	URRSavesScreenWidget* Screen = OpenScreen.Get();
	return Screen && Screen->GetWorld() == World && Screen->IsInViewport() ? Screen : nullptr;
}

void URRSavesScreenWidget::SetTitleScreen(URRTitleScreenWidget* InTitle)
{
	TitleScreen = InTitle;
}

URRSaveCardWidget* URRSavesScreenWidget::GetCard(int32 SlotIndex) const
{
	switch (SlotIndex)
	{
	case 1: return Card1;
	case 2: return Card2;
	case 3: return Card3;
	default: return nullptr;
	}
}

void URRSavesScreenWidget::Refresh()
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	for (int32 SlotIndex = 1; SlotIndex <= 3; ++SlotIndex)
	{
		if (URRSaveCardWidget* Card = GetCard(SlotIndex))
		{
			FRRSaveSlotSummary Summary;
			Summary.SlotIndex = SlotIndex;
			Card->ShowSlot(Save ? Save->GetSlotSummary(Card->GetSlotIndex()) : Summary);
		}
	}
}

bool URRSavesScreenWidget::ChooseSlot(int32 SlotIndex)
{
	URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (bChosen || DeleteModal || !Save || !Save->LoadOrCreateSlot(SlotIndex))
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Saves: slot %d refused (%s)."), SlotIndex,
			bChosen ? TEXT("already chosen") : (DeleteModal ? TEXT("delete modal open") : TEXT("no save subsystem or load failed")));
		return false;
	}
	bChosen = true;
	UE_LOG(LogRogueRigs, Log, TEXT("Saves: slot %d loaded, opening the main menu."), SlotIndex);
	ARRMainMenuPlayerController* Controller = Cast<ARRMainMenuPlayerController>(GetOwningPlayer());
	if (URRTitleScreenWidget* Title = TitleScreen.Get())
	{
		Title->RemoveFromParent();
	}
	RemoveFromParent();
	if (Controller)
	{
		Controller->ShowMainMenu();
	}
	return true;
}

URRDeleteSaveModalWidget* URRSavesScreenWidget::OpenDeleteModal(int32 SlotIndex)
{
	const URRSaveSubsystem* Save = URRSaveSubsystem::Get(this);
	if (DeleteModal || !Save || !Save->IsSlotUsed(SlotIndex))
	{
		return nullptr;
	}
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->DeleteSaveModalWidgetClass.LoadSynchronous();
	if (!Class || !GetOwningPlayer())
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Saves: delete modal refused (class %s does not load)."), *Settings->DeleteSaveModalWidgetClass.ToString());
		return nullptr;
	}
	DeleteModal = CreateWidget<URRDeleteSaveModalWidget>(GetOwningPlayer(), Class);
	DeleteModal->Setup(this, SlotIndex);
	DeleteModal->AddToViewport(Settings->DeleteModalZOrder);
	SetVisibility(ESlateVisibility::HitTestInvisible);
	DeleteModal->FocusCancel();
	UE_LOG(LogRogueRigs, Log, TEXT("Saves: delete modal opened for slot %d."), SlotIndex);
	return DeleteModal;
}

void URRSavesScreenWidget::HandleDeleteModalClosed(int32 SlotIndex, bool bDeleted)
{
	DeleteModal = nullptr;
	SetVisibility(ESlateVisibility::SelfHitTestInvisible);
	Refresh();
	if (URRSaveCardWidget* Card = GetCard(SlotIndex))
	{
		if (UWidget* Button = Card->GetMainButton())
		{
			Button->SetKeyboardFocus();
		}
	}
	UE_LOG(LogRogueRigs, Log, TEXT("Saves: delete modal of slot %d closed (%s)."), SlotIndex, bDeleted ? TEXT("deleted") : TEXT("cancelled"));
}

void URRSavesScreenWidget::Back()
{
	if (bChosen)
	{
		return;
	}
	URRTitleScreenWidget* Title = TitleScreen.Get();
	RemoveFromParent();
	if (Title)
	{
		Title->HandleSavesClosed();
	}
}

FReply URRSavesScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Gamepad_Special_Right)
	{
		if (!DeleteModal)
		{
			Back();
		}
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
