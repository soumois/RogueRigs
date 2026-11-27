// Rogue Rigs - automation tests of the arc turret (RogueRigs.Turret.Arc.*): CSV row and launcher rules, area pulse on every robot within Radius in grid line of sight, crit per robot.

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
#include "Weapons/RRArcTurret.h"
#include "Weapons/RRArcTurretLauncher.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRArcTurretTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Rock row 40 of the legacy layout (cells of 200 uu): rock (34, 40), floor from x 35 to 45; row 41 floor from x 32 to 45. */
	const FIntPoint MinerCell(36, 40);
	const FIntPoint TurretCell(35, 40);
	const FIntPoint ArcRockCell(34, 40);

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

	/** Grid, BP_Miner on MinerCell with its weapons stopped, stick aim -X, and a native arc turret launcher (AddWeapon). */
	ARRArcTurretLauncher* SetUpMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, MinerCell) : nullptr;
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
		OutMiner->ApplyStickAimInput(FVector2D(0.f, -1.f));
		ARRArcTurretLauncher* Launcher = Cast<ARRArcTurretLauncher>(OutMiner->AddWeapon(ARRArcTurretLauncher::StaticClass()));
		Test.TestNotNull(TEXT("AddWeapon gives an arc turret launcher"), Launcher);
		return Launcher;
	}

	/** Hits and last damage of one robot. */
	struct FHits
	{
		int32 Count = 0;
		float LastDamage = 0.f;
		bool bLastCritical = false;
	};

	void Record(ARRChaser* Chaser, FHits& Hits)
	{
		Chaser->GetHealthSet()->OnDamageReceived.AddLambda([&Hits](float Damage, bool bCritical, float)
		{
			++Hits.Count;
			Hits.LastDamage = Damage;
			Hits.bLastCritical = bCritical;
		});
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArcTurretLauncherTest, "RogueRigs.Turret.Arc.Launcher",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRArcTurretLauncherTest::RunTest(const FString& Parameters)
{
	using namespace RRArcTurretTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::ArcTurretRow);
	TestTrue(TEXT("CSV Radius positive"), Row.Radius > 0.f);
	TestTrue(TEXT("arc turret launcher is a click weapon"), ARRWeapon::IsClickWeaponClass(ARRArcTurretLauncher::StaticClass()));

	FTestWorld TestWorld(TEXT("RRArcTurretLauncher"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRArcTurretLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	TestNull(TEXT("FindTurretLauncher skips the arc launcher"), Miner->FindTurretLauncher());
	TestEqual(TEXT("charges = CSV MagazineSize"), Launcher->GetMaxCharges(), FMath::RoundToInt32(Row.MagazineSize));
	TestEqual(TEXT("radius = CSV"), Launcher->GetRadius(), Row.Radius);
	TestEqual(TEXT("turret lifetime = CSV"), Launcher->GetTurretLifetime(), Row.TurretLifetime);

	ARRArcTurret* Turret = Cast<ARRArcTurret>(Launcher->TryPlaceTurret());
	if (!TestNotNull(TEXT("the click places an arc turret"), Turret))
	{
		return false;
	}
	TestEqual(TEXT("turret on the aimed cell"), Grid->GetCellAtWorld(Turret->GetActorLocation()), TurretCell);
	TestEqual(TEXT("one charge spent"), Launcher->GetCharges(), FMath::RoundToInt32(Row.MagazineSize) - 1);
	TestTrue(TEXT("recharging"), Launcher->IsRecharging());
	TestEqual(TEXT("reach = CSV Radius"), Turret->GetRange(), Row.Radius);
	TestEqual(TEXT("damage copied"), Turret->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute()), Row.Damage);
	TestEqual(TEXT("lifetime copied"), Turret->GetLifetime(), Row.TurretLifetime);
	TestFalse(TEXT("no actor collision (invincible, never blocks)"), Turret->GetActorEnableCollision());
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArcTurretPulseTest, "RogueRigs.Turret.Arc.Pulse",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRArcTurretPulseTest::RunTest(const FString& Parameters)
{
	using namespace RRArcTurretTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::ArcTurretRow);
	FTestWorld TestWorld(TEXT("RRArcTurretPulse"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRArcTurretLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	Launcher->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
	ARRArcTurret* Turret = Cast<ARRArcTurret>(Launcher->TryPlaceTurret());
	if (!TestNotNull(TEXT("arc turret placed"), Turret))
	{
		return false;
	}
	const FVector Base = Turret->GetActorLocation();
	TestEqual(TEXT("layout: turret east of the rock"), Grid->GetCellAtWorld(Base), TurretCell);
	TestTrue(TEXT("layout: rock west of the turret"), Grid->IsBlockCell(ArcRockCell));

	// Two robots in reach (200 uu east, 200 uu north), one in reach but behind the rock block (278 uu, the line crosses the rock
	// cell), one beyond Radius (Radius + 100 east).
	const float Health = 10000.f;
	const FVector Behind = Base + FVector(-250.f, 120.f, 0.f);
	ARRChaser* East = SpawnFrozenChaser(*this, TestWorld, Base + FVector(200.f, 0.f, 0.f), Health);
	ARRChaser* North = SpawnFrozenChaser(*this, TestWorld, Base + FVector(0.f, 200.f, 0.f), Health);
	ARRChaser* Hidden = SpawnFrozenChaser(*this, TestWorld, Behind, Health);
	ARRChaser* Far = SpawnFrozenChaser(*this, TestWorld, Base + FVector(Row.Radius + 100.f, 0.f, 0.f), Health);
	if (!East || !North || !Hidden || !Far)
	{
		return false;
	}
	TestTrue(TEXT("layout: the hidden robot is within Radius"), FVector::Dist2D(Base, Behind) < Row.Radius);
	TestFalse(TEXT("layout: the rock blocks the line to the hidden robot"), Grid->HasLineOfSight(Turret->GetTargetingOrigin(), Hidden->GetActorLocation()));
	TestEqual(TEXT("pulse targets: the two robots in sight and in reach"), Turret->FindPulseTargets().Num(), 2);

	FHits EastHits, NorthHits, HiddenHits, FarHits;
	Record(East, EastHits);
	Record(North, NorthHits);
	Record(Hidden, HiddenHits);
	Record(Far, FarHits);

	// One second: the first pulse in the lock frame, then one every 1 / FireRate (one frame of tolerance).
	constexpr int32 Frames = 60;
	const double Elapsed = (Frames - 1) * static_cast<double>(FrameSeconds);
	const int32 MinPulses = FMath::FloorToInt32((Elapsed - FrameSeconds) * Row.FireRate) + 1;
	const int32 MaxPulses = FMath::FloorToInt32((Elapsed + FrameSeconds) * Row.FireRate) + 1;
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		TestWorld.Tick();
	}
	const int32 Pulses = Turret->GetPulseCount();
	AddInfo(FString::Printf(TEXT("%d pulses in 1 s (CSV FireRate %g), hits east %d north %d hidden %d far %d"), Pulses, Row.FireRate,
		EastHits.Count, NorthHits.Count, HiddenHits.Count, FarHits.Count));
	TestTrue(FString::Printf(TEXT("%d to %d pulses in 1 s (%d)"), MinPulses, MaxPulses, Pulses), Pulses >= MinPulses && Pulses <= MaxPulses);
	TestEqual(TEXT("east robot hit by every pulse"), EastHits.Count, Pulses);
	TestEqual(TEXT("north robot hit by every pulse"), NorthHits.Count, Pulses);
	TestEqual(TEXT("robot behind the rock never hit"), HiddenHits.Count, 0);
	TestEqual(TEXT("robot beyond Radius never hit"), FarHits.Count, 0);
	TestEqual(TEXT("CSV Damage per pulse"), EastHits.LastDamage, Row.Damage, 1e-3f);
	TestEqual(TEXT("two hits per pulse"), Turret->GetPulseHitCount(), 2 * Pulses);

	// Crit per robot: CritChance 1 on a new turret -> every hit critical at Damage x CritDamage.
	Launcher->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 1.f);
	Turret->Destroy();
	Launcher->AdvanceRecharge(Launcher->GetRechargeDuration() + 0.1f);
	ARRArcTurret* CritTurret = Cast<ARRArcTurret>(Launcher->TryPlaceTurret());
	if (!TestNotNull(TEXT("second arc turret placed"), CritTurret))
	{
		return false;
	}
	FHits CritHits;
	Record(North, CritHits);
	TestWorld.Tick();
	TestTrue(TEXT("crit turret pulsed"), CritHits.Count >= 1);
	TestTrue(TEXT("hit is critical"), CritHits.bLastCritical);
	TestEqual(TEXT("critical damage = Damage x CritDamage"), CritHits.LastDamage, Row.Damage * Row.CritDamage, 1e-2f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArcTurretOrbFlashTest, "RogueRigs.Turret.Arc.OrbFlash",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

/** task-609-03: the orb flash rises to the peak over the first fifth of its length, falls back to 0 at its end, 0 outside. */
bool FRRArcTurretOrbFlashTest::RunTest(const FString& Parameters)
{
	const float D = 0.15f;
	const float Rise = D * ARRArcTurret::OrbFlashRiseFraction;
	TestEqual(TEXT("0 before the pulse"), ARRArcTurret::OrbFlashAlpha(-0.01f, D), 0.f);
	TestEqual(TEXT("0 at the pulse"), ARRArcTurret::OrbFlashAlpha(0.f, D), 0.f);
	TestEqual(TEXT("half way up"), ARRArcTurret::OrbFlashAlpha(Rise * 0.5f, D), 0.5f, 1e-4f);
	TestEqual(TEXT("peak at the end of the rise"), ARRArcTurret::OrbFlashAlpha(Rise, D), 1.f, 1e-4f);
	TestEqual(TEXT("half way down"), ARRArcTurret::OrbFlashAlpha(Rise + (D - Rise) * 0.5f, D), 0.5f, 1e-4f);
	TestEqual(TEXT("0 at the end"), ARRArcTurret::OrbFlashAlpha(D, D), 0.f);
	TestEqual(TEXT("0 after the end"), ARRArcTurret::OrbFlashAlpha(1.f, D), 0.f);
	TestEqual(TEXT("0 without a duration"), ARRArcTurret::OrbFlashAlpha(0.01f, 0.f), 0.f);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
