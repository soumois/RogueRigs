// Rogue Rigs - small health bar drawn over a world object (task-577, black box).

#include "UI/RRWorldHealthBarWidget.h"

#include "Rendering/DrawElements.h"
#include "Styling/CoreStyle.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(RRWorldHealthBarWidget)

void URRWorldHealthBarWidget::SetFraction(float InFraction)
{
	Fraction = FMath::Clamp(InFraction, 0.f, 1.f);
}

int32 URRWorldHealthBarWidget::NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
	FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	int32 Layer = Super::NativePaint(Args, AllottedGeometry, MyCullingRect, OutDrawElements, LayerId, InWidgetStyle, bParentEnabled);
	const FSlateBrush* White = FCoreStyle::Get().GetBrush(TEXT("GenericWhiteBox"));
	const FVector2f Size = FVector2f(AllottedGeometry.GetLocalSize());
	if (!White || Size.X <= 0.f || Size.Y <= 0.f)
	{
		return Layer;
	}
	FSlateDrawElement::MakeBox(OutDrawElements, ++Layer, AllottedGeometry.ToPaintGeometry(), White, ESlateDrawEffect::None,
		BackColor * InWidgetStyle.GetColorAndOpacityTint());
	const FVector2f Inner(FMath::Max(Size.X - 2.f * Border, 0.f), FMath::Max(Size.Y - 2.f * Border, 0.f));
	const float FillWidth = Inner.X * Fraction;
	if (FillWidth > 0.f && Inner.Y > 0.f)
	{
		FSlateDrawElement::MakeBox(OutDrawElements, ++Layer, AllottedGeometry.ToPaintGeometry(FVector2f(FillWidth, Inner.Y), FSlateLayoutTransform(FVector2f(Border, Border))),
			White, ESlateDrawEffect::None, FillColor * InWidgetStyle.GetColorAndOpacityTint());
	}
	return Layer;
}
