// Rogue Rigs - automation tests of the orbit drones (RogueRigs.Weapons.OrbitDrones.*): passive weapon, drones evenly spaced on the orbit following the miner, touch damage at most once per interval per drone, upgrades that change them.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Enemies/RRChaser.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/RRHealthAttributeSet.h"
#include "Grid/RRArenaGrid.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Tests/RRTestStatsRows.h"
#include "Upgrades/RRUpgradeCard.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RROrbitDrones.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RROrbitDronesTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Floor cell of the legacy layout (same scene as the grenade launcher tests). */
	const FIntPoint DronesMinerCell(36, 40);

	/** Protected tunables of the drones. */
	struct FDronesAccess : public ARROrbitDrones
	{
		static float& OrbitPeriodOf(ARROrbitDrones* Drones) { return Drones->*(&FDronesAccess::OrbitPeriod); }
	};

	/** Gathered (stat, target) choices of the upgrade component. */
	struct FChoicesAccess : public URRUpgradeComponent
	{
		static bool HasWeaponChoice(const URRUpgradeComponent* Upgrades, ERRUpgradeStat Stat, const ARRWeapon* Weapon)
		{
			const TArray<FChoice> Choices = (Upgrades->*(&FChoicesAccess::GatherChoices))(TArray<FRRUpgradeCard>());
			return Choices.ContainsByPredicate([Stat, Weapon](const FChoice& Choice)
			{
				return Choice.Stat == Stat && Choice.Target == ERRUpgradeTarget::Weapon && Choice.Weapon == Weapon;
			});
		}
	};

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off, with Health health (it neither moves nor attacks). */
	ARRChaser* SpawnDronesTestChaser(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation, float Health)
	{
		const float HalfHeight = GetDefault<ARRChaser>()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
		const FTransform SpawnTransform(FloorLocation + FVector(0.f, 0.f, HalfHeight + 2.f));
		ARRChaser* Chaser = TestWorld.Get()->SpawnActorDeferred<ARRChaser>(ARRChaser::StaticClass(), SpawnTransform, nullptr, nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Test.TestNotNull(TEXT("chaser spawned"), Chaser))
		{
			return nullptr;
		}
		FEnemyAccess::XPPickupClassOf(Chaser) = ARRTestPickupXP::StaticClass();
		Chaser->FinishSpawning(SpawnTransform);
		Chaser->SetActorTickEnabled(false);
		Chaser->GetCharacterMovement()->SetComponentTickEnabled(false);
		UAbilitySystemComponent* ASC = Chaser->GetAbilitySystemComponent();
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetMaxHealthAttribute(), Health);
		ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetHealthAttribute(), Health);
		return Chaser;
	}

	/** Grid, BP_Miner on DronesMinerCell with its other weapons stopped, and native orbit drones (AddWeapon, crit 0). */
	ARROrbitDrones* SetUpMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, DronesMinerCell) : nullptr;
		if (!OutMiner)
		{
			return nullptr;
		}
		for (ARRWeapon* Weapon : OutMiner->GetWeapons())
		{
			if (IsValid(Weapon))
			{
				Weapon->GetAutoFireComponent()->StopFiring();
			}
		}
		ARROrbitDrones* Drones = Cast<ARROrbitDrones>(OutMiner->AddWeapon(ARROrbitDrones::StaticClass()));
		if (Test.TestNotNull(TEXT("AddWeapon gives orbit drones"), Drones))
		{
			Drones->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
		}
		return Drones;
	}

	/** Hits and last damage of one robot. */
	struct FHits
	{
		int32 Count = 0;
		float LastDamage = 0.f;
	};

	void Record(ARRChaser* Chaser, FHits& Hits)
	{
		Chaser->GetHealthSet()->OnDamageReceived.AddLambda([&Hits](float Damage, bool, float)
		{
			++Hits.Count;
			Hits.LastDamage = Damage;
		});
	}

	void TickFor(const FTestWorld& TestWorld, float Seconds)
	{
		const int32 Frames = FMath::CeilToInt32(Seconds / FrameSeconds - 1e-3f);
		for (int32 Frame = 0; Frame < Frames; ++Frame)
		{
			TestWorld.Tick();
		}
	}

	/** Floor point under the miner axis. */
	FVector MinerFloor(const ARRMiner* Miner)
	{
		const UCapsuleComponent* Capsule = Miner->GetCapsuleComponent();
		return Capsule->GetComponentLocation() - FVector(0.f, 0.f, Capsule->GetScaledCapsuleHalfHeight());
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROrbitDronesOrbitTest, "RogueRigs.Weapons.OrbitDrones.Orbit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROrbitDronesOrbitTest::RunTest(const FString& Parameters)
{
	using namespace RROrbitDronesTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::OrbitDronesRow);
	TestEqual(TEXT("3 drones (CSV MagazineSize)"), Row.MagazineSize, 3.f);
	TestTrue(TEXT("orbit radius (CSV Radius) positive"), Row.Radius > 0.f);
	TestFalse(TEXT("passive, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARROrbitDrones::StaticClass()));
	TestEqual(TEXT("display name from the CSV"), ARRWeapon::GetClassDisplayName(ARROrbitDrones::StaticClass()).ToString(), Row.DisplayName);

	FTestWorld TestWorld(TEXT("RROrbitDronesOrbit"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARROrbitDrones* Drones = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Drones)
	{
		return false;
	}
	TestFalse(TEXT("never fires"), Drones->GetAutoFireComponent()->IsFiring());
	TestEqual(TEXT("3 drones"), Drones->GetDroneCount(), 3);
	TestEqual(TEXT("orbit radius = CSV Radius"), Drones->GetOrbitRadius(), Row.Radius);
	TestEqual(TEXT("hit interval = 1 / FireRate"), Drones->GetHitInterval(), 1.f / Row.FireRate, 1e-4f);
	TestEqual(TEXT("HUD ammo full: drones / drones"), Drones->GetRounds(), 3);
	TestTrue(TEXT("drones fly above the rock blocks"), Drones->GetDroneHeight() > Grid->GetBlockHeight());

	auto CheckRing = [this, Drones, Miner](const TCHAR* When)
	{
		const FVector Axis = Miner->GetCapsuleComponent()->GetComponentLocation();
		const int32 Count = Drones->GetDroneCount();
		for (int32 Index = 0; Index < Count; ++Index)
		{
			const FVector A = Drones->GetDroneLocation(Index);
			const FVector B = Drones->GetDroneLocation((Index + 1) % Count);
			TestEqual(FString::Printf(TEXT("%s: drone %d on the orbit radius"), When, Index), static_cast<float>(FVector::Dist2D(A, Axis)), Drones->GetOrbitRadius(), 0.5f);
			const float Gap = FMath::RadiansToDegrees(FMath::Acos(FVector::DotProduct((A - Axis).GetSafeNormal2D(), (B - Axis).GetSafeNormal2D())));
			TestEqual(FString::Printf(TEXT("%s: drone %d evenly spaced"), When, Index), Gap, 360.f / Count, 0.5f);
		}
	};

	TestWorld.Tick();
	CheckRing(TEXT("start"));

	// One turn every OrbitPeriod: a quarter period turns the ring by 90 degrees.
	const float StartAngle = Drones->GetOrbitAngleDeg();
	const int32 QuarterFrames = FMath::RoundToInt32(0.25f * Drones->GetOrbitPeriod() / FrameSeconds);
	for (int32 Frame = 0; Frame < QuarterFrames; ++Frame)
	{
		TestWorld.Tick();
	}
	const float Turned = FMath::Fmod(Drones->GetOrbitAngleDeg() - StartAngle + 360.f, 360.f);
	TestEqual(TEXT("a quarter period turns the ring a quarter"), Turned, 90.f, 1.f);

	// Following the miner: moved, the ring is around his new place on the next frame.
	Miner->SetActorLocation(Miner->GetActorLocation() + FVector(150.f, 60.f, 0.f), false, nullptr, ETeleportType::TeleportPhysics);
	TestWorld.Tick();
	CheckRing(TEXT("after the miner moved"));

	// Magazine-size upgrade: one more drone, still evenly spaced, HUD ammo follows.
	UAbilitySystemComponent* ASC = Drones->GetAbilitySystemComponent();
	ASC->SetNumericAttributeBase(URRWeaponAttributeSet::GetMagazineSizeAttribute(), 4.f);
	TestWorld.Tick();
	TestEqual(TEXT("4 drones after a magazine-size upgrade"), Drones->GetDroneCount(), 4);
	TestEqual(TEXT("HUD ammo 4"), Drones->GetRounds(), 4);
	CheckRing(TEXT("4 drones"));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROrbitDronesTouchTest, "RogueRigs.Weapons.OrbitDrones.Touch",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROrbitDronesTouchTest::RunTest(const FString& Parameters)
{
	using namespace RROrbitDronesTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::OrbitDronesRow);
	FTestWorld TestWorld(TEXT("RROrbitDronesTouch"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARROrbitDrones* Drones = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Drones)
	{
		return false;
	}
	// Ring held still: drone 0 stays on the miner's +X side.
	FDronesAccess::OrbitPeriodOf(Drones) = 1.0e7f;
	const FVector Floor = MinerFloor(Miner);
	const float Health = 100000.f;
	ARRChaser* Touched = SpawnDronesTestChaser(*this, TestWorld, Floor + FVector(Drones->GetOrbitRadius(), 0.f, 0.f), Health);
	// On the orbit circle halfway between drones 0 and 1: no drone touches it while the ring is still.
	ARRChaser* Between = SpawnDronesTestChaser(*this, TestWorld, Floor + Drones->GetOrbitRadius() * FVector(0.5f, 0.866f, 0.f), Health);
	// Inside the ring, at the miner's feet: never touched.
	ARRChaser* Inside = SpawnDronesTestChaser(*this, TestWorld, Floor + FVector(-40.f, -40.f, 0.f), Health);
	if (!Touched || !Between || !Inside)
	{
		return false;
	}
	FHits TouchedHits, BetweenHits, InsideHits;
	Record(Touched, TouchedHits);
	Record(Between, BetweenHits);
	Record(Inside, InsideHits);

	// A2: a touch deals the CSV Damage at once, then at most once per hit interval.
	TestWorld.Tick();
	TestEqual(TEXT("touched robot hit at once"), TouchedHits.Count, 1);
	TestEqual(TEXT("CSV Damage per touch"), TouchedHits.LastDamage, Row.Damage, 1e-3f);
	const float Interval = Drones->GetHitInterval();
	TickFor(TestWorld, Interval - 2.f * FrameSeconds);
	TestEqual(TEXT("no second hit within the interval"), TouchedHits.Count, 1);
	TickFor(TestWorld, 3.f * FrameSeconds);
	TestEqual(TEXT("second hit once the interval passed"), TouchedHits.Count, 2);
	TickFor(TestWorld, 2.f * Interval);
	TestEqual(TEXT("one hit per interval"), TouchedHits.Count, 4);
	TestEqual(TEXT("robot between two drones not hit"), BetweenHits.Count, 0);
	TestEqual(TEXT("robot inside the ring not hit"), InsideHits.Count, 0);
	TestEqual(TEXT("hit count"), Drones->GetHitCount(), 4);

	// A FireRate upgrade shortens the interval.
	UAbilitySystemComponent* ASC = Drones->GetAbilitySystemComponent();
	ASC->SetNumericAttributeBase(URRWeaponAttributeSet::GetFireRateAttribute(), 2.f * Row.FireRate);
	TestEqual(TEXT("doubled FireRate halves the interval"), Drones->GetHitInterval(), 0.5f / Row.FireRate, 1e-4f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROrbitDronesTurnTest, "RogueRigs.Weapons.OrbitDrones.Turn",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROrbitDronesTurnTest::RunTest(const FString& Parameters)
{
	using namespace RROrbitDronesTests;

	FTestWorld TestWorld(TEXT("RROrbitDronesTurn"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARROrbitDrones* Drones = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Drones)
	{
		return false;
	}
	TestWorld.Tick();
	// A robot on the orbit circle, away from every drone now: during one full turn each of the 3 drones passes over it once,
	// and its pass is shorter than the hit interval, so it takes exactly 3 hits, one per drone.
	const FVector Axis = Miner->GetCapsuleComponent()->GetComponentLocation();
	const float Angle = FMath::DegreesToRadians(Drones->GetOrbitAngleDeg() + 60.f);
	const FVector Floor = MinerFloor(Miner);
	ARRChaser* Robot = SpawnDronesTestChaser(*this, TestWorld,
		FVector(Axis.X, Axis.Y, Floor.Z) + Drones->GetOrbitRadius() * FVector(FMath::Cos(Angle), FMath::Sin(Angle), 0.f), 100000.f);
	if (!Robot)
	{
		return false;
	}
	FHits Hits;
	Record(Robot, Hits);
	TickFor(TestWorld, Drones->GetOrbitPeriod());
	TestEqual(TEXT("one hit per drone per turn"), Hits.Count, 3);

	// Ax3: targeted cards only for the stats that change the drones; all-weapons cards still apply.
	TestTrue(TEXT("damage targeted card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::Damage, Drones));
	TestTrue(TEXT("fire rate targeted card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::FireRate, Drones));
	TestTrue(TEXT("crit chance targeted card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::CritChance, Drones));
	TestFalse(TEXT("no reload targeted card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::ReloadSpeed, Drones));
	TestFalse(TEXT("no pierce targeted card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::Pierce, Drones));
	for (ARRWeapon* Weapon : Miner->GetWeapons())
	{
		if (IsValid(Weapon) && Weapon != Drones)
		{
			TestTrue(TEXT("other weapons keep their reload card"), FChoicesAccess::HasWeaponChoice(Miner->GetUpgrades(), ERRUpgradeStat::ReloadSpeed, Weapon));
		}
	}
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
