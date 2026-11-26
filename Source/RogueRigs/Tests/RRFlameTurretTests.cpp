// Rogue Rigs - automation tests of the flame turret (RogueRigs.Turret.Flame.*): CSV row and launcher rules, nearest robot locked, flame cone ticks on every robot inside, none outside, re-lock when the target dies.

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
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRFlameLookComponent.h"
#include "Weapons/RRFlameTurret.h"
#include "Weapons/RRFlameTurretLauncher.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRFlameTurretTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Rock row 40 of the legacy layout (cells of 200 uu): rock (34, 40), floor from x 35 to 45; row 41 floor from x 32 to 45. */
	const FIntPoint MinerCell(36, 40);
	const FIntPoint TurretCell(35, 40);

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off, with Health health (it neither moves nor attacks). */
	ARRChaser* SpawnFrozenChaser(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation, float Health)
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

	/** Grid, BP_Miner on MinerCell with its weapons stopped, stick aim -X, and a native flame turret launcher (AddWeapon). */
	ARRFlameTurretLauncher* SetUpMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, MinerCell) : nullptr;
		if (!OutMiner)
		{
			return nullptr;
		}
		StopMinerWeapons(OutMiner);
		OutMiner->ApplyStickAimInput(FVector2D(0.f, -1.f));
		ARRFlameTurretLauncher* Launcher = Cast<ARRFlameTurretLauncher>(OutMiner->AddWeapon(ARRFlameTurretLauncher::StaticClass()));
		Test.TestNotNull(TEXT("AddWeapon gives a flame turret launcher"), Launcher);
		return Launcher;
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
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlameTurretLauncherTest, "RogueRigs.Turret.Flame.Launcher",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlameTurretLauncherTest::RunTest(const FString& Parameters)
{
	using namespace RRFlameTurretTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::FlameTurretRow);
	TestEqual(TEXT("CSV DisplayName"), Row.DisplayName, FString(TEXT("Flame turret")));
	TestTrue(TEXT("CSV Range positive"), Row.Range > 0.f);
	TestTrue(TEXT("CSV SpreadDeg positive"), Row.SpreadDeg > 0.f);
	TestTrue(TEXT("CSV TurretLifetime positive"), Row.TurretLifetime > 0.f);
	TestTrue(TEXT("flame turret launcher is a click weapon"), ARRWeapon::IsClickWeaponClass(ARRFlameTurretLauncher::StaticClass()));

	FTestWorld TestWorld(TEXT("RRFlameTurretLauncher"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRFlameTurretLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	TestNull(TEXT("FindTurretLauncher skips the flame launcher"), Miner->FindTurretLauncher());
	TestEqual(TEXT("charges = CSV MagazineSize"), Launcher->GetMaxCharges(), FMath::RoundToInt32(Row.MagazineSize));
	TestEqual(TEXT("turret lifetime = CSV"), Launcher->GetTurretLifetime(), Row.TurretLifetime);

	ARRFlameTurret* Turret = Cast<ARRFlameTurret>(Launcher->TryPlaceTurret());
	if (!TestNotNull(TEXT("the click places a flame turret"), Turret))
	{
		return false;
	}
	TestEqual(TEXT("turret on the aimed cell"), Grid->GetCellAtWorld(Turret->GetActorLocation()), TurretCell);
	TestEqual(TEXT("one charge spent"), Launcher->GetCharges(), FMath::RoundToInt32(Row.MagazineSize) - 1);
	TestTrue(TEXT("recharging"), Launcher->IsRecharging());
	TestEqual(TEXT("reach = CSV Range"), Turret->GetRange(), Row.Range);
	TestEqual(TEXT("cone half angle = CSV SpreadDeg"), Turret->GetFlameCone().HalfAngleDeg, Row.SpreadDeg);
	TestEqual(TEXT("damage copied"), Turret->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute()), Row.Damage);
	TestEqual(TEXT("fire rate copied"), Turret->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetFireRateAttribute()), Row.FireRate);
	TestEqual(TEXT("lifetime copied"), Turret->GetLifetime(), Row.TurretLifetime);
	TestTrue(TEXT("life span set"), Turret->GetLifeSpan() > 0.f && Turret->GetLifeSpan() <= Row.TurretLifetime);
	TestFalse(TEXT("no actor collision (invincible, never blocks)"), Turret->GetActorEnableCollision());
	TestNotNull(TEXT("flame look present"), Turret->GetFlameLook());

	// Stats copied at placement: an upgrade of the launcher after placement does not reach the standing turret.
	Launcher->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetDamageAttribute(), Row.Damage * 3.f);
	TestEqual(TEXT("standing turret keeps its damage"), Turret->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute()), Row.Damage);

	// No robot: the flame stays off and no tick is fired.
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestFalse(TEXT("no robot: not spraying"), Turret->IsSpraying());
	TestEqual(TEXT("no robot: no tick"), Turret->GetTickCount(), 0);
	TestEqual(TEXT("no robot: no flame puff"), Turret->GetFlameLook()->GetLivePuffCount(), 0);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlameTurretConeTest, "RogueRigs.Turret.Flame.Cone",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlameTurretConeTest::RunTest(const FString& Parameters)
{
	using namespace RRFlameTurretTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::FlameTurretRow);
	FTestWorld TestWorld(TEXT("RRFlameTurretCone"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRFlameTurretLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	Launcher->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
	ARRFlameTurret* Turret = Cast<ARRFlameTurret>(Launcher->TryPlaceTurret());
	if (!TestNotNull(TEXT("flame turret placed"), Turret))
	{
		return false;
	}
	const FVector Base = Turret->GetActorLocation();

	// Nearest robot 200 uu east (locked); one 300 uu east 40 uu north (inside the cone behind it); one 250 uu north (in lock range,
	// outside the cone); one on the axis beyond the cone reach (Range + 150).
	const float Health = 100000.f;
	ARRChaser* East = SpawnFrozenChaser(*this, TestWorld, Base + FVector(200.f, 0.f, 0.f), Health);
	ARRChaser* Behind = SpawnFrozenChaser(*this, TestWorld, Base + FVector(300.f, 40.f, 0.f), Health);
	ARRChaser* North = SpawnFrozenChaser(*this, TestWorld, Base + FVector(0.f, 250.f, 0.f), Health);
	ARRChaser* Far = SpawnFrozenChaser(*this, TestWorld, Base + FVector(Row.Range + 150.f, 0.f, 0.f), Health);
	if (!East || !Behind || !North || !Far)
	{
		return false;
	}
	FHits EastHits, BehindHits, NorthHits, FarHits;
	Record(East, EastHits);
	Record(Behind, BehindHits);
	Record(North, NorthHits);
	Record(Far, FarHits);

	// One second: the first tick in the lock frame, then one every 1 / FireRate (one frame of tolerance).
	constexpr int32 Frames = 60;
	const double Elapsed = (Frames - 1) * static_cast<double>(FrameSeconds);
	const int32 MinTicks = FMath::FloorToInt32((Elapsed - FrameSeconds) * Row.FireRate) + 1;
	const int32 MaxTicks = FMath::FloorToInt32((Elapsed + FrameSeconds) * Row.FireRate) + 1;
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("locks the nearest robot"), Turret->GetTarget() == East);
	TestTrue(TEXT("spraying while a robot is locked"), Turret->IsSpraying());
	const int32 Ticks = Turret->GetTickCount();
	AddInfo(FString::Printf(TEXT("%d ticks in 1 s (CSV FireRate %g), hits east %d behind %d north %d far %d"), Ticks, Row.FireRate,
		EastHits.Count, BehindHits.Count, NorthHits.Count, FarHits.Count));
	TestTrue(FString::Printf(TEXT("%d to %d ticks in 1 s (%d)"), MinTicks, MaxTicks, Ticks), Ticks >= MinTicks && Ticks <= MaxTicks);
	TestEqual(TEXT("locked robot hit by every tick"), EastHits.Count, Ticks);
	TestEqual(TEXT("robot inside the cone behind it hit by every tick"), BehindHits.Count, Ticks);
	TestEqual(TEXT("robot outside the cone never hit"), NorthHits.Count, 0);
	TestEqual(TEXT("robot beyond the reach never hit"), FarHits.Count, 0);
	TestEqual(TEXT("CSV Damage per tick"), EastHits.LastDamage, Row.Damage, 1e-3f);
	TestEqual(TEXT("two hits per tick"), Turret->GetHitCount(), 2 * Ticks);
	TestTrue(TEXT("flame puffs in flight"), Turret->GetFlameLook()->GetLivePuffCount() > 0);

	// The locked robot gone: the turret locks the nearest remaining robot (north) and turns its cone on it.
	East->Destroy();
	Behind->Destroy();
	const int32 NorthBefore = NorthHits.Count;
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("re-locks the nearest remaining robot"), Turret->GetTarget() == North);
	TestTrue(TEXT("the cone turned on the new target"), NorthHits.Count > NorthBefore);
	TestEqual(TEXT("robot beyond the reach still never hit"), FarHits.Count, 0);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
