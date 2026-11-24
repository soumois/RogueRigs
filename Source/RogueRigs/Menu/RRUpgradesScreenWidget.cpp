// Rogue Rigs - Upgrades screen (task-593-07). See RRUpgradesScreenWidget.h.

#include "Menu/RRUpgradesScreenWidget.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Components/UniformGridPanel.h"
#include "Components/UniformGridSlot.h"
#include "Engine/Texture2D.h"
#include "Menu/RRMenuSettings.h"
#include "Menu/RRUpgradeTileWidget.h"
#include "RogueRigs.h"
#include "UI/RRButtonHover.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"

TWeakObjectPtr<URRUpgradesScreenWidget> URRUpgradesScreenWidget::OpenScreen;

namespace RRUpgradesScreen
{
	/** Labels of the Upgrade button (main-menu gdd, hardcoded English like the menu labels). */
	const FText UpgradeLabel = FText::FromString(TEXT("Upgrade"));
	const FText MaxLabel = FText::FromString(TEXT("MAX"));
}

URRUpgradesScreenWidget* URRUpgradesScreenWidget::OpenUpgrades(UUserWidget* FromMenu)
{
	if (!FromMenu || !FromMenu->GetOwningPlayer())
	{
		return nullptr;
	}
	if (URRUpgradesScreenWidget* Existing = FindOpen(FromMenu->GetWorld()))
	{
		return Existing;
	}
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* Class = Settings->UpgradesScreenWidgetClass.LoadSynchronous();
	if (!Class)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Upgrades: refused (URRMenuSettings::UpgradesScreenWidgetClass %s does not load)."), *Settings->UpgradesScreenWidgetClass.ToString());
		return nullptr;
	}
	URRUpgradesScreenWidget* Screen = CreateWidget<URRUpgradesScreenWidget>(FromMenu->GetOwningPlayer(), Class);
	if (!Screen)
	{
		return nullptr;
	}
	Screen->FromMenu = FromMenu;
	Screen->FromMenuVisibility = FromMenu->GetVisibility();
	Screen->AddToViewport(Settings->UpgradesZOrder);
	FromMenu->SetVisibility(ESlateVisibility::Collapsed);
	if (Screen->Tiles.Num() > 0 && Screen->Tiles[0]->GetTileButton())
	{
		Screen->Tiles[0]->GetTileButton()->SetKeyboardFocus();
	}
	else
	{
		Screen->SetKeyboardFocus();
	}
	UE_LOG(LogRogueRigs, Log, TEXT("Upgrades: opened, balance %d, %d tiles."), URRMetaUpgradeSubsystem::Get(Screen) ? URRMetaUpgradeSubsystem::Get(Screen)->GetBalance() : -1, Screen->Tiles.Num());
	return Screen;
}

URRUpgradesScreenWidget* URRUpgradesScreenWidget::FindOpen(const UWorld* World)
{
	URRUpgradesScreenWidget* Screen = OpenScreen.Get();
	return Screen && Screen->GetWorld() == World && Screen->IsInViewport() ? Screen : nullptr;
}

void URRUpgradesScreenWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	SetIsFocusable(true);
	OpenScreen = this;
	UpgradeButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleUpgradeClicked);
	RefundButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleRefundClicked);
	BackButton->OnClicked.AddUniqueDynamic(this, &URRUpgradesScreenWidget::HandleBackClicked);
	URRButtonHoverSubsystem::AttachNamed(this, {TEXT("UpgradeButton"), TEXT("RefundButton"), TEXT("BackButton")});
	BuildTiles();
	if (Tiles.Num() > 0)
	{
		SelectUpgrade(Tiles[0]->GetUpgradeId());
	}
	Refresh();
}

void URRUpgradesScreenWidget::NativeDestruct()
{
	if (OpenScreen.Get() == this)
	{
		OpenScreen.Reset();
	}
	Super::NativeDestruct();
}

void URRUpgradesScreenWidget::BuildTiles()
{
	const URRMenuSettings* Settings = GetDefault<URRMenuSettings>();
	UClass* TileClass = Settings->UpgradeTileWidgetClass.LoadSynchronous();
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	TileGrid->ClearChildren();
	Tiles.Reset();
	if (!TileClass || !Meta)
	{
		UE_LOG(LogRogueRigs, Warning, TEXT("Upgrades: no tiles (%s)."), !TileClass ? TEXT("tile class does not load") : TEXT("no meta upgrade subsystem"));
		return;
	}
	const int32 Columns = FMath::Max(1, Settings->UpgradeGridColumns);
	for (const FName& Id : Meta->GetUpgradeIds())
	{
		URRUpgradeTileWidget* Tile = CreateWidget<URRUpgradeTileWidget>(this, TileClass);
		if (!Tile)
		{
			continue;
		}
		const int32 Index = Tiles.Add(Tile);
		UUniformGridSlot* GridSlot = TileGrid->AddChildToUniformGrid(Tile, Index / Columns, Index % Columns);
		GridSlot->SetHorizontalAlignment(HAlign_Fill);
		GridSlot->SetVerticalAlignment(VAlign_Fill);
		Tile->ShowUpgrade(this, Meta->GetUpgradeInfo(Id));
	}
}

void URRUpgradesScreenWidget::Refresh()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	BalanceText->SetText(FText::AsNumber(Meta ? Meta->GetBalance() : 0, &FNumberFormattingOptions::DefaultNoGrouping()));
	for (URRUpgradeTileWidget* Tile : Tiles)
	{
		if (Meta)
		{
			Tile->ShowUpgrade(this, Meta->GetUpgradeInfo(Tile->GetUpgradeId()));
		}
		Tile->SetSelected(Tile->GetUpgradeId() == SelectedId);
	}
	UpdateDetail();
}

void URRUpgradesScreenWidget::SelectUpgrade(FName Id)
{
	SelectedId = Id;
	for (URRUpgradeTileWidget* Tile : Tiles)
	{
		Tile->SetSelected(Tile->GetUpgradeId() == SelectedId);
	}
	UpdateDetail();
}

void URRUpgradesScreenWidget::UpdateDetail()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	const FRRMetaUpgradeInfo Info = Meta ? Meta->GetUpgradeInfo(SelectedId) : FRRMetaUpgradeInfo();
	DetailNameText->SetText(Info.DisplayName);
	DetailDescriptionText->SetText(Info.Description);
	if (DetailLevelText)
	{
		DetailLevelText->SetText(Info.LevelText);
	}
	if (DetailIcon)
	{
		DetailIcon->SetBrushFromTexture(Info.Icon, /*bMatchSize*/ false);
		DetailIcon->SetVisibility(Info.Icon ? ESlateVisibility::HitTestInvisible : ESlateVisibility::Hidden);
	}
	DetailValueText->SetText(Info.bMaxed ? Info.CurrentValueText
		: FText::FromString(FString::Printf(TEXT("%s  =>  %s"), *Info.CurrentValueText.ToString(), *Info.NextValueText.ToString())));
	CostText->SetText(Info.CostText);
	if (CostPanel)
	{
		CostPanel->SetVisibility(Info.bMaxed ? ESlateVisibility::Hidden : ESlateVisibility::SelfHitTestInvisible);
	}
	UpgradeButtonText->SetText(Info.bMaxed ? RRUpgradesScreen::MaxLabel : RRUpgradesScreen::UpgradeLabel);
	UpgradeButton->SetIsEnabled(Info.bCanBuy);
	RefundButton->SetIsEnabled(Meta && Meta->GetSpent() > 0);
}

bool URRUpgradesScreenWidget::BuySelected()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	const bool bBought = Meta && Meta->Buy(SelectedId);
	Refresh();
	return bBought;
}

int32 URRUpgradesScreenWidget::RefundAll()
{
	URRMetaUpgradeSubsystem* Meta = URRMetaUpgradeSubsystem::Get(this);
	const int32 Refunded = Meta ? Meta->RefundAll() : 0;
	Refresh();
	return Refunded;
}

void URRUpgradesScreenWidget::Back()
{
	if (bClosing)
	{
		return;
	}
	bClosing = true;
	RemoveFromParent();
	if (UUserWidget* Menu = FromMenu.Get())
	{
		Menu->SetVisibility(FromMenuVisibility);
		UWidget* FocusTarget = Menu->GetWidgetFromName(TEXT("UpgradesButton"));
		(FocusTarget ? FocusTarget : static_cast<UWidget*>(Menu))->SetFocus();
	}
	UE_LOG(LogRogueRigs, Log, TEXT("Upgrades: closed (Back)."));
}

void URRUpgradesScreenWidget::HandleUpgradeClicked()
{
	BuySelected();
}

void URRUpgradesScreenWidget::HandleRefundClicked()
{
	RefundAll();
}

void URRUpgradesScreenWidget::HandleBackClicked()
{
	Back();
}

FReply URRUpgradesScreenWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Escape || Key == EKeys::Gamepad_FaceButton_Right || Key == EKeys::Gamepad_Special_Right)
	{
		Back();
		return FReply::Handled();
	}
	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
