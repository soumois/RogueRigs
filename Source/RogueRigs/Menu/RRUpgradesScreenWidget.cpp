// Rogue Rigs - Upgrades screen (task-593-07). See RRUpgradesScreenWidget.h.

#include "Menu/RRUpgradesScreenWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Engine/Texture2D.h"
#include "InputCoreTypes.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRUpgradeTileWidget.h"
#include "RogueRigs.h"
#include "UI/RRButtonHover.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"

void URRUpgradesScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetNavigation();
}

void URRUpgradesScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	BuyButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleBuyClicked);
	RefundButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleRefundClicked);
	BackButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleBackClicked);
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("BuyButton"), TEXT("RefundButton"), TEXT("BackButton")});
	BuildTiles();
	if (!Tiles.IsEmpty())
	{
		SelectUpgrade(Tiles[0]->GetUpgradeId());
	}
}

void URRUpgradesScreenWidget::BuildTiles()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	UClass* TileClass = GetDefault<URRMenuSettings>()->UpgradeTileWidgetClass.LoadSynchronous();
	TileGrid->ClearChildren();
	if (!TileClass || !Meta)
	{
		UE_LOG(LogRogueRigs, Error, TEXT("Upgrades: no tiles (%s)."), !TileClass ? TEXT("tile class does not load") : TEXT("no meta upgrade subsystem"));
		return;
	}
	Meta->OnMetaUpgradesChanged.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleMetaUpgradesChanged);
	const int32 Columns = GetColumns();
	for (const FName& Id : Meta->GetUpgradeIds())
	{
		URRUpgradeTileWidget* Tile = CreateWidget<URRUpgradeTileWidget>(this, TileClass);
		if (!Tile)
		{
			continue;
		}
		Tile->ShowUpgrade(Meta->GetUpgradeInfo(Id), /*bSelected*/ false);
		Tile->OnSelected.BindUObject(this, &URRUpgradesScreenWidget::SelectUpgrade);
		Tile->OnConfirmed.BindUObject(this, &URRUpgradesScreenWidget::ConfirmUpgrade);
		TileGrid->AddChildToUniformGrid(Tile, Tiles.Num() / Columns, Tiles.Num() % Columns);
		Tiles.Add(Tile);
	}
}

int32 URRUpgradesScreenWidget::GetColumns()
{
	return FMath::Max(GetDefault<URRMenuSettings>()->UpgradeGridColumns, 1);
}

void URRUpgradesScreenWidget::NativeDestruct()
{
	if (URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this))
	{
		Meta->OnMetaUpgradesChanged.RemoveDynamic(this, &URRUpgradesScreenWidget::HandleMetaUpgradesChanged);
	}
	Super::NativeDestruct();
}

void URRUpgradesScreenWidget::SelectUpgrade(FName Id)
{
	// Also stops the loop of Refresh giving the focus back to the tile, which selects it again.
	if (Id == SelectedId)
	{
		return;
	}
	SelectedId = Id;
	Refresh();
}

void URRUpgradesScreenWidget::ConfirmUpgrade(FName Id)
{
	SelectUpgrade(Id);
	if (BuyButton->GetIsEnabled())
	{
		BuyButton->SetFocus();
	}
}

void URRUpgradesScreenWidget::HandleMetaUpgradesChanged(int32 AureliteBalance)
{
	Refresh();
}

void URRUpgradesScreenWidget::Refresh()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	if (!Meta)
	{
		return;
	}
	const FRRMetaUpgradeInfo Info = Meta->GetUpgradeInfo(SelectedId);
	AureliteText->SetText(FText::AsNumber(Meta->GetBalance(), &FNumberFormattingOptions::DefaultNoGrouping()));
	// A focused button that gets disabled gives the focus back to the grid, or the keyboard would be stuck on it.
	const bool bCanRefund = Meta->GetSpent() > 0;
	const bool bFocusTile = (!Info.bCanBuy && BuyButton->HasKeyboardFocus()) || (!bCanRefund && RefundButton->HasKeyboardFocus());
	BuyButton->SetIsEnabled(Info.bCanBuy);
	RefundButton->SetIsEnabled(bCanRefund);
	SetNavigation();
	if (const URRUpgradeTileWidget* Tile = bFocusTile ? GetSelectedTile() : nullptr)
	{
		Tile->GetTileButton()->SetFocus();
	}

	for (URRUpgradeTileWidget* Tile : Tiles)
	{
		Tile->ShowUpgrade(Meta->GetUpgradeInfo(Tile->GetUpgradeId()), Tile->GetUpgradeId() == SelectedId);
	}
	DetailIcon->SetVisibility(Info.Icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	if (Info.Icon)
	{
		DetailIcon->SetBrushResourceObject(Info.Icon);
	}
	DetailName->SetText(Info.DisplayName);
	DetailDescription->SetText(Info.Description);
	DetailLevel->SetText(FText::FromString(FString::Printf(TEXT("Level %d of %d"), Info.Level, Info.MaxLevel)));
	DetailBonus->SetText(Info.bMaxed ? Info.CurrentValueText
		: FText::FromString(FString::Printf(TEXT("%s  >  %s"), *Info.CurrentValueText.ToString(), *Info.NextValueText.ToString())));
	CostText->SetText(Info.bMaxed ? FText::FromString(TEXT("MAX")) : Info.CostText);
}

URRUpgradeTileWidget* URRUpgradesScreenWidget::GetSelectedTile() const
{
	const TObjectPtr<URRUpgradeTileWidget>* Tile = Tiles.FindByPredicate([this](const URRUpgradeTileWidget* Each) { return Each->GetUpgradeId() == SelectedId; });
	return Tile ? Tile->Get() : nullptr;
}

void URRUpgradesScreenWidget::SetNavigation()
{
	const URRUpgradeTileWidget* Selected = GetSelectedTile();
	if (!Selected)
	{
		return;
	}
	UButton* Refund = RefundButton->GetIsEnabled() ? RefundButton.Get() : nullptr;
	UButton* First = BuyButton->GetIsEnabled() ? BuyButton.Get() : (Refund ? Refund : BackButton.Get());
	const int32 LineLength = GetColumns();
	for (int32 Index = 0; Index < Tiles.Num(); ++Index)
	{
		UButton* Tile = Tiles[Index]->GetTileButton();
		const bool bLineEnd = Index % LineLength == LineLength - 1 || Index == Tiles.Num() - 1;
		Tile->SetNavigationRuleExplicit(EUINavigation::Left, Tiles[Index % LineLength == 0 ? Index : Index - 1]->GetTileButton());
		Tile->SetNavigationRuleExplicit(EUINavigation::Right, bLineEnd ? First : Tiles[Index + 1]->GetTileButton());
		Tile->SetNavigationRuleExplicit(EUINavigation::Up, Tiles[Index >= LineLength ? Index - LineLength : Index]->GetTileButton());
		Tile->SetNavigationRuleExplicit(EUINavigation::Down, Tiles[Tiles.IsValidIndex(Index + LineLength) ? Index + LineLength : Index]->GetTileButton());
	}
	UButton* Tile = Selected->GetTileButton();
	BuyButton->SetNavigationRuleExplicit(EUINavigation::Left, Tile);
	BuyButton->SetNavigationRuleExplicit(EUINavigation::Right, Refund ? Refund : BuyButton.Get());
	BuyButton->SetNavigationRuleExplicit(EUINavigation::Up, BuyButton);
	BuyButton->SetNavigationRuleExplicit(EUINavigation::Down, BackButton);
	RefundButton->SetNavigationRuleExplicit(EUINavigation::Left, First == Refund ? Tile : First);
	RefundButton->SetNavigationRuleExplicit(EUINavigation::Right, RefundButton);
	RefundButton->SetNavigationRuleExplicit(EUINavigation::Up, RefundButton);
	RefundButton->SetNavigationRuleExplicit(EUINavigation::Down, BackButton);
	BackButton->SetNavigationRuleExplicit(EUINavigation::Left, Tile);
	BackButton->SetNavigationRuleExplicit(EUINavigation::Right, BackButton);
	BackButton->SetNavigationRuleExplicit(EUINavigation::Up, First == BackButton ? Tile : First);
	BackButton->SetNavigationRuleExplicit(EUINavigation::Down, BackButton);
}

FReply URRUpgradesScreenWidget::NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent)
{
	if (const URRUpgradeTileWidget* Tile = GetSelectedTile())
	{
		Tile->GetTileButton()->SetFocus();
	}
	return FReply::Handled();
}

FReply URRUpgradesScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Gamepad_Special_Right)
	{
		OnBack.ExecuteIfBound();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}

bool URRUpgradesScreenWidget::BuySelected()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	return Meta && Meta->Buy(SelectedId);
}

int32 URRUpgradesScreenWidget::RefundAll()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	return Meta ? Meta->RefundAll() : 0;
}

void URRUpgradesScreenWidget::HandleBuyClicked()
{
	BuySelected();
}

void URRUpgradesScreenWidget::HandleRefundClicked()
{
	RefundAll();
}

void URRUpgradesScreenWidget::HandleBackClicked()
{
	OnBack.ExecuteIfBound();
}
