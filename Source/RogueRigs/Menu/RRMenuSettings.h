// Rogue Rigs - tunables of the start-up screens (main-menu gdd, task-593): widget classes of the title, saves, delete modal and
// upgrades screens, trash hold time, title pulse.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "UObject/SoftObjectPtr.h"
#include "RRMenuSettings.generated.h"

class URRTitleScreenWidget;
class URRSavesScreenWidget;
class URRDeleteSaveModalWidget;
class URRUpgradesScreenWidget;
class URRUpgradeTileWidget;

/**
 * Data of the start-up screens, read with GetDefault<URRMenuSettings>(). C++ defaults, overridable without code in
 * Config/DefaultGame.ini, section [/Script/RogueRigs.RRMenuSettings] (not a UDeveloperSettings, same choice as URROptionsSettings).
 */
UCLASS(Config = Game, DefaultConfig)
class ROGUERIGS_API URRMenuSettings : public UObject
{
	GENERATED_BODY()

public:
	URRMenuSettings();

	/** Title screen shown first at a launch outside the editor (WBP_Title). Unset or missing = the main menu at once. */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	TSoftClassPtr<URRTitleScreenWidget> TitleScreenWidgetClass;

	/** Saves screen opened from the title screen (WBP_Saves). */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	TSoftClassPtr<URRSavesScreenWidget> SavesScreenWidgetClass;

	/** Delete confirmation modal of the saves screen (WBP_DeleteSave). */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	TSoftClassPtr<URRDeleteSaveModalWidget> DeleteSaveModalWidgetClass;

	/** Upgrades screen of the main menu (WBP_Upgrades). */
	UPROPERTY(Config, EditAnywhere, Category = "Upgrades")
	TSoftClassPtr<URRUpgradesScreenWidget> UpgradesScreenWidgetClass;

	/** One tile of the Upgrades grid (WBP_UpgradeTile). */
	UPROPERTY(Config, EditAnywhere, Category = "Upgrades")
	TSoftClassPtr<URRUpgradeTileWidget> UpgradeTileWidgetClass;

	/** Tiles per row of the Upgrades grid (main-menu gdd: 4 x 3). */
	UPROPERTY(Config, EditAnywhere, Category = "Upgrades", meta = (ClampMin = "1"))
	int32 UpgradeGridColumns = 4;

	/** Seconds the trash button is held to fill its bar and open the delete modal (owner 2026-11-24: 1.5). */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up", meta = (ClampMin = "0.1"))
	float TrashHoldSeconds = 1.5f;

	/** Period in seconds of the slow pulse of "Press any key to continue". */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up", meta = (ClampMin = "0.1"))
	float TitlePulsePeriod = 2.4f;

	/** Lowest opacity of the pulsing title prompt (highest 1). */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up", meta = (ClampMin = "0", ClampMax = "1"))
	float TitlePulseMinOpacity = 0.3f;

	/** Z order of the title (0, under the menu z range), the saves screen and the delete modal; the upgrades screen sits at 45 like the options. */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	int32 TitleZOrder = 0;

	/** Z order of the saves screen, over the title. */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	int32 SavesZOrder = 10;

	/** Z order of the delete modal, over the saves screen. */
	UPROPERTY(Config, EditAnywhere, Category = "Start-up")
	int32 DeleteModalZOrder = 20;

	/** Z order of the upgrades screen, over the main menu. */
	UPROPERTY(Config, EditAnywhere, Category = "Upgrades")
	int32 UpgradesZOrder = 45;
};
