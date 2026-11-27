// Rogue Rigs - automation tests of the new-weapon cards (RogueRigs.Upgrades.WeaponCards*): native loadout and catalogue defaults, offer rule (only on levels 5, 10, 15...: 1 card, 2 when 2+ weapons remain), level-up queue, picking equips with global upgrade replay, reroll, rarity of the upgrades beside a weapon card (RogueRigs.Upgrades.WeaponOfferRarity); and the stat draw weights (RogueRigs.Upgrades.StatDrawWeights).

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "GAS/RRPlayerAttributeSet.h"
#include "Progression/RRLevelUpComponent.h"
#include "Progression/RRProgressionComponent.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestStatsRows.h"
#include "UI/RRIconLibrary.h"
#include "Engine/Texture2D.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRCarbine.h"
#include "Weapons/RRFlamethrower.h"
#include "Weapons/RRGrenadeLauncher.h"
#include "Weapons/RRFlameTurretLauncher.h"
#include "Weapons/RRHomingSmg.h"
#include "Weapons/RROrbitDrones.h"
#include "Weapons/RRShotgun.h"
#include "Weapons/RRArcTurretLauncher.h"
#include "Weapons/RRGrenadeWeapon.h"
#include "Weapons/RRTurretLauncher.h"
#include "Weapons/RRWeapon.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRWeaponCardTests
{
	using namespace RRTestHarness;

	/** Seed of every offer series below. */
	constexpr int32 CardSeed = 20261005;

	/** A level that offers new-weapon cards (multiple of 5). */
	constexpr int32 WeaponLevel = 5;

	/** What the setup returns. */
	struct FCardSetup
	{
		/** The spawned BP_Miner (rifle only). */
		ARRMiner* Miner = nullptr;
		/** Its upgrade component. */
		URRUpgradeComponent* Upgrades = nullptr;
		/** Its starting burst rifle. */
		ARRWeapon* Rifle = nullptr;
	};

	/** Stops the auto-fire of every weapon of Miner (weapons added later included). */
	void StopAllWeapons(const ARRMiner* Miner)
	{
		RRTestHarness::StopMinerWeapons(Miner);
	}

	/**
	 * Spawns the grid and BP_Miner with the rifle only (no shotgun in StartingWeapons, no guaranteed class), the default card
	 * tunables, and a known catalogue: the rifle's class, native ARRShotgun, native ARRTurretLauncher (whatever BP_Miner lists).
	 */
	bool SpawnCardSetup(FAutomationTestBase& Test, const FTestWorld& TestWorld, FCardSetup& Out)
	{
		ARRArenaGrid* Grid = SpawnGrid(Test, TestWorld);
		Out.Miner = Grid ? SpawnMiner(Test, TestWorld, Grid, RockWestFloorCell, [](ARRMiner* Miner)
		{
			FMinerAccess::StartingWeaponsOf(Miner).RemoveAll([](const TSubclassOf<ARRWeapon>& Entry)
			{
				return !Entry || Entry->IsChildOf(ARRShotgun::StaticClass()) || Entry->IsChildOf(ARRTurretLauncher::StaticClass());
			});
		}) : nullptr;
		if (!Out.Miner)
		{
			return false;
		}
		StopAllWeapons(Out.Miner);
		Out.Upgrades = Out.Miner->GetUpgrades();
		if (!Test.TestNotNull(TEXT("miner has an upgrade component"), Out.Upgrades)
			|| !Test.TestEqual(TEXT("miner starts with one weapon"), Out.Miner->GetWeapons().Num(), 1))
		{
			return false;
		}
		Out.Rifle = Out.Miner->GetWeapons()[0];
		if (!Test.TestNotNull(TEXT("rifle spawned"), Out.Rifle))
		{
			return false;
		}
		TArray<FRRWeaponCatalogueEntry>& Catalogue = FMinerAccess::WeaponCatalogueOf(Out.Miner);
		Catalogue.Reset();
		Catalogue.Add({ Out.Rifle->GetClass(), FText::FromString(TEXT("Rifle")) });
		Catalogue.Add({ ARRShotgun::StaticClass(), FText::FromString(TEXT("Shotgun")) });
		Catalogue.Add({ ARRTurretLauncher::StaticClass(), FText::FromString(TEXT("Launcher")) });
		FMinerAccess::MaxWeaponsOf(Out.Miner) = 4;
		FUpgradeAccess::WeaponCardLevelIntervalOf(Out.Upgrades) = 5;
		FUpgradeAccess::MaxNewWeaponCardsPerOfferOf(Out.Upgrades) = 2;
		Out.Upgrades->SetRandomSeed(CardSeed);
		return true;
	}

	/** Number of new-weapon cards in Cards. */
	int32 CountWeaponCards(const TArray<FRRUpgradeCard>& Cards)
	{
		return Cards.FilterByPredicate([](const FRRUpgradeCard& Card) { return Card.IsNewWeapon(); }).Num();
	}

	/** Builds offers until one holds a new-weapon card for WeaponClass (at most 500); returns that card through OutCard. */
	bool FindWeaponCard(URRUpgradeComponent* Upgrades, UClass* WeaponClass, FRRUpgradeCard& OutCard)
	{
		for (int32 Offer = 0; Offer < 500; ++Offer)
		{
			for (const FRRUpgradeCard& Card : Upgrades->BuildOffer(3, 0.f, WeaponLevel))
			{
				if (Card.IsNewWeapon() && Card.WeaponClass.Get() == WeaponClass)
				{
					OutCard = Card;
					return true;
				}
			}
		}
		return false;
	}

	/** Current value of Attribute on Weapon's ASC (-1 without one). */
	float WeaponAttr(const ARRWeapon* Weapon, const FGameplayAttribute& Attribute)
	{
		const UAbilitySystemComponent* ASC = Weapon ? Weapon->GetAbilitySystemComponent() : nullptr;
		return ASC ? ASC->GetNumericAttribute(Attribute) : -1.f;
	}

	/** Raw XP that brings Progression exactly Levels levels up (XPGain included). */
	float WeaponCardRawXPFor(const URRProgressionComponent* Progression, int32 Levels)
	{
		float Needed = -Progression->GetXP();
		for (int32 Index = 0; Index < Levels; ++Index)
		{
			Needed += Progression->GetXPToNextLevelAt(Progression->GetLevel() + Index);
		}
		const UAbilitySystemComponent* ASC = Progression->GetOwner() ? Progression->GetOwner()->FindComponentByClass<UAbilitySystemComponent>() : nullptr;
		const float Gain = ASC && ASC->HasAttributeSetForAttribute(URRPlayerAttributeSet::GetXPGainAttribute())
			? ASC->GetNumericAttribute(URRPlayerAttributeSet::GetXPGainAttribute()) : 1.f;
		return Needed / FMath::Max(Gain, KINDA_SMALL_NUMBER);
	}
}

using namespace RRWeaponCardTests;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponCardsDefaultsTest, "RogueRigs.Upgrades.WeaponCardsDefaults",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponCardsDefaultsTest::RunTest(const FString& Parameters)
{
	// Native miner: no starting weapon (the rifle comes from the BP_Miner StartingWeapons), catalogue shotgun + turret launcher + arc turret + grenade + carbine + homing SMG + flamethrower + flame turret + grenade launcher + orbit drones, limit 4.
	ARRMiner* NativeMiner = GetMutableDefault<ARRMiner>();
	TestEqual(TEXT("native StartingWeapons empty"), FMinerAccess::StartingWeaponsOf(NativeMiner).Num(), 0);
	TestEqual(TEXT("MaxWeapons 4"), NativeMiner->GetMaxWeapons(), 4);
	const TArray<FRRWeaponCatalogueEntry>& Catalogue = NativeMiner->GetWeaponCatalogue();
	if (!TestEqual(TEXT("native catalogue holds 10 weapons"), Catalogue.Num(), 10))
	{
		return false;
	}
	TestTrue(TEXT("catalogue 0 is the native shotgun"), Catalogue[0].WeaponClass.Get() == ARRShotgun::StaticClass());
	TestTrue(TEXT("catalogue 1 is the native turret launcher"), Catalogue[1].WeaponClass.Get() == ARRTurretLauncher::StaticClass());
	TestFalse(TEXT("shotgun description set"), Catalogue[0].Description.IsEmpty());
	TestFalse(TEXT("turret launcher description set"), Catalogue[1].Description.IsEmpty());
	TestTrue(TEXT("catalogue 2 is the native arc turret launcher"), Catalogue[2].WeaponClass.Get() == ARRArcTurretLauncher::StaticClass());
	TestFalse(TEXT("arc turret description set"), Catalogue[2].Description.IsEmpty());
	TestTrue(TEXT("catalogue 3 is the native grenade"), Catalogue[3].WeaponClass.Get() == ARRGrenadeWeapon::StaticClass());
	TestFalse(TEXT("grenade description set"), Catalogue[3].Description.IsEmpty());
	TestFalse(TEXT("the grenade is an auto weapon, not a click weapon (task-613)"), ARRWeapon::IsClickWeaponClass(ARRGrenadeWeapon::StaticClass()));
	TestTrue(TEXT("catalogue 4 is the native carbine"), Catalogue[4].WeaponClass.Get() == ARRCarbine::StaticClass());
	TestFalse(TEXT("carbine description set"), Catalogue[4].Description.IsEmpty());
	TestFalse(TEXT("the carbine is an auto weapon, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARRCarbine::StaticClass()));
	TestTrue(TEXT("catalogue 5 is the native homing SMG"), Catalogue[5].WeaponClass.Get() == ARRHomingSmg::StaticClass());
	TestFalse(TEXT("homing SMG description set"), Catalogue[5].Description.IsEmpty());
	TestFalse(TEXT("the homing SMG is an auto weapon, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARRHomingSmg::StaticClass()));
	TestTrue(TEXT("catalogue 6 is the native flamethrower"), Catalogue[6].WeaponClass.Get() == ARRFlamethrower::StaticClass());
	TestFalse(TEXT("flamethrower description set"), Catalogue[6].Description.IsEmpty());
	TestFalse(TEXT("the flamethrower is an auto weapon, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARRFlamethrower::StaticClass()));
	TestTrue(TEXT("catalogue 7 is the native flame turret launcher"), Catalogue[7].WeaponClass.Get() == ARRFlameTurretLauncher::StaticClass());
	TestFalse(TEXT("flame turret description set"), Catalogue[7].Description.IsEmpty());
	TestTrue(TEXT("the flame turret is a click weapon"), ARRWeapon::IsClickWeaponClass(ARRFlameTurretLauncher::StaticClass()));
	TestTrue(TEXT("catalogue 8 is the native grenade launcher"), Catalogue[8].WeaponClass.Get() == ARRGrenadeLauncher::StaticClass());
	TestFalse(TEXT("grenade launcher description set"), Catalogue[8].Description.IsEmpty());
	TestFalse(TEXT("the grenade launcher is an auto weapon, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARRGrenadeLauncher::StaticClass()));
	TestTrue(TEXT("catalogue 9 is the native orbit drones"), Catalogue[9].WeaponClass.Get() == ARROrbitDrones::StaticClass());
	TestFalse(TEXT("orbit drones description set"), Catalogue[9].Description.IsEmpty());
	TestFalse(TEXT("the orbit drones are passive, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARROrbitDrones::StaticClass()));

	const URRUpgradeComponent* NativeUpgrades = NativeMiner->GetUpgrades();
	if (!TestNotNull(TEXT("native miner upgrade component"), NativeUpgrades))
	{
		return false;
	}
	TestEqual(TEXT("weapon cards every 5 levels"), NativeUpgrades->GetWeaponCardLevelInterval(), 5);
	TestEqual(TEXT("at most two new-weapon cards per offer"), NativeUpgrades->GetMaxNewWeaponCardsPerOffer(), 2);
	TestEqual(TEXT("level 5, 2 weapons left: 2 cards"), NativeUpgrades->GetNewWeaponCardCount(5, 2), 2);
	TestEqual(TEXT("level 10, 1 weapon left: 1 card"), NativeUpgrades->GetNewWeaponCardCount(10, 1), 1);
	TestEqual(TEXT("level 15, 3 weapons left: 2 cards"), NativeUpgrades->GetNewWeaponCardCount(15, 3), 2);
	TestEqual(TEXT("level 5, nothing left: none"), NativeUpgrades->GetNewWeaponCardCount(5, 0), 0);
	for (const int32 Level : { 0, 1, 2, 4, 6, 9, 11, 14 })
	{
		TestEqual(*FString::Printf(TEXT("level %d: no weapon card"), Level), NativeUpgrades->GetNewWeaponCardCount(Level, 2), 0);
	}

	// Card texts: "New weapon", the CSV weapon name, the catalogue description; no value text.
	FRRUpgradeCard Shotgun;
	FRRUpgradeCard Launcher;
	if (!TestTrue(TEXT("shotgun card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[0], Shotgun))
		|| !TestTrue(TEXT("launcher card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[1], Launcher)))
	{
		return false;
	}
	TestTrue(TEXT("card type NewWeapon"), Shotgun.IsNewWeapon());
	TestEqual(TEXT("title"), Shotgun.DisplayName.ToString(), FString(TEXT("New weapon")));
	TestEqual(TEXT("shotgun name = CSV DisplayName"), Shotgun.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::ShotgunRow).DisplayName);
	TestEqual(TEXT("launcher name = CSV DisplayName"), Launcher.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::TurretLauncherRow).DisplayName);
	TestEqual(TEXT("shotgun description"), Shotgun.DescriptionText.ToString(), Catalogue[0].Description.ToString());
	TestTrue(TEXT("no value text"), Shotgun.ValueText.IsEmpty());
	TestTrue(TEXT("weapon class kept"), Shotgun.WeaponClass.Get() == ARRShotgun::StaticClass());
	TestFalse(TEXT("two weapons are different choices"), Shotgun.IsSameChoice(Launcher));
	TestTrue(TEXT("same weapon is the same choice"), Shotgun.IsSameChoice(Shotgun));
	// task-599: the carbine card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot, not the name fallback).
	FRRUpgradeCard Carbine;
	if (TestTrue(TEXT("carbine card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[4], Carbine)))
	{
		TestEqual(TEXT("carbine name = CSV DisplayName"), Carbine.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::CarbineRow).DisplayName);
		const UTexture2D* CarbineIcon = URRIconLibrary::GetWeaponIconByName(Carbine.TargetText);
		TestTrue(TEXT("carbine card icon is T_Icon_carbine"), CarbineIcon && CarbineIcon->GetName() == TEXT("T_Icon_carbine"));
	}
	// task-600: the homing SMG card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot).
	FRRUpgradeCard HomingSmg;
	if (TestTrue(TEXT("homing SMG card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[5], HomingSmg)))
	{
		TestEqual(TEXT("homing SMG name = CSV DisplayName"), HomingSmg.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::HomingSmgRow).DisplayName);
		const UTexture2D* HomingSmgIcon = URRIconLibrary::GetWeaponIconByName(HomingSmg.TargetText);
		TestTrue(TEXT("homing SMG card icon is T_Icon_homing_smg"), HomingSmgIcon && HomingSmgIcon->GetName() == TEXT("T_Icon_homing_smg"));
	}
	// task-601: the flamethrower card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot).
	FRRUpgradeCard Flamethrower;
	if (TestTrue(TEXT("flamethrower card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[6], Flamethrower)))
	{
		TestEqual(TEXT("flamethrower name = CSV DisplayName"), Flamethrower.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::FlamethrowerRow).DisplayName);
		const UTexture2D* FlamethrowerIcon = URRIconLibrary::GetWeaponIconByName(Flamethrower.TargetText);
		TestTrue(TEXT("flamethrower card icon is T_Icon_flamethrower"), FlamethrowerIcon && FlamethrowerIcon->GetName() == TEXT("T_Icon_flamethrower"));
	}
	// task-602: the flame turret card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot).
	FRRUpgradeCard FlameTurret;
	if (TestTrue(TEXT("flame turret card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[7], FlameTurret)))
	{
		TestEqual(TEXT("flame turret name = CSV DisplayName"), FlameTurret.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::FlameTurretRow).DisplayName);
		const UTexture2D* FlameTurretIcon = URRIconLibrary::GetWeaponIconByName(FlameTurret.TargetText);
		TestTrue(TEXT("flame turret card icon is T_Icon_flame_turret"), FlameTurretIcon && FlameTurretIcon->GetName() == TEXT("T_Icon_flame_turret"));
	}
	// task-603: the grenade launcher card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot).
	FRRUpgradeCard GrenadeLauncher;
	if (TestTrue(TEXT("grenade launcher card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[8], GrenadeLauncher)))
	{
		TestEqual(TEXT("grenade launcher name = CSV DisplayName"), GrenadeLauncher.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::GrenadeLauncherRow).DisplayName);
		const UTexture2D* GrenadeLauncherIcon = URRIconLibrary::GetWeaponIconByName(GrenadeLauncher.TargetText);
		TestTrue(TEXT("grenade launcher card icon is T_Icon_grenade_launcher"), GrenadeLauncherIcon && GrenadeLauncherIcon->GetName() == TEXT("T_Icon_grenade_launcher"));
	}
	// task-604: the orbit drones card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot).
	FRRUpgradeCard OrbitDrones;
	if (TestTrue(TEXT("orbit drones card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[9], OrbitDrones)))
	{
		TestEqual(TEXT("orbit drones name = CSV DisplayName"), OrbitDrones.TargetText.ToString(), RRTestStats::WeaponRow(*this, RRTestStats::OrbitDronesRow).DisplayName);
		const UTexture2D* OrbitDronesIcon = URRIconLibrary::GetWeaponIconByName(OrbitDrones.TargetText);
		TestTrue(TEXT("orbit drones card icon is T_Icon_orbit_drones"), OrbitDronesIcon && OrbitDronesIcon->GetName() == TEXT("T_Icon_orbit_drones"));
	}
	// task-598: the grenade card is named by its CSV DisplayName and that name maps to its own icon (card and HUD slot, not the name fallback).
	FRRUpgradeCard Grenade;
	if (TestTrue(TEXT("grenade card builds"), URRUpgradeComponent::MakeWeaponCard(Catalogue[3], Grenade)))
	{
		TestEqual(TEXT("grenade name = CSV DisplayName"), Grenade.TargetText.ToString(), RRTestStats::WeaponRow(*this, TEXT("Grenade")).DisplayName);
		const UTexture2D* GrenadeIcon = URRIconLibrary::GetWeaponIconByName(Grenade.TargetText);
		TestTrue(TEXT("grenade card icon is T_Icon_grenade"), GrenadeIcon && GrenadeIcon->GetName() == TEXT("T_Icon_grenade"));
	}
	FRRWeaponCatalogueEntry Empty;
	FRRUpgradeCard Unused;
	TestFalse(TEXT("entry without class gives no card"), URRUpgradeComponent::MakeWeaponCard(Empty, Unused));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponCardsOfferRuleTest, "RogueRigs.Upgrades.WeaponCardsOfferRule",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponCardsOfferRuleTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	TestEqual(TEXT("acquirable: shotgun and launcher (the rifle is owned)"), S.Miner->GetAcquirableWeapons().Num(), 2);

	// Levels 1-30, 20 offers each: weapon cards only on 5, 10, 15... and then exactly two (both acquirable weapons), in the
	// first slots, distinct, never the owned rifle; the other levels none.
	int32 Bad = 0;
	int32 WeaponLevelOffers = 0;
	int32 ShotgunCards = 0;
	int32 LauncherCards = 0;
	int32 OffLevelWeaponCards = 0;
	for (int32 Level = 1; Level <= 30; ++Level)
	{
		for (int32 Offer = 0; Offer < 20; ++Offer)
		{
			const TArray<FRRUpgradeCard> Cards = S.Upgrades->BuildOffer(3, static_cast<float>(Offer % 11), Level);
			const int32 WeaponCount = CountWeaponCards(Cards);
			Bad += Cards.Num() != 3 ? 1 : 0;
			for (int32 Index = 0; Index < Cards.Num(); ++Index)
			{
				for (int32 Other = Index + 1; Other < Cards.Num(); ++Other)
				{
					Bad += Cards[Index].IsSameChoice(Cards[Other]) ? 1 : 0;
				}
				if (Cards[Index].IsNewWeapon())
				{
					ShotgunCards += Cards[Index].WeaponClass.Get() == ARRShotgun::StaticClass() ? 1 : 0;
					LauncherCards += Cards[Index].WeaponClass.Get() == ARRTurretLauncher::StaticClass() ? 1 : 0;
					Bad += Cards[Index].WeaponClass.Get() == S.Rifle->GetClass() ? 1 : 0;
					Bad += Index >= 2 ? 1 : 0;
				}
			}
			if (Level % 5 == 0)
			{
				++WeaponLevelOffers;
				Bad += WeaponCount != 2 ? 1 : 0;
			}
			else
			{
				OffLevelWeaponCards += WeaponCount;
			}
		}
	}
	AddInfo(FString::Printf(TEXT("WEAPONCARDS %d weapon-level offers, shotgun %d, launcher %d, off-level weapon cards %d"),
		WeaponLevelOffers, ShotgunCards, LauncherCards, OffLevelWeaponCards));
	TestEqual(TEXT("always 3 cards; levels 5, 10... hold two distinct weapon cards in slots 1-2; no duplicate; never the owned rifle"), Bad, 0);
	TestEqual(TEXT("no weapon card on other levels"), OffLevelWeaponCards, 0);
	TestEqual(TEXT("both weapons in every weapon-level offer"), ShotgunCards, WeaponLevelOffers);
	TestEqual(TEXT("both weapons in every weapon-level offer (launcher)"), LauncherCards, WeaponLevelOffers);
	TestEqual(TEXT("no weapon card outside a level-up (chest, level 0)"), CountWeaponCards(S.Upgrades->BuildOffer(3, 0.f)), 0);

	// One weapon left: one card.
	S.Miner->AddWeapon(ARRShotgun::StaticClass());
	StopAllWeapons(S.Miner);
	int32 OneLeftBad = 0;
	for (int32 Offer = 0; Offer < 50; ++Offer)
	{
		const TArray<FRRUpgradeCard> Cards = S.Upgrades->BuildOffer(3, 0.f, 10);
		OneLeftBad += (CountWeaponCards(Cards) != 1 || !Cards[0].IsNewWeapon() || Cards[0].WeaponClass.Get() != ARRTurretLauncher::StaticClass()) ? 1 : 0;
	}
	TestEqual(TEXT("one weapon left: one weapon card (the launcher) in slot 1 on level 10"), OneLeftBad, 0);

	// Weapon limit: with MaxWeapons 2 the rifle and the shotgun fill the rack, no weapon card.
	FMinerAccess::MaxWeaponsOf(S.Miner) = 2;
	int32 WhenFull = 0;
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		WhenFull += CountWeaponCards(S.Upgrades->BuildOffer(3, 0.f, WeaponLevel));
	}
	TestEqual(TEXT("no weapon card at the weapon limit"), WhenFull, 0);
	FRRUpgradeCard LauncherCard;
	URRUpgradeComponent::MakeWeaponCard(S.Miner->GetWeaponCatalogue()[2], LauncherCard);
	TestFalse(TEXT("a weapon card is refused at the limit"), S.Upgrades->ApplyUpgrade(LauncherCard));
	TestEqual(TEXT("still two weapons"), S.Miner->GetWeapons().Num(), 2);
	FMinerAccess::MaxWeaponsOf(S.Miner) = 4;

	// Every catalogue weapon owned: no weapon card although fewer than 4 weapons are owned.
	S.Miner->AddWeapon(ARRTurretLauncher::StaticClass());
	StopAllWeapons(S.Miner);
	TestEqual(TEXT("three weapons owned"), S.Miner->GetOwnedWeaponCount(), 3);
	TestEqual(TEXT("nothing left to acquire"), S.Miner->GetAcquirableWeapons().Num(), 0);
	int32 WhenAllOwned = 0;
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		WhenAllOwned += CountWeaponCards(S.Upgrades->BuildOffer(3, 0.f, WeaponLevel));
	}
	TestEqual(TEXT("no weapon card once every weapon is owned"), WhenAllOwned, 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponCardsPickEquipsTest, "RogueRigs.Upgrades.WeaponCardsPickEquips",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponCardsPickEquipsTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	const FGameplayAttribute Damage = URRWeaponAttributeSet::GetDamageAttribute();
	const FGameplayAttribute FireRate = URRWeaponAttributeSet::GetFireRateAttribute();
	// Base values: the WeaponStats.csv rows.
	const FRRWeaponStatsRow RifleRow = RRTestStats::WeaponRow(*this, RRTestStats::BurstRifleRow);
	const FRRWeaponStatsRow ShotgunRow = RRTestStats::WeaponRow(*this, RRTestStats::ShotgunRow);
	const FRRWeaponStatsRow LauncherRow = RRTestStats::WeaponRow(*this, RRTestStats::TurretLauncherRow);

	// A global damage card and a rifle-only fire rate card picked before the shotgun arrives.
	FRRUpgradeCard GlobalDamage;
	FRRUpgradeCard RifleFireRate;
	if (!TestTrue(TEXT("global damage card"), S.Upgrades->MakeCard(ERRUpgradeStat::Damage, ERRUpgradeRarity::Grey, ERRUpgradeTarget::AllWeapons, nullptr, GlobalDamage))
		|| !TestTrue(TEXT("rifle fire rate card"), S.Upgrades->MakeCard(ERRUpgradeStat::FireRate, ERRUpgradeRarity::Grey, ERRUpgradeTarget::Weapon, S.Rifle, RifleFireRate)))
	{
		return false;
	}
	TestTrue(TEXT("global damage applied"), S.Upgrades->ApplyUpgrade(GlobalDamage));
	TestTrue(TEXT("rifle fire rate applied"), S.Upgrades->ApplyUpgrade(RifleFireRate));

	// Before: no stat card targets a shotgun.
	FRRUpgradeCard ShotgunCard;
	if (!TestTrue(TEXT("an offer proposes the shotgun"), FindWeaponCard(S.Upgrades, ARRShotgun::StaticClass(), ShotgunCard)))
	{
		return false;
	}
	TestTrue(TEXT("offer open"), S.Upgrades->HasOffer());
	const int32 PickedBefore = S.Upgrades->GetPickedUpgrades().Num();
	if (!TestTrue(TEXT("shotgun card applied"), S.Upgrades->ApplyUpgrade(ShotgunCard)))
	{
		return false;
	}
	StopAllWeapons(S.Miner);
	ARRShotgun* Shotgun = FindShotgun(S.Miner);
	if (!TestNotNull(TEXT("miner holds a shotgun"), Shotgun))
	{
		return false;
	}
	TestEqual(TEXT("two weapons"), S.Miner->GetWeapons().Num(), 2);
	TestFalse(TEXT("offer ended"), S.Upgrades->HasOffer());
	TestEqual(TEXT("card recorded"), S.Upgrades->GetPickedUpgrades().Num(), PickedBefore + 1);
	TestTrue(TEXT("recorded card points at the acquired shotgun"), S.Upgrades->GetPickedUpgrades().Last().TargetWeapon.Get() == Shotgun);
	TestEqual(TEXT("shotgun damage = CSV Damage with the global card replayed"), WeaponAttr(Shotgun, Damage), ShotgunRow.Damage * (1.f + GlobalDamage.Value), 1e-4f);
	TestEqual(TEXT("shotgun fire rate = CSV FireRate (rifle card not replayed)"), WeaponAttr(Shotgun, FireRate), ShotgunRow.FireRate, 1e-4f);
	TestEqual(TEXT("rifle damage unchanged by the pick"), WeaponAttr(S.Rifle, Damage), RifleRow.Damage * (1.f + GlobalDamage.Value), 1e-4f);
	TestFalse(TEXT("the same weapon card is refused once owned"), S.Upgrades->ApplyUpgrade(ShotgunCard));
	TestEqual(TEXT("still two weapons"), S.Miner->GetWeapons().Num(), 2);

	// After: the shotgun is a target of stat cards and is no longer offered as a new weapon.
	int32 ShotgunTargeted = 0;
	int32 ShotgunOffered = 0;
	int32 LauncherOffered = 0;
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		for (const FRRUpgradeCard& Card : S.Upgrades->BuildOffer(3, 0.f, WeaponLevel))
		{
			ShotgunTargeted += (!Card.IsNewWeapon() && Card.TargetWeapon.Get() == Shotgun) ? 1 : 0;
			ShotgunOffered += (Card.IsNewWeapon() && Card.WeaponClass.Get() == ARRShotgun::StaticClass()) ? 1 : 0;
			LauncherOffered += (Card.IsNewWeapon() && Card.WeaponClass.Get() == ARRTurretLauncher::StaticClass()) ? 1 : 0;
		}
	}
	AddInfo(FString::Printf(TEXT("WEAPONCARDS after the shotgun: %d shotgun-targeted cards, %d launcher cards in 300 offers"), ShotgunTargeted, LauncherOffered));
	TestTrue(TEXT("shotgun-targeted stat cards appear"), ShotgunTargeted > 0);
	TestEqual(TEXT("shotgun never offered again"), ShotgunOffered, 0);
	TestTrue(TEXT("launcher still offered"), LauncherOffered > 0);

	// Turret launcher picked: third weapon, found by FindTurretLauncher, global card replayed.
	FRRUpgradeCard LauncherCard;
	if (!TestTrue(TEXT("an offer proposes the launcher"), FindWeaponCard(S.Upgrades, ARRTurretLauncher::StaticClass(), LauncherCard))
		|| !TestTrue(TEXT("launcher card applied"), S.Upgrades->ApplyUpgrade(LauncherCard)))
	{
		return false;
	}
	StopAllWeapons(S.Miner);
	ARRTurretLauncher* Launcher = S.Miner->FindTurretLauncher();
	if (!TestNotNull(TEXT("miner holds a turret launcher"), Launcher))
	{
		return false;
	}
	TestEqual(TEXT("three weapons"), S.Miner->GetWeapons().Num(), 3);
	TestEqual(TEXT("launcher damage = CSV Damage with the global card replayed"), WeaponAttr(Launcher, Damage), LauncherRow.Damage * (1.f + GlobalDamage.Value), 1e-4f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponCardsRerollTest, "RogueRigs.Upgrades.WeaponCardsReroll",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponCardsRerollTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	// One weapon left (shotgun owned): level-5 offers hold the launcher card; a reroll never proposes it again and keeps 3 cards.
	S.Miner->AddWeapon(ARRShotgun::StaticClass());
	StopAllWeapons(S.Miner);
	int32 Rerolled = 0;
	int32 Bad = 0;
	int32 OtherWeaponAfter = 0;
	for (int32 Offer = 0; Offer < 200; ++Offer)
	{
		const TArray<FRRUpgradeCard> First = S.Upgrades->BuildOffer(3, 0.f, WeaponLevel);
		const FRRUpgradeCard* WeaponCard = First.FindByPredicate([](const FRRUpgradeCard& Card) { return Card.IsNewWeapon(); });
		if (!WeaponCard)
		{
			continue;
		}
		TArray<FRRUpgradeCard> Second;
		if (!S.Upgrades->Reroll(Second))
		{
			++Bad;
			continue;
		}
		++Rerolled;
		Bad += (Second.Num() != 3 || CountWeaponCards(Second) > 1) ? 1 : 0;
		for (const FRRUpgradeCard& New : Second)
		{
			for (const FRRUpgradeCard& Old : First)
			{
				Bad += New.IsSameChoice(Old) ? 1 : 0;
			}
			OtherWeaponAfter += New.IsNewWeapon() ? 1 : 0;
		}
	}
	AddInfo(FString::Printf(TEXT("WEAPONCARDS %d rerolled offers with a weapon card, %d rerolls proposing a weapon"), Rerolled, OtherWeaponAfter));
	TestEqual(TEXT("every level-5 offer holds the launcher card"), Rerolled, 200);
	TestEqual(TEXT("rerolled offers share no choice and keep 3 cards"), Bad, 0);
	TestEqual(TEXT("the replaced weapon is never offered again by the reroll"), OtherWeaponAfter, 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponCardsLevelQueueTest, "RogueRigs.Upgrades.WeaponCardsOnLevelFive",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponCardsLevelQueueTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	URRProgressionComponent* Progression = S.Miner->GetProgression();
	URRLevelUpComponent* LevelUp = S.Miner->GetLevelUp();
	if (!TestNotNull(TEXT("progression"), Progression) || !TestNotNull(TEXT("level-up flow"), LevelUp))
	{
		return false;
	}
	// Level 1 -> 6 at once: five chained screens for levels 2, 3, 4, 5, 6; only the level-5 screen holds weapon cards (two).
	Progression->AddXP(WeaponCardRawXPFor(Progression, 5));
	TestEqual(TEXT("level 6"), Progression->GetLevel(), 6);
	TestEqual(TEXT("five choices owed"), LevelUp->GetPendingChoices(), 5);
	for (int32 Frame = 0; Frame < 150 && !LevelUp->IsAwaitingChoice(); ++Frame)
	{
		TestWorld.Tick();
	}
	TArray<int32> WeaponCardsPerScreen;
	for (int32 Screen = 0; Screen < 5 && LevelUp->IsAwaitingChoice(); ++Screen)
	{
		const TArray<FRRUpgradeCard> Cards = LevelUp->GetOfferCards();
		WeaponCardsPerScreen.Add(CountWeaponCards(Cards));
		// Pick a stat card so the weapons stay acquirable.
		const int32 StatIndex = Cards.IndexOfByPredicate([](const FRRUpgradeCard& Card) { return !Card.IsNewWeapon(); });
		if (!TestTrue(TEXT("a stat card to pick"), StatIndex != INDEX_NONE) || !TestTrue(TEXT("pick accepted"), LevelUp->ChooseUpgrade(StatIndex)))
		{
			return false;
		}
	}
	AddInfo(FString::Printf(TEXT("WEAPONCARDS weapon cards on the screens of levels 2-6: %s"),
		*FString::JoinBy(WeaponCardsPerScreen, TEXT(" "), [](int32 Count) { return FString::FromInt(Count); })));
	if (TestEqual(TEXT("five screens"), WeaponCardsPerScreen.Num(), 5))
	{
		TestEqual(TEXT("level 2: none"), WeaponCardsPerScreen[0], 0);
		TestEqual(TEXT("level 3: none"), WeaponCardsPerScreen[1], 0);
		TestEqual(TEXT("level 4: none"), WeaponCardsPerScreen[2], 0);
		TestEqual(TEXT("level 5: two (shotgun and launcher left)"), WeaponCardsPerScreen[3], 2);
		TestEqual(TEXT("level 6: none"), WeaponCardsPerScreen[4], 0);
	}
	TestFalse(TEXT("closed after the last pick"), LevelUp->IsAwaitingChoice());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRUpgradeStatDrawWeightsTest, "RogueRigs.Upgrades.StatDrawWeights",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRUpgradeStatDrawWeightsTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	// CSV weights (upgrades gdd, owner 2026-10-06 third test): damage, fire rate, reload 3; every other stat 1.
	const ERRUpgradeStat Heavy[] = { ERRUpgradeStat::Damage, ERRUpgradeStat::FireRate, ERRUpgradeStat::ReloadSpeed };
	const ERRUpgradeStat Light[] = { ERRUpgradeStat::CritChance, ERRUpgradeStat::CritDamage, ERRUpgradeStat::MaxHealth, ERRUpgradeStat::MoveSpeed,
		ERRUpgradeStat::PickupRadius, ERRUpgradeStat::XPGain, ERRUpgradeStat::MiningSpeed, ERRUpgradeStat::Luck, ERRUpgradeStat::Pierce };
	for (const ERRUpgradeStat Stat : Heavy)
	{
		TestEqual(*FString::Printf(TEXT("stat %d weight 3"), static_cast<int32>(Stat)), S.Upgrades->GetStatDrawWeight(Stat), 3.f);
	}
	for (const ERRUpgradeStat Stat : Light)
	{
		TestEqual(*FString::Printf(TEXT("stat %d weight 1"), static_cast<int32>(Stat)), S.Upgrades->GetStatDrawWeight(Stat), 1.f);
	}

	// First card of 6000 offers at luck 0 (no weapon level): each heavy stat about 3 x each light one. Pierce is left out of the
	// light reference (its grey and green draws are dropped and redrawn).
	TMap<ERRUpgradeStat, int32> Counts;
	constexpr int32 Offers = 6000;
	for (int32 Offer = 0; Offer < Offers; ++Offer)
	{
		const TArray<FRRUpgradeCard> Cards = S.Upgrades->BuildOffer(3, 0.f);
		if (Cards.Num() > 0)
		{
			++Counts.FindOrAdd(Cards[0].Stat);
		}
	}
	float LightMean = 0.f;
	int32 LightStats = 0;
	for (const ERRUpgradeStat Stat : Light)
	{
		if (Stat != ERRUpgradeStat::Pierce)
		{
			LightMean += Counts.FindRef(Stat);
			++LightStats;
		}
	}
	LightMean /= FMath::Max(LightStats, 1);
	FString Line;
	for (const TPair<ERRUpgradeStat, int32>& Pair : Counts)
	{
		Line += FString::Printf(TEXT(" %d:%d"), static_cast<int32>(Pair.Key), Pair.Value);
	}
	AddInfo(FString::Printf(TEXT("DRAWWEIGHTS first-card counts (stat:count)%s; light mean %.1f"), *Line, LightMean));
	for (const ERRUpgradeStat Stat : Heavy)
	{
		const float Ratio = Counts.FindRef(Stat) / FMath::Max(LightMean, 1.f);
		TestTrue(*FString::Printf(TEXT("stat %d drawn about 3 x a light stat (%.2f)"), static_cast<int32>(Stat), Ratio), Ratio > 2.5f && Ratio < 3.5f);
	}
	return true;
}

namespace RRWeaponCardTests
{
	/** Stat-card counts by tier rank. */
	struct FTierCounts
	{
		int32 ByRank[URRUpgradeComponent::TierCount] = {};

		void Add(const TArray<FRRUpgradeCard>& Cards)
		{
			for (const FRRUpgradeCard& Card : Cards)
			{
				if (!Card.IsNewWeapon())
				{
					++ByRank[static_cast<int32>(Card.Tier)];
				}
			}
		}
		int32 Total() const { int32 Sum = 0; for (const int32 Count : ByRank) { Sum += Count; } return Sum; }
		int32 GreyGreen() const { return ByRank[0] + ByRank[1]; }
		/** Share of purple and yellow among the counted stat cards. */
		float HighShare() const { return Total() > 0 ? static_cast<float>(ByRank[3] + ByRank[4]) / Total() : 0.f; }
		FString ToString() const { return FString::Printf(TEXT("%d/%d/%d/%d/%d"), ByRank[0], ByRank[1], ByRank[2], ByRank[3], ByRank[4]); }
	};

	/** Purple + yellow share of a tier weight array. */
	float HighWeight(const TArray<float>& Weights)
	{
		return Weights.Num() == URRUpgradeComponent::TierCount ? Weights[3] + Weights[4] : 0.f;
	}

	/** Current Luck attribute of Miner (-1 without one). */
	float MinerLuck(const ARRMiner* Miner)
	{
		const UAbilitySystemComponent* ASC = Miner ? Miner->FindComponentByClass<UAbilitySystemComponent>() : nullptr;
		return ASC && ASC->HasAttributeSetForAttribute(URRPlayerAttributeSet::GetLuckAttribute())
			? ASC->GetNumericAttribute(URRPlayerAttributeSet::GetLuckAttribute()) : -1.f;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRWeaponOfferRarityTest, "RogueRigs.Upgrades.WeaponOfferRarity",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRWeaponOfferRarityTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld;
	FCardSetup S;
	if (!SpawnCardSetup(*this, TestWorld, S))
	{
		return false;
	}
	const ERRUpgradeRarity MinTier = S.Upgrades->GetWeaponOfferMinTier();
	const float Bonus = S.Upgrades->GetWeaponOfferLuckBonus();
	TestEqual(TEXT("default minimum tier beside a weapon card: blue"), MinTier, ERRUpgradeRarity::Blue);
	TestEqual(TEXT("default luck bonus beside a weapon card: 7"), Bonus, 7.f);
	const float LuckBefore = MinerLuck(S.Miner);

	// Weights: grey and green at 0 from the blue minimum; purple + yellow share higher with the bonus than at the luck alone.
	const TArray<float> RuleWeights = S.Upgrades->GetTierWeights(Bonus, ERRUpgradeSource::LevelUp, MinTier);
	const TArray<float> NoBonusWeights = S.Upgrades->GetTierWeights(0.f, ERRUpgradeSource::LevelUp, MinTier);
	TestTrue(TEXT("rule weights: grey and green 0"), RuleWeights.Num() == URRUpgradeComponent::TierCount && RuleWeights[0] == 0.f && RuleWeights[1] == 0.f);
	TestTrue(TEXT("default weights unchanged: grey above 0"), S.Upgrades->GetTierWeights(0.f)[0] > 0.f);

	// One weapon card per offer (2 acquirable), so 2 stat cards beside it; its reroll proposes the other weapon and keeps the rule.
	FUpgradeAccess::MaxNewWeaponCardsPerOfferOf(S.Upgrades) = 1;
	FTierCounts Beside;
	FTierCounts RerollBeside;
	int32 Bad = 0;
	for (int32 Offer = 0; Offer < 1000; ++Offer)
	{
		const TArray<FRRUpgradeCard> Cards = S.Upgrades->BuildOffer(3, 0.f, WeaponLevel);
		Bad += (Cards.Num() != 3 || CountWeaponCards(Cards) != 1) ? 1 : 0;
		Beside.Add(Cards);
		TArray<FRRUpgradeCard> Rerolled;
		Bad += (!S.Upgrades->Reroll(Rerolled) || CountWeaponCards(Rerolled) != 1) ? 1 : 0;
		RerollBeside.Add(Rerolled);
	}
	// Offers without a weapon card (level 4): the normal level-up rule.
	FTierCounts Normal;
	for (int32 Offer = 0; Offer < 1000; ++Offer)
	{
		Normal.Add(S.Upgrades->BuildOffer(3, 0.f, WeaponLevel - 1));
	}
	AddInfo(FString::Printf(TEXT("WEAPONOFFER beside a weapon %s (high %.3f), its rerolls %s (high %.3f), normal %s (high %.3f); expected high %.3f with bonus, %.3f without"),
		*Beside.ToString(), Beside.HighShare(), *RerollBeside.ToString(), RerollBeside.HighShare(), *Normal.ToString(), Normal.HighShare(),
		HighWeight(RuleWeights), HighWeight(NoBonusWeights)));
	TestEqual(TEXT("1000 offers of 3 cards with one weapon card, rerolls with one weapon card"), Bad, 0);
	TestEqual(TEXT("A1 no grey or green upgrade beside a weapon card"), Beside.GreyGreen(), 0);
	TestEqual(TEXT("A4 no grey or green upgrade in a reroll that again holds a weapon card"), RerollBeside.GreyGreen(), 0);
	TestEqual(TEXT("two stat cards per offer counted"), Beside.Total(), 2000);
	TestTrue(TEXT("A2 purple + yellow share above the luck-alone share"), Beside.HighShare() > HighWeight(NoBonusWeights) + 0.06f);
	TestTrue(TEXT("A2 purple + yellow share near the luck + 7 weights"), FMath::Abs(Beside.HighShare() - HighWeight(RuleWeights)) < 0.06f);
	TestTrue(TEXT("A2 reroll share near the luck + 7 weights"), FMath::Abs(RerollBeside.HighShare() - HighWeight(RuleWeights)) < 0.06f);
	TestTrue(TEXT("A5 offers without a weapon card keep grey and green"), Normal.GreyGreen() > Normal.Total() / 2);
	TestTrue(TEXT("A5 offers without a weapon card: purple + yellow share of the plain table"),
		FMath::Abs(Normal.HighShare() - HighWeight(S.Upgrades->GetTierWeights(0.f))) < 0.03f);

	// Two weapon cards: the one stat card follows the rule.
	FUpgradeAccess::MaxNewWeaponCardsPerOfferOf(S.Upgrades) = 2;
	FTierCounts BesideTwo;
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		BesideTwo.Add(S.Upgrades->BuildOffer(3, 0.f, WeaponLevel));
	}
	TestEqual(TEXT("one stat card per two-weapon offer"), BesideTwo.Total(), 300);
	TestEqual(TEXT("A1 no grey or green upgrade beside two weapon cards"), BesideTwo.GreyGreen(), 0);

	// One weapon left: a reroll cannot offer it again, so it holds no weapon card and draws by the normal rule (A4).
	S.Miner->AddWeapon(ARRShotgun::StaticClass());
	StopAllWeapons(S.Miner);
	FTierCounts RerollPlain;
	int32 RerollWeapons = 0;
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		S.Upgrades->BuildOffer(3, 0.f, WeaponLevel);
		TArray<FRRUpgradeCard> Rerolled;
		S.Upgrades->Reroll(Rerolled);
		RerollWeapons += CountWeaponCards(Rerolled);
		RerollPlain.Add(Rerolled);
	}
	// Run shop beside a weapon level: no weapon card, its own table (green present).
	FTierCounts Shop;
	S.Upgrades->BuildOffer(3, 0.f, WeaponLevel);
	for (int32 Offer = 0; Offer < 300; ++Offer)
	{
		Shop.Add(S.Upgrades->DrawStatCardsWithOwnerLuck(3, {}, ERRUpgradeSource::Shop));
	}
	AddInfo(FString::Printf(TEXT("WEAPONOFFER reroll without weapon %s, shop %s"), *RerollPlain.ToString(), *Shop.ToString()));
	TestEqual(TEXT("A4 rerolls of a one-weapon offer hold no weapon card"), RerollWeapons, 0);
	TestTrue(TEXT("A4 a reroll without a weapon card keeps grey and green"), RerollPlain.GreyGreen() > RerollPlain.Total() / 2);
	TestTrue(TEXT("A5 shop cards keep their green tier"), Shop.ByRank[1] > 0);
	TestEqual(TEXT("A3 the miner's luck stat is unchanged"), MinerLuck(S.Miner), LuckBefore);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
