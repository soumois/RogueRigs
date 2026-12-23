// Rogue Rigs - title screen (task-593-04). See RRTitleScreenWidget.h.

#include "Menu/RRTitleScreenWidget.h"

#include "Menu/RRMenuSettings.h"

void URRTitleScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	// Hit-testable everywhere, so a click anywhere reaches NativeOnMouseButtonDown.
	SetVisibility(ESlateVisibility::Visible);
}

void URRTitleScreenWidget::SetTextsVisible(bool bVisible)
{
	Texts->SetVisibility(bVisible ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Collapsed);
}

void URRTitleScreenWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	PulseTime += InDeltaTime;
	const double Wave = 0.5 + 0.5 * FMath::Cos(2.0 * UE_DOUBLE_PI * PulseTime / FMath::Max(0.1f, Settings->TitlePulsePeriod));
	PromptText->SetRenderOpacity(FMath::Lerp(Settings->TitlePulseMinOpacity, 1.f, static_cast<float>(Wave)));
}

FReply URRTitleScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	// Alt + Enter, Alt + F4 and the like stay window shortcuts; a held key does not skip the screen it opened.
	if (InKeyEvent.IsAltDown() || InKeyEvent.IsRepeat())
	{
		return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
	}
	OnContinue.ExecuteIfBound();
	return FReply::Handled();
}

FReply URRTitleScreenWidget::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	OnContinue.ExecuteIfBound();
	return FReply::Handled();
}
