// Rogue Rigs - Upgrades screen tile (task-593-07). See RRUpgradeTileWidget.h.

#include "Menu/RRUpgradeTileWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "UI/RRButtonHover.h"

void URRUpgradeTileWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	TileButton->OnClicked.AddUniqueDynamic(this, &URRUpgradeTileWidget::HandleClicked);
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("TileButton")});
}

void URRUpgradeTileWidget::ShowUpgrade(const FRRMetaUpgradeInfo& Info, bool bSelected)
{
	UpgradeId = Info.Id;
	Icon->SetVisibility(Info.Icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	if (Info.Icon)
	{
		Icon->SetBrushResourceObject(Info.Icon);
	}
	LevelText->SetText(Info.LevelText);
	LevelBar->SetPercent(Info.MaxLevel > 0 ? static_cast<float>(Info.Level) / static_cast<float>(Info.MaxLevel) : 0.f);
	SelectedFrame->SetVisibility(bSelected ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
}

void URRUpgradeTileWidget::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
	OnSelected.ExecuteIfBound(UpgradeId);
}

void URRUpgradeTileWidget::HandleClicked()
{
	OnConfirmed.ExecuteIfBound(UpgradeId);
}
