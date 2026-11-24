// Rogue Rigs - Upgrades screen tile (task-593-07). See RRUpgradeTileWidget.h.

#include "Menu/RRUpgradeTileWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Engine/Texture2D.h"
#include "Menu/RRUpgradesScreenWidget.h"
#include "UI/RRButtonHover.h"

void URRUpgradeTileWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (TileButton)
	{
		TileButton->OnClicked.AddUniqueDynamic(this, &URRUpgradeTileWidget::HandleClicked);
	}
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("TileButton")}, /*bBrightenPlate*/ false);
	SetSelected(false);
}

void URRUpgradeTileWidget::ShowUpgrade(URRUpgradesScreenWidget* InScreen, const FRRMetaUpgradeInfo& Info)
{
	Screen = InScreen;
	UpgradeId = Info.Id;
	if (IconImage)
	{
		IconImage->SetBrushFromTexture(Info.Icon, /*bMatchSize*/ false);
		IconImage->SetVisibility(Info.Icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
	if (NameText)
	{
		NameText->SetText(Info.DisplayName);
	}
	LevelText->SetText(Info.LevelText);
	if (MaxedFrame)
	{
		MaxedFrame->SetVisibility(Info.bMaxed ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
}

void URRUpgradeTileWidget::SetSelected(bool bSelected)
{
	if (SelectedFrame)
	{
		SelectedFrame->SetVisibility(bSelected ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
}

void URRUpgradeTileWidget::HandleClicked()
{
	if (URRUpgradesScreenWidget* Owner = Screen.Get())
	{
		Owner->SelectUpgrade(UpgradeId);
	}
}
