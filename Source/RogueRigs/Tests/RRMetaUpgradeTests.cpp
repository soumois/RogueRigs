// Rogue Rigs - automation tests of the meta upgrades (task-593-02): buy and refund against the slot balance with the table costs and
// max levels, bonuses given to a miner (player stats, every weapon, weapons acquired later, stacking with a card), starting Duskite.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Engine/Engine.h"
#include "Engine/GameInstance.h"
#include "GAS/RRHealthAttributeSet.h"
#include "GAS/RRPlayerAttributeSet.h"
#include "HAL/FileManager.h"
#include "Misc/Paths.h"
#include "Player/RRMiner.h"
#include "Save/RRSaveSlotData.h"
#include "Save/RRSaveSubsystem.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestStatsRows.h"
#include "UObject/StrongObjectPtr.h"
#include "Upgrades/RRMetaUpgradeSubsystem.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRWeapon.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRMetaUpgradeTests
{
	using namespace RRTestHarness;

	/** Save and meta subsystems on a bare game instance, slot 1 created in a temporary folder. */
	struct FTestMeta
	{
		FTestMeta()
		{
			Directory = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Automation"), TEXT("MetaSlots"), FGuid::NewGuid().ToString());
			GameInstance.Reset(NewObject<UGameInstance>(GEngine));
			Save.Reset(NewObject<URRSaveSubsystem>(GameInstance.Get()));
			Save->SetSaveDirectoryOverride(Directory);
			Meta.Reset(NewObject<URRMetaUpgradeSubsystem>(GameInstance.Get()));
			Meta->SetSaveOverride(Save.Get());
		}
		~FTestMeta()
		{
			IFileManager::Get().DeleteDirectory(*Directory, false, true);
		}

		FString Directory;
		TStrongObjectPtr<UGameInstance> GameInstance;
		TStrongObjectPtr<URRSaveSubsystem> Save;
		TStrongObjectPtr<URRMetaUpgradeSubsystem> Meta;
	};

	float Attr(const AActor* Actor, const FGameplayAttribute& Attribute)
	{
		const UAbilitySystemComponent* ASC = Actor ? Actor->FindComponentByClass<UAbilitySystemComponent>() : nullptr;
		return ASC ? ASC->GetNumericAttribute(Attribute) : -1.f;
	}

	float Step(FAutomationTestBase& Test, const URRMetaUpgradeSubsystem& Meta, const TCHAR* Id)
	{
		FRRMetaUpgradeRow Row;
		Test.TestTrue(FString::Printf(TEXT("row %s in MetaUpgrades.csv"), Id), Meta.GetRow(FName(Id), Row));
		return Row.StepValue;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRMetaUpgradeBuyRefundTest, "RogueRigs.MetaUpgrades.BuyRefund",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRMetaUpgradeBuyRefundTest::RunTest(const FString& Parameters)
{
	using namespace RRMetaUpgradeTests;
	FTestMeta T;
	URRMetaUpgradeSubsystem* Meta = T.Meta.Get();
	const TArray<FName> Ids = Meta->GetUpgradeIds();
	TestEqual(TEXT("12 meta upgrades in the table"), Ids.Num(), 12);
	TestFalse(TEXT("buy refused without a slot"), Meta->Buy(FName(TEXT("Damage"))));

	TestTrue(TEXT("slot created"), T.Save->CreateSlot(1));
	TestFalse(TEXT("buy refused with 0 Riftstone"), Meta->Buy(FName(TEXT("Damage"))));

	FRRMetaUpgradeRow Row;
	if (!TestTrue(TEXT("Damage row"), Meta->GetRow(FName(TEXT("Damage")), Row)))
	{
		return false;
	}
	TestEqual(TEXT("level 1 cost = FirstLevelCost"), URRMetaUpgradeSubsystem::GetLevelCost(Row, 1), Row.FirstLevelCost);
	TestEqual(TEXT("level 3 cost = CostStep x 2"), URRMetaUpgradeSubsystem::GetLevelCost(Row, 3), Row.CostStep * 2);

	int32 Total = 0;
	for (int32 Level = 1; Level <= Row.MaxLevel; ++Level)
	{
		Total += URRMetaUpgradeSubsystem::GetLevelCost(Row, Level);
	}
	T.Save->GetActiveSlotData()->RiftstoneBalance = Total - 1;
	for (int32 Level = 1; Level < Row.MaxLevel; ++Level)
	{
		const FRRMetaUpgradeInfo Info = Meta->GetUpgradeInfo(FName(TEXT("Damage")));
		TestEqual(TEXT("next cost from the table"), Info.NextCost, URRMetaUpgradeSubsystem::GetLevelCost(Row, Level));
		TestTrue(FString::Printf(TEXT("buy level %d"), Level), Meta->Buy(FName(TEXT("Damage"))));
	}
	const FRRMetaUpgradeInfo Short = Meta->GetUpgradeInfo(FName(TEXT("Damage")));
	TestFalse(TEXT("last level greyed when 1 Riftstone short"), Short.bCanBuy);
	TestFalse(TEXT("last level refused when short"), Meta->Buy(FName(TEXT("Damage"))));
	T.Save->GetActiveSlotData()->RiftstoneBalance += 1;
	TestTrue(TEXT("last level bought"), Meta->Buy(FName(TEXT("Damage"))));
	const FRRMetaUpgradeInfo Max = Meta->GetUpgradeInfo(FName(TEXT("Damage")));
	TestTrue(TEXT("max level reached"), Max.bMaxed);
	TestEqual(TEXT("level text n/max"), Max.LevelText.ToString(), FString::Printf(TEXT("%d/%d"), Row.MaxLevel, Row.MaxLevel));
	TestFalse(TEXT("buy refused at max"), Meta->Buy(FName(TEXT("Damage"))));
	TestEqual(TEXT("balance 0 after buying every level"), Meta->GetBalance(), 0);
	TestEqual(TEXT("spent = sum of the costs"), Meta->GetSpent(), Total);

	TestEqual(TEXT("Refund All gives back every Riftstone spent"), Meta->RefundAll(), Total);
	TestEqual(TEXT("balance restored"), Meta->GetBalance(), Total);
	TestEqual(TEXT("level 0 after refund"), Meta->GetLevel(FName(TEXT("Damage"))), 0);

	// Saved: a relaunch on the same folder reads the bought level and the balance.
	Meta->Buy(FName(TEXT("Luck")));
	T.Save->UnloadActiveSlot();
	TestTrue(TEXT("slot reloaded"), T.Save->LoadSlot(1));
	TestEqual(TEXT("Luck level kept"), Meta->GetLevel(FName(TEXT("Luck"))), 1);
	TestEqual(TEXT("balance kept"), Meta->GetBalance(), Total - Row.FirstLevelCost);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRMetaUpgradeApplyTest, "RogueRigs.MetaUpgrades.ApplyToMiner",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRMetaUpgradeApplyTest::RunTest(const FString& Parameters)
{
	using namespace RRMetaUpgradeTests;
	FTestMeta T;
	URRMetaUpgradeSubsystem* Meta = T.Meta.Get();
	TestTrue(TEXT("slot created"), T.Save->CreateSlot(1));
	T.Save->GetActiveSlotData()->RiftstoneBalance = 10000;
	Meta->Buy(FName(TEXT("MaxHealth")));
	Meta->Buy(FName(TEXT("MaxHealth")));
	for (int32 Index = 0; Index < 3; ++Index)
	{
		Meta->Buy(FName(TEXT("Damage")));
		Meta->Buy(FName(TEXT("Luck")));
	}
	Meta->Buy(FName(TEXT("StartingDuskite")));
	Meta->Buy(FName(TEXT("StartingDuskite")));
	TestEqual(TEXT("Starting Duskite level 2 = 2 steps"), Meta->GetStartingDuskite(), FMath::RoundToInt32(2.f * Step(*this, *Meta, TEXT("StartingDuskite"))));
	TestEqual(TEXT("3 stat cards (Starting Duskite is not a card)"), Meta->BuildMetaCards().Num(), 3);

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	ARRMiner* Miner = Grid ? SpawnMiner(*this, TestWorld, Grid, RockWestFloorCell, KeepRifleOnly) : nullptr;
	if (!TestNotNull(TEXT("miner"), Miner) || !TestEqual(TEXT("one weapon"), Miner->GetWeapons().Num(), 1))
	{
		return false;
	}
	StopMinerWeapons(Miner);
	ARRWeapon* Rifle = Miner->GetWeapons()[0];
	const float HealthBefore = Attr(Miner, URRHealthAttributeSet::GetMaxHealthAttribute());
	const float LuckBefore = Attr(Miner, URRPlayerAttributeSet::GetLuckAttribute());
	const float DamageBefore = Attr(Rifle, URRWeaponAttributeSet::GetDamageAttribute());

	Meta->ApplyToMiner(*Miner, /*bRunStart*/ false);
	Meta->ApplyToMiner(*Miner, /*bRunStart*/ false);
	TestEqual(TEXT("Max Health level 2 = +2 steps (applied once)"), Attr(Miner, URRHealthAttributeSet::GetMaxHealthAttribute()),
		HealthBefore + 2.f * Step(*this, *Meta, TEXT("MaxHealth")), 1e-3f);
	TestEqual(TEXT("Luck level 3 = +3 steps"), Attr(Miner, URRPlayerAttributeSet::GetLuckAttribute()), LuckBefore + 3.f * Step(*this, *Meta, TEXT("Luck")), 1e-3f);
	const float DamageStep = Step(*this, *Meta, TEXT("Damage"));
	TestEqual(TEXT("Damage level 3 on the rifle = x (1 + 3 steps)"), Attr(Rifle, URRWeaponAttributeSet::GetDamageAttribute()), DamageBefore * (1.f + 3.f * DamageStep), 1e-3f);

	// Stacks with an all-weapons card (percentages add).
	URRUpgradeComponent* Upgrades = Miner->GetUpgrades();
	FRRUpgradeCard Card;
	TestTrue(TEXT("damage card"), Upgrades->MakeCard(ERRUpgradeStat::Damage, ERRUpgradeRarity::Blue, ERRUpgradeTarget::AllWeapons, nullptr, Card));
	TestTrue(TEXT("card applied"), Upgrades->ApplyUpgrade(Card));
	TestEqual(TEXT("meta and card add"), Attr(Rifle, URRWeaponAttributeSet::GetDamageAttribute()), DamageBefore * (1.f + 3.f * DamageStep + Card.Value), 1e-3f);

	// A weapon acquired later gets the meta bonus.
	UClass* RifleClass = LoadTestClass<ARRWeapon>(*this, TEXT("/Game/RogueRigs/Blueprints/Weapons/BP_BurstRifle.BP_BurstRifle_C"));
	ARRWeapon* Later = RifleClass ? TestWorld.Spawn<ARRWeapon>(RifleClass, Miner->GetActorLocation()) : nullptr;
	if (TestNotNull(TEXT("second rifle"), Later) && TestTrue(TEXT("acquired"), Later->Acquire(Miner)))
	{
		Later->GetAutoFireComponent()->StopFiring();
		const FRRWeaponStatsRow RifleRow = RRTestStats::WeaponRow(*this, RRTestStats::BurstRifleRow);
		TestEqual(TEXT("later weapon: meta + card"), Attr(Later, URRWeaponAttributeSet::GetDamageAttribute()), RifleRow.Damage * (1.f + 3.f * DamageStep + Card.Value), 1e-3f);
	}
	TestEqual(TEXT("meta cards kept out of the picked list"), Upgrades->GetPickedUpgrades().Num(), 1);
	return true;
}

#endif
