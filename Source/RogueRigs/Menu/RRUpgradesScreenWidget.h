// Rogue Rigs - Upgrades screen of the main menu (main-menu gdd, task-593-07): Riftstone balance, 12 upgrade tiles, detail panel,
// Upgrade, Refund All, Back.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "RRUpgradesScreenWidget.generated.h"

class UButton;
class UImage;
class UTextBlock;
class UUniformGridPanel;
class URRUpgradeTileWidget;

/**
 * Upgrades screen, opened over the main menu by OpenUpgrades (menu collapsed, screen at URRMenuSettings::UpgradesZOrder). Layout in
 * WBP_Upgrades. Tiles (URRMenuSettings::UpgradeTileWidgetClass) are created into TileGrid in table order, UpgradeGridColumns per
 * row, from URRMetaUpgradeSubsystem; the selected tile fills the detail panel (name, description, current => next, cost) and
 * UpgradeButton (disabled when the balance is short, label "MAX" and disabled at the max level). Refund All gives back every
 * Riftstone spent. Back or Escape restores the menu and focuses its UpgradesButton.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRUpgradesScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Opens the screen over FromMenu (or returns the open one). Null when the class does not load. */
	static URRUpgradesScreenWidget* OpenUpgrades(UUserWidget* FromMenu);

	/** The open screen of World, if any. */
	static URRUpgradesScreenWidget* FindOpen(const UWorld* World);

	/** Selects the upgrade Id: tile frame and detail panel. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void SelectUpgrade(FName Id);

	/** Upgrade button: buys the next level of the selected upgrade. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	bool BuySelected();

	/** Refund All button. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	int32 RefundAll();

	/** Back button or Escape. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void Back();

	/** Re-reads the balance, the tiles and the detail panel. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void Refresh();

	/** Selected upgrade id. */
	FName GetSelectedId() const { return SelectedId; }

protected:
	/** Binds the buttons, builds the tiles. */
	virtual void NativeOnInitialized() override;

	/** Forgets the open screen. */
	virtual void NativeDestruct() override;

	/** Escape or gamepad back: Back. */
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Creates one tile per upgrade into TileGrid. */
	void BuildTiles();

	/** Writes the selected upgrade into the detail panel. */
	void UpdateDetail();

	/** UpgradeButton click. */
	UFUNCTION()
	void HandleUpgradeClicked();

	/** RefundButton click. */
	UFUNCTION()
	void HandleRefundClicked();

	/** BackButton click. */
	UFUNCTION()
	void HandleBackClicked();

	/** Riftstone balance. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> BalanceText;

	/** Grid of tiles. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> TileGrid;

	/** Detail icon. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidgetOptional))
	TObjectPtr<UImage> DetailIcon;

	/** Detail name. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailNameText;

	/** Detail level "n/15". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> DetailLevelText;

	/** One-line description. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailDescriptionText;

	/** "+4% => +6%" ("+30" at max). */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailValueText;

	/** Cost of the next level (empty at max). */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> CostText;

	/** Panel of the cost (icon and number), hidden at max. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> CostPanel;

	/** "Upgrade" / "MAX". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> UpgradeButton;

	/** Label of UpgradeButton. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> UpgradeButtonText;

	/** "Refund All". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> RefundButton;

	/** Back arrow. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	/** Tiles, in table order. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<URRUpgradeTileWidget>> Tiles;

	/** Selected upgrade. */
	FName SelectedId;

	/** Menu under this screen. */
	TWeakObjectPtr<UUserWidget> FromMenu;

	/** Menu visibility before opening. */
	ESlateVisibility FromMenuVisibility = ESlateVisibility::SelfHitTestInvisible;

	/** True once closing. */
	bool bClosing = false;

	/** The open screen. */
	static TWeakObjectPtr<URRUpgradesScreenWidget> OpenScreen;
};
