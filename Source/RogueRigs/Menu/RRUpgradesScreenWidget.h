// Rogue Rigs - Upgrades screen of the main menu (main-menu gdd, task-593-07, look of 2026-12-23): Aurelite balance, upgrade grid,
// detail panel, Buy, Refund All, Back.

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
 * Upgrades screen, opened by ARRMainMenuPlayerController::ShowUpgrades over the blurred main menu. Layout in WBP_Upgrades. One tile
 * (URRMenuSettings::UpgradeTileWidgetClass) per MetaUpgrades.csv row, in file order, UpgradeGridColumns per line; the selected tile
 * fills the detail panel. Every figure is read back from URRMetaUpgradeSubsystem.
 */
UCLASS(Abstract)
class ROGUERIGS_API URRUpgradesScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Back button or Escape. */
	FSimpleDelegate OnBack;

	/** Selects upgrade Id and shows its detail. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	void SelectUpgrade(FName Id);

	/** A tile was clicked: selects its upgrade and gives the focus to Buy when it can be bought. */
	void ConfirmUpgrade(FName Id);

	/** Buy button: buys the next level of the selected upgrade. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	bool BuySelected();

	/** Refund All button: gives back every Aurelite spent. */
	UFUNCTION(BlueprintCallable, Category = "Upgrades")
	int32 RefundAll();

protected:
	virtual void NativeOnInitialized() override;

	/** Navigation rules need the Slate widgets, which exist from here on. */
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual FReply NativeOnFocusReceived(const FGeometry& InGeometry, const FFocusEvent& InFocusEvent) override;
	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;

	/** Creates one tile per upgrade into TileGrid. */
	void BuildTiles();

	/** Tiles per line (URRMenuSettings::UpgradeGridColumns, at least 1). */
	static int32 GetColumns();

	/** Reads every figure again. */
	void Refresh();

	/** URRMetaUpgradeSubsystem::OnMetaUpgradesChanged: a purchase or a refund. */
	UFUNCTION()
	void HandleMetaUpgradesChanged(int32 AureliteBalance);

	/** BuyButton click. */
	UFUNCTION()
	void HandleBuyClicked();

	/** RefundButton click. */
	UFUNCTION()
	void HandleRefundClicked();

	/** BackButton click. */
	UFUNCTION()
	void HandleBackClicked();

	/** Keyboard and gamepad path: the grid, then Buy, Refund All and Back at its right (a disabled button is skipped). */
	void SetNavigation();

	/** Tile of the selected upgrade; null without tiles. */
	URRUpgradeTileWidget* GetSelectedTile() const;

	/** Grid filled with the tiles. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UUniformGridPanel> TileGrid;

	/** Aurelite available. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> AureliteText;

	/** Icon of the selected upgrade. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UImage> DetailIcon;

	/** Name of the selected upgrade. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailName;

	/** "Level 3 of 15". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailLevel;

	/** Description of the selected upgrade. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailDescription;

	/** Bonus now, then after the next level: "+4%  >  +6%". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> DetailBonus;

	/** Cost of the next level, "MAX" at the top. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> CostText;

	/** Buys the next level; disabled when it cannot be paid. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> BuyButton;

	/** Gives back every upgrade; disabled when nothing was bought. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> RefundButton;

	/** Back to the main menu. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> BackButton;

	/** Tiles in CSV order. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<URRUpgradeTileWidget>> Tiles;

	/** Selected upgrade. */
	FName SelectedId;
};
