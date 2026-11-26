// Rogue Rigs - icon settings: default icon paths.

#include "UI/RRIconSettings.h"

#include "Engine/Texture2D.h"

namespace RRIconSettingsDefaults
{
	/** Soft reference to /Game/RogueRigs/UI/Icons/<AssetName>. */
	static TSoftObjectPtr<UTexture2D> IconPath(const FString& AssetName)
	{
		return TSoftObjectPtr<UTexture2D>(FSoftObjectPath(FString::Printf(TEXT("/Game/RogueRigs/UI/Icons/%s.%s"), *AssetName, *AssetName)));
	}
}

URRIconSettings::URRIconSettings()
{
	using namespace RRIconSettingsDefaults;

	const TPair<ERRUpgradeStat, const TCHAR*> Stats[] = {
		{ ERRUpgradeStat::Damage, TEXT("Damage") },
		{ ERRUpgradeStat::FireRate, TEXT("FireRate") },
		{ ERRUpgradeStat::ReloadSpeed, TEXT("ReloadSpeed") },
		{ ERRUpgradeStat::CritChance, TEXT("CritChance") },
		{ ERRUpgradeStat::CritDamage, TEXT("CritDamage") },
		{ ERRUpgradeStat::Pierce, TEXT("Piercing") },
		{ ERRUpgradeStat::MaxHealth, TEXT("MaxHealth") },
		{ ERRUpgradeStat::MoveSpeed, TEXT("MoveSpeed") },
		{ ERRUpgradeStat::PickupRadius, TEXT("PickupRadius") },
		{ ERRUpgradeStat::XPGain, TEXT("XPGain") },
		{ ERRUpgradeStat::MiningSpeed, TEXT("MiningSpeed") },
		{ ERRUpgradeStat::Luck, TEXT("Luck") },
	};
	for (const TPair<ERRUpgradeStat, const TCHAR*>& Stat : Stats)
	{
		StatIcons.Add(Stat.Key, IconPath(FString(TEXT("T_Icon_Stat_")) + Stat.Value));
	}

	WeaponIcons.Add(TEXT("Burst rifle"), IconPath(TEXT("T_Icon_burst_rifle")));
	WeaponIcons.Add(TEXT("Shotgun"), IconPath(TEXT("T_Icon_shotgun")));
	WeaponIcons.Add(TEXT("Turret launcher"), IconPath(TEXT("T_Icon_turret_launcher")));
	WeaponIcons.Add(TEXT("Arc turret"), IconPath(TEXT("T_Icon_arc_turret")));
	WeaponIcons.Add(TEXT("Grenade"), IconPath(TEXT("T_Icon_grenade")));
	WeaponIcons.Add(TEXT("Carbine"), IconPath(TEXT("T_Icon_carbine")));
	WeaponIcons.Add(TEXT("Homing SMG"), IconPath(TEXT("T_Icon_homing_smg")));
	WeaponIcons.Add(TEXT("Flamethrower"), IconPath(TEXT("T_Icon_flamethrower")));
	WeaponIcons.Add(TEXT("Flame turret"), IconPath(TEXT("T_Icon_flame_turret")));
	WeaponIcons.Add(TEXT("Grenade launcher"), IconPath(TEXT("T_Icon_grenade_launcher")));
	WeaponIcons.Add(TEXT("Escort drones"), IconPath(TEXT("T_Icon_orbit_drones")));

	LockedSlotIcon = IconPath(TEXT("T_Icon_padlock"));
}
