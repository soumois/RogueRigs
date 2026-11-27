// Rogue Rigs - automation tests of the click weapons (RogueRigs.Weapons.ClickWeapons.*, task-596): click kind, left/right binding by
// acquisition order, one charge per press, the new-weapon card filter at two click weapons, the Radius column, the input keys.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "Debug/RRDebugClickWeapon.h"
#include "EngineUtils.h"
#include "InputCoreTypes.h"
#include "Player/RRPlayerController.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestStatsRows.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRGrenadeWeapon.h"
#include "Weapons/RRShotgun.h"
#include "Weapons/RRTurret.h"
#include "Weapons/RRTurretLauncher.h"
#include "Weapons/RRWeapon.h"

namespace RRClickWeaponTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Open floor of arena_m1 (rows 41-43 are floor from x 32 to 45). */
	const FIntPoint OpenMinerCell(32, 42);

	/** BP_RRPlayerController, the run controller. */
	const TCHAR* const PlayerControllerClassPath = TEXT("/Game/RogueRigs/Blueprints/Player/BP_RRPlayerController.BP_RRPlayerController_C");

	/** Spawns the grid and BP_Miner (rifle only) aiming +X with its weapons stopped. */
	ARRMiner* SpawnRifleMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld)
	{
		ARRArenaGrid* Grid = SpawnGrid(Test, TestWorld);
		ARRMiner* Miner = Grid ? SpawnMiner(Test, TestWorld, Grid, OpenMinerCell, [](ARRMiner* InMiner)
		{
			FMinerAccess::StartingWeaponsOf(InMiner).RemoveAll([](const TSubclassOf<ARRWeapon>& Entry)
			{
				return !Entry || Entry->IsChildOf(ARRShotgun::StaticClass()) || ARRWeapon::IsClickWeaponClass(Entry);
			});
		}) : nullptr;
		if (Miner)
		{
			StopMinerWeapons(Miner);
			Miner->ApplyStickAimInput(FVector2D(0.f, 1.f));
		}
		return Miner;
	}

	/** Turrets standing in World. */
	int32 CountTurrets(UWorld* World)
	{
		int32 Count = 0;
		for (TActorIterator<ARRTurret> It(World); It; ++It)
		{
			Count += IsValid(*It) ? 1 : 0;
		}
		return Count;
	}
}

using namespace RRClickWeaponTests;

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRClickWeaponKindTest, "RogueRigs.Weapons.ClickWeapons.Kind",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRClickWeaponKindTest::RunTest(const FString& Parameters)
{
	// A1: the kind is the class; the turret launcher is one, the rifle and shotgun are not.
	TestTrue(TEXT("turret launcher class is a click weapon"), ARRWeapon::IsClickWeaponClass(ARRTurretLauncher::StaticClass()));
	TestTrue(TEXT("debug click weapon class is a click weapon"), ARRWeapon::IsClickWeaponClass(ARRDebugClickWeapon::StaticClass()));
	TestFalse(TEXT("shotgun class is not"), ARRWeapon::IsClickWeaponClass(ARRShotgun::StaticClass()));
	TestFalse(TEXT("grenade class is not (auto since task-613)"), ARRWeapon::IsClickWeaponClass(ARRGrenadeWeapon::StaticClass()));
	TestFalse(TEXT("no class is not"), ARRWeapon::IsClickWeaponClass(nullptr));

	FTestWorld TestWorld(TEXT("RRClickKind"));
	ARRMiner* Miner = SpawnRifleMiner(*this, TestWorld);
	if (!Miner || !TestEqual(TEXT("rifle only"), Miner->GetOwnedWeaponCount(), 1))
	{
		return false;
	}
	ARRWeapon* Rifle = Miner->GetWeapons()[0];
	TestFalse(TEXT("the rifle is not a click weapon"), Rifle->IsClickWeapon());
	TestEqual(TEXT("no click weapon yet"), Miner->GetClickWeaponCount(), 0);
	TestEqual(TEXT("two click weapons at most"), Miner->GetMaxClickWeapons(), 2);
	TestFalse(TEXT("left click without click weapon does nothing"), Miner->UseClickWeapon(0));

	// The rifle keeps firing on its own; a click weapon never does.
	Rifle->GetAutoFireComponent()->StartFiring();
	ARRWeapon* Launcher = Miner->AddWeapon(ARRTurretLauncher::StaticClass());
	if (!TestNotNull(TEXT("launcher added"), Launcher))
	{
		return false;
	}
	TestTrue(TEXT("the launcher is a click weapon"), Launcher->IsClickWeapon());
	TestFalse(TEXT("the launcher does not auto-fire"), Launcher->GetAutoFireComponent()->IsFiring());
	TestTrue(TEXT("the rifle still auto-fires"), Rifle->GetAutoFireComponent()->IsFiring());
	TestEqual(TEXT("no turret without a click"), CountTurrets(TestWorld.Get()), 0);
	Rifle->GetAutoFireComponent()->StopFiring();
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRClickWeaponBindingTest, "RogueRigs.Weapons.ClickWeapons.BindingAndCharges",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRClickWeaponBindingTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(TEXT("RRClickBinding"));
	ARRMiner* Miner = SpawnRifleMiner(*this, TestWorld);
	if (!Miner)
	{
		return false;
	}
	// A2: first acquired = left (slot 0), second = right (slot 1), whatever their classes; the rifle in between takes no slot.
	ARRDebugClickWeapon* Debug = Cast<ARRDebugClickWeapon>(Miner->AddWeapon(ARRDebugClickWeapon::StaticClass()));
	ARRTurretLauncher* Launcher = Cast<ARRTurretLauncher>(Miner->AddWeapon(ARRTurretLauncher::StaticClass()));
	if (!TestNotNull(TEXT("debug click weapon added"), Debug) || !TestNotNull(TEXT("launcher added"), Launcher))
	{
		return false;
	}
	StopMinerWeapons(Miner);
	TestTrue(TEXT("slot 0 (left) = first click weapon acquired"), Miner->GetClickWeapon(0) == Debug);
	TestTrue(TEXT("slot 1 (right) = second click weapon acquired"), Miner->GetClickWeapon(1) == Launcher);
	TestNull(TEXT("no slot 2"), Miner->GetClickWeapon(2));
	TestNull(TEXT("no slot -1"), Miner->GetClickWeapon(-1));
	TestEqual(TEXT("two click weapons"), Miner->GetClickWeaponCount(), 2);

	// A3: one press = one charge, only when one is ready; the right click reaches only the launcher.
	const int32 DebugCharges = Debug->GetCharges();
	const int32 LauncherCharges = Launcher->GetCharges();
	if (!TestTrue(TEXT("both start with charges"), DebugCharges >= 1 && LauncherCharges >= 1))
	{
		return false;
	}
	TestTrue(TEXT("right click places a turret"), Miner->UseClickWeapon(1));
	TestEqual(TEXT("one turret"), CountTurrets(TestWorld.Get()), 1);
	TestEqual(TEXT("launcher spent one charge"), Launcher->GetCharges(), LauncherCharges - 1);
	TestEqual(TEXT("left weapon untouched by the right click"), Debug->GetCharges(), DebugCharges);
	TestTrue(TEXT("left click uses the debug weapon"), Miner->UseClickWeapon(0));
	TestEqual(TEXT("debug weapon spent one charge"), Debug->GetCharges(), DebugCharges - 1);
	TestEqual(TEXT("one use counted"), Debug->GetClickUses(), 1);
	TestEqual(TEXT("still one turret after the left click"), CountTurrets(TestWorld.Get()), 1);
	TestTrue(TEXT("the spent charge recharges"), Debug->IsRecharging());

	for (int32 Press = 1; Press < DebugCharges; ++Press)
	{
		Miner->UseClickWeapon(0);
	}
	TestEqual(TEXT("left weapon empty"), Debug->GetCharges(), 0);
	TestFalse(TEXT("a press without a charge does nothing"), Miner->UseClickWeapon(0));
	TestEqual(TEXT("uses = charges"), Debug->GetClickUses(), DebugCharges);

	// Recharge one at a time like the turret launcher.
	Debug->AdvanceRecharge(Debug->GetRechargeDuration() + 0.01f);
	TestEqual(TEXT("one charge back after one recharge"), Debug->GetCharges(), 1);
	TestTrue(TEXT("a recharged charge can be used"), Miner->UseClickWeapon(0));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRClickWeaponCardFilterTest, "RogueRigs.Weapons.ClickWeapons.CardFilter",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRClickWeaponCardFilterTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(TEXT("RRClickCards"));
	ARRMiner* Miner = SpawnRifleMiner(*this, TestWorld);
	URRUpgradeComponent* Upgrades = Miner ? Miner->GetUpgrades() : nullptr;
	if (!Miner || !TestNotNull(TEXT("upgrade component"), Upgrades))
	{
		return false;
	}
	TArray<FRRWeaponCatalogueEntry>& Catalogue = FMinerAccess::WeaponCatalogueOf(Miner);
	Catalogue.Reset();
	Catalogue.Add({ ARRShotgun::StaticClass(), FText::FromString(TEXT("Shotgun")) });
	Catalogue.Add({ ARRTurretLauncher::StaticClass(), FText::FromString(TEXT("Launcher")) });
	FMinerAccess::MaxWeaponsOf(Miner) = 4;
	FUpgradeAccess::WeaponCardLevelIntervalOf(Upgrades) = 5;
	FUpgradeAccess::MaxNewWeaponCardsPerOfferOf(Upgrades) = 2;
	Upgrades->SetRandomSeed(20261126);

	TestTrue(TEXT("no click weapon owned: the launcher is acquirable"), Miner->CanAcquireWeapon(ARRTurretLauncher::StaticClass()));
	Miner->AddWeapon(ARRDebugClickWeapon::StaticClass());
	StopMinerWeapons(Miner);
	TestTrue(TEXT("one click weapon owned: the launcher is still acquirable"), Miner->CanAcquireWeapon(ARRTurretLauncher::StaticClass()));

	// A4 on the draw: with the click limit reached (here 1, so the launcher, not owned, is a click weapon over the limit), no
	// click-weapon card is drawn while the shotgun card still is.
	FMinerAccess::MaxClickWeaponsOf(Miner) = 1;
	TestFalse(TEXT("click limit reached: the launcher is not acquirable"), Miner->CanAcquireWeapon(ARRTurretLauncher::StaticClass()));
	TestTrue(TEXT("click limit reached: the shotgun is"), Miner->CanAcquireWeapon(ARRShotgun::StaticClass()));
	int32 ClickCards = 0;
	int32 ShotgunCards = 0;
	for (int32 Offer = 0; Offer < 100; ++Offer)
	{
		for (const FRRUpgradeCard& Card : Upgrades->BuildOffer(3, 0.f, 5))
		{
			ClickCards += (Card.IsNewWeapon() && ARRWeapon::IsClickWeaponClass(Card.WeaponClass)) ? 1 : 0;
			ShotgunCards += (Card.IsNewWeapon() && Card.WeaponClass.Get() == ARRShotgun::StaticClass()) ? 1 : 0;
		}
	}
	TestEqual(TEXT("no click-weapon card at the click limit"), ClickCards, 0);
	TestEqual(TEXT("the shotgun card is in every level-5 offer"), ShotgunCards, 100);
	FRRUpgradeCard LauncherCard;
	URRUpgradeComponent::MakeWeaponCard(Catalogue[1], LauncherCard);
	TestFalse(TEXT("a click-weapon card is refused at the click limit"), Upgrades->ApplyUpgrade(LauncherCard));
	FMinerAccess::MaxClickWeaponsOf(Miner) = 2;

	// Default limit 2: a second click weapon is taken, then no third.
	Miner->AddWeapon(ARRTurretLauncher::StaticClass());
	StopMinerWeapons(Miner);
	TestEqual(TEXT("two click weapons owned"), Miner->GetClickWeaponCount(), 2);
	TestFalse(TEXT("a third click weapon cannot be acquired"), Miner->CanAcquireWeapon(ARRDebugClickWeapon::StaticClass()));
	TestTrue(TEXT("the grenade (auto, task-613) stays acquirable at two click weapons"), Miner->CanAcquireWeapon(ARRGrenadeWeapon::StaticClass()));
	const TArray<FRRWeaponCatalogueEntry> Acquirable = Miner->GetAcquirableWeapons();
	TestTrue(TEXT("only the shotgun is acquirable"), Acquirable.Num() == 1 && Acquirable[0].WeaponClass.Get() == ARRShotgun::StaticClass());

	Miner->AddWeapon(ARRShotgun::StaticClass());
	TestEqual(TEXT("four weapons owned"), Miner->GetOwnedWeaponCount(), 4);
	TestEqual(TEXT("nothing acquirable at four"), Miner->GetAcquirableWeapons().Num(), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRClickWeaponRadiusTest, "RogueRigs.Weapons.ClickWeapons.Radius",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRClickWeaponRadiusTest::RunTest(const FString& Parameters)
{
	// A5: a Radius column in WeaponStats.csv, read as a constant at acquisition; 0 on the current weapons.
	for (const TCHAR* Row : { RRTestStats::BurstRifleRow, RRTestStats::ShotgunRow, RRTestStats::TurretLauncherRow })
	{
		TestEqual(*FString::Printf(TEXT("%s Radius 0 (no area)"), Row), RRTestStats::WeaponRow(*this, Row).Radius, 0.f);
	}
	FTestWorld TestWorld(TEXT("RRClickRadius"));
	ARRMiner* Miner = SpawnRifleMiner(*this, TestWorld);
	ARRWeapon* Launcher = Miner ? Miner->AddWeapon(ARRTurretLauncher::StaticClass()) : nullptr;
	if (!TestNotNull(TEXT("launcher added"), Launcher))
	{
		return false;
	}
	TestEqual(TEXT("launcher GetRadius = CSV"), Launcher->GetRadius(), RRTestStats::WeaponRow(*this, RRTestStats::TurretLauncherRow).Radius);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRClickWeaponInputTest, "RogueRigs.Weapons.ClickWeapons.Input",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRClickWeaponInputTest::RunTest(const FString& Parameters)
{
	FTestWorld TestWorld(TEXT("RRClickInput"));
	ARRMiner* Miner = SpawnRifleMiner(*this, TestWorld);
	UClass* ControllerClass = Miner ? LoadTestClass<ARRPlayerController>(*this, PlayerControllerClassPath) : nullptr;
	ARRPlayerController* Controller = ControllerClass ? TestWorld.Spawn<ARRPlayerController>(ControllerClass, Miner->GetActorLocation()) : nullptr;
	if (!TestNotNull(TEXT("BP_RRPlayerController spawned"), Controller))
	{
		return false;
	}
	Controller->Possess(Miner);

	// A2 keys: left click + right trigger, right click + left trigger; the old E and face-button keys are gone.
	const TArray<FKey>& Left = FPlayerControllerAccess::LeftClickWeaponKeysOf(Controller);
	const TArray<FKey>& Right = FPlayerControllerAccess::RightClickWeaponKeysOf(Controller);
	TestTrue(TEXT("left slot: left mouse button"), Left.Contains(EKeys::LeftMouseButton));
	TestTrue(TEXT("left slot: gamepad right trigger"), Left.Contains(EKeys::Gamepad_RightTrigger));
	TestTrue(TEXT("right slot: right mouse button"), Right.Contains(EKeys::RightMouseButton));
	TestTrue(TEXT("right slot: gamepad left trigger"), Right.Contains(EKeys::Gamepad_LeftTrigger));
	TestFalse(TEXT("E no longer bound"), Left.Contains(EKeys::E) || Right.Contains(EKeys::E));
	TestFalse(TEXT("face button bottom no longer bound"), Left.Contains(EKeys::Gamepad_FaceButton_Bottom) || Right.Contains(EKeys::Gamepad_FaceButton_Bottom));
	UInputAction* LeftAction = FPlayerControllerAccess::ClickWeaponActionOf(Controller, 0);
	UInputAction* RightAction = FPlayerControllerAccess::ClickWeaponActionOf(Controller, 1);
	TestTrue(TEXT("two distinct click actions"), LeftAction && RightAction && LeftAction != RightAction);

	// One press per handler: the launcher (first click weapon) answers the left click only.
	ARRTurretLauncher* Launcher = Cast<ARRTurretLauncher>(Miner->AddWeapon(ARRTurretLauncher::StaticClass()));
	if (!TestNotNull(TEXT("launcher added"), Launcher))
	{
		return false;
	}
	StopMinerWeapons(Miner);
	const int32 Charges = Launcher->GetCharges();
	FPlayerControllerAccess::PressRightClick(Controller);
	TestEqual(TEXT("right click: no turret (no second click weapon)"), CountTurrets(TestWorld.Get()), 0);
	FPlayerControllerAccess::PressLeftClick(Controller);
	TestEqual(TEXT("left click: one turret"), CountTurrets(TestWorld.Get()), 1);
	TestEqual(TEXT("left click: one charge spent"), Launcher->GetCharges(), Charges - 1);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
