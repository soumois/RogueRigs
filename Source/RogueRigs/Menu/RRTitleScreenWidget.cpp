// Rogue Rigs - title screen (task-593-04). See RRTitleScreenWidget.h.

#include "Menu/RRTitleScreenWidget.h"

#include "Components/TextBlock.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRSavesScreenWidget.h"
#include "RogueRigs.h"

TWeakObjectPtr<URRTitleScreenWidget> URRTitleScreenWidget::OpenScreen;

void URRTitleScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	// Hit-testable everywhere, so a click anywhere reaches NativeOnMouseButtonDown.
	SetVisibility(ESlateVisibility::Visible);
	OpenScreen = this;
}

void URRTitleScreenWidget::NativeDestruct()
{
	if (OpenScreen.Get() == this)
	{
		OpenScreen.Reset();
	}
	Super::NativeDestruct();
}

URRTitleScreenWidget* URRTitleScreenWidget::FindOpen(const UWorld* World)
{
	URRTitleScreenWidget* Screen = OpenScreen.Get();
	return Screen && Screen->GetWorld() == World && Screen->IsInViewport() ? Screen : nullptr;
}

void URRTitleScreenWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	if (!PressKeyText)
	{
		return;
	}
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	PulseTime += InDeltaTime;
	const double Wave = 0.5 + 0.5 * FMath::Cos(2.0 * UE_DOUBLE_PI * PulseTime / FMath::Max(0.1f, Settings->TitlePulsePeriod));
	PressKeyText->SetRenderOpacity(FMath::Lerp(Settings->TitlePulseMinOpacity, 1.f, static_cast<float>(Wave)));
}

URRSavesScreenWidget* URRTitleScreenWidget::OpenSaves()
{
	if (SavesScreen && SavesScreen->IsInViewport())
	{
		SavesScreen->SetKeyboardFocus();
		return SavesScreen;
	}
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->SavesScreenWidgetClass.LoadSynchronous();
	if (!Class || !GetOwningPlayer())
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Title: saves screen refused (class %s does not load or no owning player)."), *Settings->SavesScreenWidgetClass.ToString());
		return nullptr;
	}
	SavesScreen = CreateWidget<URRSavesScreenWidget>(GetOwningPlayer(), Class);
	if (!SavesScreen)
	{
		return nullptr;
	}
	SavesScreen->SetTitleScreen(this);
	SavesScreen->AddToViewport(Settings->SavesZOrder);
	SavesScreen->SetKeyboardFocus();
	if (PressKeyText)
	{
		PressKeyText->SetVisibility(ESlateVisibility::Hidden);
	}
	UE_LOG(LogRogueRigs, Log, TEXT("Title: saves screen opened."));
	return SavesScreen;
}

void URRTitleScreenWidget::HandleSavesClosed()
{
	SavesScreen = nullptr;
	if (PressKeyText)
	{
		PressKeyText->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	SetKeyboardFocus();
	UE_LOG(LogRogueRigs, Log, TEXT("Title: back from the saves screen."));
}

FReply URRTitleScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	if (!SavesScreen)
	{
		OpenSaves();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

FReply URRTitleScreenWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (!SavesScreen)
	{
		OpenSaves();
		return FReply::Handled();
	}
	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}
