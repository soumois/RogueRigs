// Rogue Rigs - small health bar drawn over a world object (task-577, black box): a dark frame and a fill, painted natively.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRWorldHealthBarWidget.generated.h"

/**
 * Small health bar for a world object shown through a screen-space UWidgetComponent (first user: ARRBlackBox, task-577).
 * No widget tree: NativePaint draws a BackColor box over the whole allotted size, then a FillColor box inset by Border whose
 * width follows the health fraction (SetFraction). Works without any asset, so the C++ actor can create it itself.
 */
UCLASS()
class ROGUERIGS_API URRWorldHealthBarWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Health fraction shown, clamped to 0..1. */
	UFUNCTION(BlueprintCallable, Category = "World Health Bar")
	void SetFraction(float InFraction);

	UFUNCTION(BlueprintPure, Category = "World Health Bar")
	float GetFraction() const { return Fraction; }

	/** Frame colour (dark, mostly opaque). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Health Bar")
	FLinearColor BackColor = FLinearColor(0.f, 0.f, 0.f, 0.8f);

	/** Fill colour (red, as the elite bar). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Health Bar")
	FLinearColor FillColor = FLinearColor(0.85f, 0.06f, 0.04f, 1.f);

	/** Frame thickness in slate units around the fill. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "World Health Bar", meta = (ClampMin = "0"))
	float Border = 2.f;

protected:
	virtual int32 NativePaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect,
		FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;

	float Fraction = 1.f;
};
