// Rogue Rigs - one tile of the Upgrades screen grid (main-menu gdd, task-593-07, look of 2026-12-23): icon, level "n/15" and bar,
// selection frame.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"
#include "RRUpgradeTileWidget.generated.h"

class UButton;
class UImage;
class UProgressBar;
class UTextBlock;
class UWidget;

/** Tile created by URRUpgradesScreenWidget for each MetaUpgrades.csv row, layout in WBP_UpgradeTile. The focus selects its upgrade, a click (or Enter, or the gamepad A button) goes on to Buy. */
UCLASS(Abstract)
class ROGUERIGS_API URRUpgradeTileWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** Shows Info (icon, level) and the selection frame, and remembers the upgrade id. */
	void ShowUpgrade(const FRRMetaUpgradeInfo& Info, bool bSelected);

	/** MetaUpgrades.csv row of the tile. */
	FName GetUpgradeId() const { return UpgradeId; }

	/** The tile button (focus and navigation). */
	UButton* GetTileButton() const { return TileButton; }

	/** The tile was reached with the mouse, the keyboard or the gamepad. */
	TDelegate<void(FName)> OnSelected;

	/** The tile was clicked: selected, and the next step is Buy. */
	TDelegate<void(FName)> OnConfirmed;

protected:
	virtual void NativeOnInitialized() override;

	/** The focus reaches the tile: it is selected. */
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;

	/** TileButton click. */
	UFUNCTION()
	void HandleClicked();

	/** Whole tile. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UButton> TileButton;

	/** Upgrade icon. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UImage> Icon;

	/** "3/15". */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UTextBlock> LevelText;

	/** Level over the highest level. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UProgressBar> LevelBar;

	/** Shown on the selected tile. */
	UPROPERTY(BlueprintReadOnly, Category = "Upgrades", meta = (BindWidget))
	TObjectPtr<UWidget> SelectedFrame;

	/** MetaUpgrades.csv row of the tile. */
	FName UpgradeId;
};
