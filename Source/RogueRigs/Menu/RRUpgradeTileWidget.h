// Rogue Rigs - one tile of the Upgrades screen grid (main-menu gdd, task-593-07): icon, name, level "n/15", selection frame.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"
#include "RRUpgradeTileWidget.generated.h"

class UButton;
class UImage;
class UTextBlock;
class URRUpgradesScreenWidget;

/** Tile created by URRUpgradesScreenWidget for each MetaUpgrades.csv row; a click selects it. Layout in WBP_UpgradeTile. */
UCLASS(Abstract)
class ROGUERIGS_API URRUpgradeTileWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows Info (icon, name, level) and remembers the screen and the upgrade id. */
	void ShowUpgrade(URRUpgradesScreenWidget* InScreen, const FRRMetaUpgradeInfo& Info);

	/** Shows or hides the selection frame. */
	void SetSelected(bool bSelected);

	/** Upgrade id of the tile. */
	FName GetUpgradeId() const { return UpgradeId; }

	/** The tile button (focus). */
	UButton* GetTileButton() const { return TileButton; }

protected:
	/** Binds the click and the hover. */
	virtual void NativeOnInitialized() override;

	/** TileButton click: the screen selects this upgrade. */
	UFUNCTION()
	void HandleClicked();

	/** Whole tile. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidget))
	TObjectPtr<UButton> TileButton;

	/** Upgrade icon (hidden without one). */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidgetOptional))
	TObjectPtr<UImage> IconImage;

	/** Upgrade name. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> NameText;

	/** "n/15". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	/** Selection frame (visible on the selected tile). */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> SelectedFrame;

	/** Maxed frame (visible when the upgrade is at its max level; look of task-594). */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrade Tile", meta = (BindWidgetOptional))
	TObjectPtr<UWidget> MaxedFrame;

	/** Owner screen. */
	TWeakObjectPtr<URRUpgradesScreenWidget> Screen;

	/** Upgrade id. */
	FName UpgradeId;
};
