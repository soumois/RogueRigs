// Rogue Rigs - tunables of the start-up screens (task-593). See RRMenuSettings.h.

#include "Menu/RRMenuSettings.h"

#include "Menu/RRDeleteSaveModalWidget.h"
#include "Menu/RRSavesScreenWidget.h"
#include "Menu/RRTitleScreenWidget.h"
#include "Menu/RRUpgradesScreenWidget.h"

URRMenuSettings::URRMenuSettings()
{
	TitleScreenWidgetClass = TSoftClassPtr<URRTitleScreenWidget>(FSoftObjectPath(TEXT("/Game/RogueRigs/UI/WBP_Title.WBP_Title_C")));
	SavesScreenWidgetClass = TSoftClassPtr<URRSavesScreenWidget>(FSoftObjectPath(TEXT("/Game/RogueRigs/UI/WBP_Saves.WBP_Saves_C")));
	DeleteSaveModalWidgetClass = TSoftClassPtr<URRDeleteSaveModalWidget>(FSoftObjectPath(TEXT("/Game/RogueRigs/UI/WBP_DeleteSave.WBP_DeleteSave_C")));
	UpgradesScreenWidgetClass = TSoftClassPtr<URRUpgradesScreenWidget>(FSoftObjectPath(TEXT("/Game/RogueRigs/UI/WBP_Upgrades.WBP_Upgrades_C")));
	UpgradeTileWidgetClass = TSoftClassPtr<URRUpgradeTileWidget>(FSoftObjectPath(TEXT("/Game/RogueRigs/UI/WBP_UpgradeTile.WBP_UpgradeTile_C")));
}
