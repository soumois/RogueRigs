// Rogue Rigs - automation tests of the grenade launcher (RogueRigs.Weapons.GrenadeLauncher.*): CSV row weaker than the grenade, automatic throw stopped by a rock block, smaller radius explosion (robots only, never the miner or the blocks), magazine then reload.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "Enemies/RRChaser.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GAS/RRHealthAttributeSet.h"
#include "Grid/RRArenaGrid.h"
#include "Projectiles/RRGrenadeShell.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Tests/RRTestStatsRows.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRGrenadeLauncher.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRGrenadeLauncherTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Row of the grenade in WeaponStats.csv (the launcher must stay weaker). */
	constexpr const TCHAR* GrenadeRow = TEXT("Grenade");

	/** Rock row 40 of the legacy layout (cells of 200 uu): rock (34, 40), floor from x 35 to 45 (same layout as the grenade tests). */
	const FIntPoint LauncherMinerCell(36, 40);
	const FIntPoint LauncherLandingCell(35, 40);
	const FIntPoint LauncherRockCell(34, 40);

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off, with Health health (it neither moves nor attacks). */
	ARRChaser* SpawnLauncherTestChaser(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation, float Health)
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

	/** Grid, BP_Miner on LauncherMinerCell with its other weapons stopped, stick aim -X (toward the rock), and a native grenade launcher (AddWeapon, crit 0). */
	ARRGrenadeLauncher* SetUpMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, LauncherMinerCell) : nullptr;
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
		ARRGrenadeLauncher* Launcher = Cast<ARRGrenadeLauncher>(OutMiner->AddWeapon(ARRGrenadeLauncher::StaticClass()));
		if (Test.TestNotNull(TEXT("AddWeapon gives a grenade launcher"), Launcher))
		{
			Launcher->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
		}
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

	float LauncherTestHealthOf(const AActor* Actor)
	{
		const UAbilitySystemComponent* ASC = Actor ? UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor) : nullptr;
		return ASC ? ASC->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute()) : -1.f;
	}

	float AmmoOf(const ARRGrenadeLauncher* Launcher)
	{
		return Launcher->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetAmmoAttribute());
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeLauncherAutoThrowTest, "RogueRigs.Weapons.GrenadeLauncher.AutoThrow",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeLauncherAutoThrowTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeLauncherTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::GrenadeLauncherRow);
	const FRRWeaponStatsRow GrenadeStats = RRTestStats::WeaponRow(*this, GrenadeRow);
	TestTrue(TEXT("CSV Radius positive"), Row.Radius > 0.f);
	TestTrue(TEXT("a bit weaker than the grenade: lower Damage"), Row.Damage < GrenadeStats.Damage);
	TestTrue(TEXT("a bit weaker than the grenade: smaller Radius"), Row.Radius < GrenadeStats.Radius);
	TestFalse(TEXT("auto weapon, not a click weapon"), ARRWeapon::IsClickWeaponClass(ARRGrenadeLauncher::StaticClass()));
	TestEqual(TEXT("display name from the CSV"), ARRWeapon::GetClassDisplayName(ARRGrenadeLauncher::StaticClass()).ToString(), Row.DisplayName);

	FTestWorld TestWorld(TEXT("RRGrenadeLauncherAutoThrow"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRGrenadeLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	TestEqual(TEXT("radius = CSV"), Launcher->GetRadius(), Row.Radius);
	TestEqual(TEXT("range = CSV"), Launcher->GetRange(), Row.Range);
	TestTrue(TEXT("fires on its own"), Launcher->GetAutoFireComponent()->IsFiring());
	TestTrue(TEXT("layout: rock west of the landing cell"), Grid->IsBlockCell(LauncherRockCell));

	// Stick aim, no cursor: the aimed spot is Range ahead (-X), but the rock 300 uu away stops the throw just in front of it.
	FVector Start, Landing;
	bool bStopped = false;
	if (!TestTrue(TEXT("throw computed"), Launcher->ComputeThrow(Start, Landing, bStopped)))
	{
		return false;
	}
	TestTrue(TEXT("stopped by the rock block"), bStopped);
	TestEqual(TEXT("lands on the floor cell before the rock"), Grid->GetCellAtWorld(Landing), LauncherLandingCell);
	TestTrue(TEXT("never beyond Range"), FVector::Dist2D(Miner->GetActorLocation(), Landing) <= Row.Range + 1.f);

	// A robot within Radius, one between the launcher Radius and the grenade Radius (smaller blast), one far away.
	const float Health = 10000.f;
	const FVector FloorLanding(Landing.X, Landing.Y, Grid->GetCellCenter(LauncherLandingCell.X, LauncherLandingCell.Y).Z);
	const float BetweenRadii = 0.5f * (Row.Radius + GrenadeStats.Radius);
	ARRChaser* Near = SpawnLauncherTestChaser(*this, TestWorld, FloorLanding + FVector(0.f, 0.6f * Row.Radius, 0.f), Health);
	ARRChaser* Between = SpawnLauncherTestChaser(*this, TestWorld, FloorLanding + FVector(0.f, -BetweenRadii, 0.f), Health);
	if (!Near || !Between)
	{
		return false;
	}
	FHits NearHits, BetweenHits;
	Record(Near, NearHits);
	Record(Between, BetweenHits);
	const float RockHealth = Grid->GetCellHealth(LauncherRockCell);
	const float MinerHealth = LauncherTestHealthOf(Miner);

	// A1: the first auto-fire shot is due at once: one tick throws one grenade, one round spent.
	TestWorld.Tick();
	TestEqual(TEXT("one grenade thrown by itself"), Launcher->GetThrowCount(), 1);
	TestEqual(TEXT("one round spent"), AmmoOf(Launcher), Row.MagazineSize - 1.f, 1e-3f);
	ARRGrenadeShell* Shell = Launcher->GetLastGrenade();
	if (!TestNotNull(TEXT("grenade in flight"), Shell))
	{
		return false;
	}
	TestEqual(TEXT("launched grenade carries the CSV Radius"), Shell->GetRadius(), Row.Radius);
	TestEqual(TEXT("flies to the computed landing"), Grid->GetCellAtWorld(Shell->GetLanding()), LauncherLandingCell);
	TestTrue(TEXT("visible arc: mid flight well above both ends"), Shell->GetFlightPoint(0.5f).Z > FMath::Max(Shell->GetStart().Z, Shell->GetLanding().Z) + 100.f);
	TestEqual(TEXT("no hit before landing"), NearHits.Count, 0);

	const int32 Frames = FMath::CeilToInt32(Shell->GetFlightTime() / FrameSeconds) + 2;
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNull(TEXT("grenade exploded"), Launcher->GetLastGrenade());
	TestEqual(TEXT("no second grenade yet (FireRate)"), Launcher->GetThrowCount(), 1);
	// A2: grenade explosion rules at the launcher's own Damage and Radius.
	TestEqual(TEXT("robot within Radius hit once"), NearHits.Count, 1);
	TestEqual(TEXT("CSV Damage of the launcher"), NearHits.LastDamage, Row.Damage, 1e-3f);
	TestEqual(TEXT("robot beyond the launcher Radius (inside the grenade one) not hit"), BetweenHits.Count, 0);
	TestEqual(TEXT("rock block intact"), Grid->GetCellHealth(LauncherRockCell), RockHealth);
	TestTrue(TEXT("rock still a block"), Grid->IsBlockCell(LauncherRockCell));
	TestEqual(TEXT("miner untouched"), LauncherTestHealthOf(Miner), MinerHealth);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeLauncherMagazineTest, "RogueRigs.Weapons.GrenadeLauncher.Magazine",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeLauncherMagazineTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeLauncherTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::GrenadeLauncherRow);
	if (!TestTrue(TEXT("scenario: positive FireRate, magazine and reload"), Row.FireRate > 0.f && Row.MagazineSize >= 1.f && Row.ReloadTime > 0.f))
	{
		return false;
	}
	FTestWorld TestWorld(TEXT("RRGrenadeLauncherMagazine"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRGrenadeLauncher* Launcher = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Launcher)
	{
		return false;
	}
	const int32 Magazine = FMath::RoundToInt32(Row.MagazineSize);
	const float Period = 1.f / Row.FireRate;
	auto TickFor = [&TestWorld](float Seconds)
	{
		const int32 Frames = FMath::CeilToInt32(Seconds / FrameSeconds);
		for (int32 Frame = 0; Frame < Frames; ++Frame)
		{
			TestWorld.Tick();
		}
	};

	// A3: the magazine is thrown one grenade per period, then the reload starts.
	TickFor((Magazine - 1) * Period + 0.5f * Period);
	TestEqual(TEXT("the whole magazine thrown"), Launcher->GetThrowCount(), Magazine);
	TestTrue(TEXT("reloading once empty"), Launcher->GetAutoFireComponent()->IsReloading());
	TestEqual(TEXT("reload = CSV ReloadTime"), Launcher->GetAutoFireComponent()->GetReloadDuration(), Row.ReloadTime, 1e-3f);

	// No throw during the reload; the next one right after it.
	const float ReloadLeft = Launcher->GetAutoFireComponent()->GetReloadTimeRemaining();
	TickFor(ReloadLeft - 0.2f);
	TestEqual(TEXT("no throw while reloading"), Launcher->GetThrowCount(), Magazine);
	TickFor(0.4f);
	TestFalse(TEXT("reload over"), Launcher->GetAutoFireComponent()->IsReloading());
	TestEqual(TEXT("throws again after the reload"), Launcher->GetThrowCount(), Magazine + 1);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
