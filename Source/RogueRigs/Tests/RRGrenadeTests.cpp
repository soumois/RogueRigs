// Rogue Rigs - automation tests of the grenade (RogueRigs.Weapons.Grenade.*): CSV row, automatic throw (task-613) stopped by a rock block, magazine then reload, arc flight, radius explosion on robots (crit), never the miner or the blocks, barrels hit, visual tumble in flight.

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
#include "Weapons/RRGrenadeWeapon.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRGrenadeTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Row of WeaponStats.csv. */
	constexpr const TCHAR* GrenadeRow = TEXT("Grenade");

	/** Rock row 40 of the legacy layout (cells of 200 uu): rock (34, 40), floor from x 35 to 45 (same layout as the arc turret tests). */
	const FIntPoint GrenadeMinerCell(36, 40);
	const FIntPoint GrenadeLandingCell(35, 40);
	const FIntPoint ThrowRockCell(34, 40);

	/** Single barrel of arena_m1 with open floor to its west. */
	const FIntPoint GrenadeBarrelCell(43, 6);
	const FIntPoint GrenadeBesideBarrelCell(42, 6);

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off, with Health health (it neither moves nor attacks). */
	ARRChaser* SpawnGrenadeTestChaser(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& FloorLocation, float Health)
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

	/** Grid, BP_Miner on GrenadeMinerCell with its weapons stopped, stick aim -X (toward the rock), and a native grenade (AddWeapon). */
	ARRGrenadeWeapon* SetUpMiner(FAutomationTestBase& Test, const FTestWorld& TestWorld, ARRArenaGrid*& OutGrid, ARRMiner*& OutMiner)
	{
		OutGrid = SpawnGrid(Test, TestWorld);
		OutMiner = OutGrid ? SpawnMiner(Test, TestWorld, OutGrid, GrenadeMinerCell) : nullptr;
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
		ARRGrenadeWeapon* Grenade = Cast<ARRGrenadeWeapon>(OutMiner->AddWeapon(ARRGrenadeWeapon::StaticClass()));
		Test.TestNotNull(TEXT("AddWeapon gives a grenade"), Grenade);
		return Grenade;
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

	float GrenadeTestHealthOf(const AActor* Actor)
	{
		const UAbilitySystemComponent* ASC = Actor ? UAbilitySystemGlobals::GetAbilitySystemComponentFromActor(Actor) : nullptr;
		return ASC ? ASC->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute()) : -1.f;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeThrowTest, "RogueRigs.Weapons.Grenade.Throw",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeThrowTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, GrenadeRow);
	TestTrue(TEXT("CSV Radius positive"), Row.Radius > 0.f);
	TestFalse(TEXT("grenade is an auto weapon, not a click weapon (task-613)"), ARRWeapon::IsClickWeaponClass(ARRGrenadeWeapon::StaticClass()));
	TestEqual(TEXT("display name from the CSV"), ARRWeapon::GetClassDisplayName(ARRGrenadeWeapon::StaticClass()).ToString(), Row.DisplayName);

	FTestWorld TestWorld(TEXT("RRGrenadeThrow"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRGrenadeWeapon* Grenade = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Grenade)
	{
		return false;
	}
	TestTrue(TEXT("fires on its own"), Grenade->GetAutoFireComponent()->IsFiring());
	TestEqual(TEXT("radius = CSV"), Grenade->GetRadius(), Row.Radius);
	TestEqual(TEXT("range = CSV"), Grenade->GetRange(), Row.Range);
	TestTrue(TEXT("layout: rock west of the landing cell"), Grid->IsBlockCell(ThrowRockCell));
	Grenade->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);

	// Stick aim, no cursor: the aimed spot is Range ahead (-X), but the rock 300 uu away stops the throw just in front of it.
	FVector Start, Landing;
	bool bStopped = false;
	if (!TestTrue(TEXT("throw computed"), Grenade->ComputeThrow(Start, Landing, bStopped)))
	{
		return false;
	}
	TestTrue(TEXT("stopped by the rock block"), bStopped);
	TestEqual(TEXT("lands on the floor cell before the rock"), Grid->GetCellAtWorld(Landing), GrenadeLandingCell);
	TestTrue(TEXT("never beyond Range"), FVector::Dist2D(Miner->GetActorLocation(), Landing) <= Row.Range + 1.f);

	// A robot beside the landing point and one beyond Radius; the rock block must stay whole.
	const float Health = 10000.f;
	const FVector FloorLanding(Landing.X, Landing.Y, Grid->GetCellCenter(GrenadeLandingCell.X, GrenadeLandingCell.Y).Z);
	ARRChaser* Near = SpawnGrenadeTestChaser(*this, TestWorld, FloorLanding + FVector(0.f, 120.f, 0.f), Health);
	ARRChaser* Far = SpawnGrenadeTestChaser(*this, TestWorld, FloorLanding + FVector(0.f, Row.Radius + 120.f, 0.f), Health);
	if (!Near || !Far)
	{
		return false;
	}
	FHits NearHits, FarHits;
	Record(Near, NearHits);
	Record(Far, FarHits);
	const float RockHealth = Grid->GetCellHealth(ThrowRockCell);
	const float MinerHealth = GrenadeTestHealthOf(Miner);

	// The first auto-fire shot is due at once: one tick throws one grenade with no click, one round spent.
	TestWorld.Tick();
	TestEqual(TEXT("one grenade thrown by itself"), Grenade->GetThrowCount(), 1);
	TestEqual(TEXT("one round spent"), Grenade->GetAbilitySystemComponent()->GetNumericAttribute(URRWeaponAttributeSet::GetAmmoAttribute()),
		Row.MagazineSize - 1.f, 1e-3f);
	ARRGrenadeShell* Shell = Grenade->GetLastGrenade();
	if (!TestNotNull(TEXT("grenade in flight"), Shell))
	{
		return false;
	}
	const float FlightTime = Shell->GetFlightTime();
	TestTrue(TEXT("flight time positive"), FlightTime > 0.f);
	TestTrue(TEXT("visible arc: mid flight well above both ends"), Shell->GetFlightPoint(0.5f).Z > FMath::Max(Shell->GetStart().Z, Shell->GetLanding().Z) + 100.f);
	TestEqual(TEXT("no hit before landing"), NearHits.Count, 0);

	const int32 Frames = FMath::CeilToInt32(FlightTime / FrameSeconds) + 2;
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNull(TEXT("grenade exploded"), Grenade->GetLastGrenade());
	TestEqual(TEXT("robot within Radius hit once"), NearHits.Count, 1);
	TestEqual(TEXT("CSV Damage"), NearHits.LastDamage, Row.Damage, 1e-3f);
	TestEqual(TEXT("robot beyond Radius not hit"), FarHits.Count, 0);
	TestEqual(TEXT("rock block intact"), Grid->GetCellHealth(ThrowRockCell), RockHealth);
	TestTrue(TEXT("rock still a block"), Grid->IsBlockCell(ThrowRockCell));
	TestEqual(TEXT("miner untouched"), GrenadeTestHealthOf(Miner), MinerHealth);

	// Magazine then reload (CSV MagazineSize, ReloadTime): no throw while reloading, the next one right after it.
	URRAutoFireComponent* AutoFire = Grenade->GetAutoFireComponent();
	const int32 Magazine = FMath::RoundToInt32(Row.MagazineSize);
	const float Period = Row.FireRate > 0.f ? 1.f / Row.FireRate : 0.f;
	for (int32 Frame = 0, Max = FMath::CeilToInt32(FMath::Max((Magazine - 1) * Period, 0.f) / FrameSeconds) + 2; Frame < Max; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("the whole magazine thrown"), Grenade->GetThrowCount(), Magazine);
	TestTrue(TEXT("reloading once empty"), AutoFire->IsReloading());
	TestEqual(TEXT("reload = CSV ReloadTime"), AutoFire->GetReloadDuration(), Row.ReloadTime, 1e-3f);
	const float ReloadLeft = AutoFire->GetReloadTimeRemaining();
	for (int32 Frame = 0, Max = FMath::CeilToInt32((ReloadLeft - 0.2f) / FrameSeconds); Frame < Max; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("no throw while reloading"), Grenade->GetThrowCount(), Magazine);
	for (int32 Frame = 0, Max = FMath::CeilToInt32(0.4f / FrameSeconds); Frame < Max; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("throws again after the reload"), Grenade->GetThrowCount(), Magazine + 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeExplosionTest, "RogueRigs.Weapons.Grenade.Explosion",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeExplosionTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, GrenadeRow);
	FTestWorld TestWorld(TEXT("RRGrenadeExplosion"));
	ARRArenaGrid* Grid = nullptr;
	ARRMiner* Miner = nullptr;
	ARRGrenadeWeapon* Grenade = SetUpMiner(*this, TestWorld, Grid, Miner);
	if (!Grenade)
	{
		return false;
	}
	// Crit on every hit: Damage x CritDamage per robot. A grenade landing on the miner never hurts him.
	Grenade->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 1.f);
	const FVector Center = Grid->GetCellCenter(GrenadeMinerCell.X, GrenadeMinerCell.Y);
	ARRChaser* A = SpawnGrenadeTestChaser(*this, TestWorld, Center + FVector(100.f, 0.f, 0.f), 10000.f);
	ARRChaser* B = SpawnGrenadeTestChaser(*this, TestWorld, Center + FVector(0.f, -150.f, 0.f), 10000.f);
	if (!A || !B)
	{
		return false;
	}
	FHits AHits, BHits;
	Record(A, AHits);
	Record(B, BHits);
	const float MinerHealth = GrenadeTestHealthOf(Miner);

	ARRGrenadeShell* Shell = TestWorld.Get()->SpawnActor<ARRGrenadeShell>(ARRGrenadeShell::StaticClass(), FTransform(Center));
	if (!TestNotNull(TEXT("shell spawned"), Shell))
	{
		return false;
	}
	const FGameplayEffectSpecHandle Spec = Grenade->GetAbilitySystemComponent()->MakeOutgoingSpec(Grenade->GetDamageEffectClass(), 1.f,
		Grenade->GetAbilitySystemComponent()->MakeEffectContext());
	Shell->Launch(Center + FVector(0.f, 0.f, 100.f), Center, 0.f, 0.f, Spec, Row.Radius, Row.Damage, Grid);
	TestEqual(TEXT("two robots in Radius"), Shell->FindRobotsInRadius().Num(), 2);
	Shell->Explode();
	TestEqual(TEXT("robot A hit once"), AHits.Count, 1);
	TestEqual(TEXT("robot B hit once"), BHits.Count, 1);
	TestTrue(TEXT("crit rolled: critical"), AHits.bLastCritical && BHits.bLastCritical);
	TestEqual(TEXT("critical damage = Damage x CritDamage"), AHits.LastDamage, Row.Damage * Row.CritDamage, 1e-2f);
	TestEqual(TEXT("miner untouched"), GrenadeTestHealthOf(Miner), MinerHealth);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeBarrelTest, "RogueRigs.Weapons.Grenade.Barrel",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeBarrelTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeTests;

	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, GrenadeRow);
	FTestWorld TestWorld(TEXT("RRGrenadeBarrel"));
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	if (!Grid)
	{
		return false;
	}
	TestEqual(TEXT("layout: barrel"), Grid->GetCellType(GrenadeBarrelCell), ERRCellType::Barrel);
	TestEqual(TEXT("layout: floor beside it"), Grid->GetCellType(GrenadeBesideBarrelCell), ERRCellType::Floor);
	const float ShotHealth = Grid->GetCellShotHealth(GrenadeBarrelCell);
	if (!TestTrue(TEXT("scenario: one grenade (CSV Damage) is enough to fuse the barrel"), Row.Damage >= ShotHealth && ShotHealth > 0.f))
	{
		return false;
	}

	// Landing on the floor cell beside the barrel: its centre is one cell (<= Radius) away; the barrel takes the hit like a bullet.
	const FVector Center = Grid->GetCellCenter(GrenadeBesideBarrelCell.X, GrenadeBesideBarrelCell.Y);
	TestTrue(TEXT("layout: barrel within Radius"), FVector::Dist2D(Grid->GetCellCenter(GrenadeBarrelCell.X, GrenadeBarrelCell.Y), Center) <= Row.Radius);
	ARRGrenadeShell* Shell = TestWorld.Get()->SpawnActor<ARRGrenadeShell>(ARRGrenadeShell::StaticClass(), FTransform(Center));
	if (!TestNotNull(TEXT("shell spawned"), Shell))
	{
		return false;
	}
	Shell->Launch(Center, Center, 0.f, 0.f, FGameplayEffectSpecHandle(), Row.Radius, Row.Damage, Grid);
	TestWorld.Tick();
	TestTrue(TEXT("exploded on the next tick"), !IsValid(Shell) || Shell->HasExploded());
	TestTrue(TEXT("barrel fusing (shot to 0)"), Grid->IsBarrelFusing(GrenadeBarrelCell));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRGrenadeTumbleTest, "RogueRigs.Weapons.Grenade.Tumble",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRGrenadeTumbleTest::RunTest(const FString& Parameters)
{
	using namespace RRGrenadeTests;

	FTestWorld TestWorld(TEXT("RRGrenadeTumble"));
	const FVector From(0.f, 0.f, 100.f);
	const FVector To(600.f, 0.f, 0.f);
	ARRGrenadeShell* Still = TestWorld.Get()->SpawnActor<ARRGrenadeShell>(ARRGrenadeShell::StaticClass(), FTransform(From));
	ARRGrenadeShell* Spin = TestWorld.Get()->SpawnActor<ARRGrenadeShell>(ARRGrenadeShell::StaticClass(), FTransform(From));
	if (!TestNotNull(TEXT("shells spawned"), Still) || !TestNotNull(TEXT("shells spawned"), Spin))
	{
		return false;
	}
	// The native shell (grenade launcher) does not tumble; the grenade Blueprint turns it on.
	TestFalse(TEXT("native shell: no tumble by default"), Still->IsTumbleEnabled());
	Spin->SetTumbleEnabled(true);
	Still->Launch(From, To, 1.f, 200.f, FGameplayEffectSpecHandle(), 100.f, 0.f, nullptr);
	Spin->Launch(From, To, 1.f, 200.f, FGameplayEffectSpecHandle(), 100.f, 0.f, nullptr);

	TestTrue(TEXT("speed rolled in [180, 360] deg/s"), Spin->GetTumbleSpeed() >= 180.f && Spin->GetTumbleSpeed() <= 360.f);
	TestEqual(TEXT("still shell: speed 0"), Still->GetTumbleSpeed(), 0.f);
	const FQuat StillStart = Still->GetActorQuat();
	const FQuat SpinStart = Spin->GetActorQuat();
	const FVector AxisStart = Spin->GetTumbleAxis();
	for (int32 Step = 0; Step < 3; ++Step)
	{
		Still->Tick(0.1f);
		Spin->Tick(0.1f);
	}
	TestTrue(TEXT("still shell keeps its rotation"), Still->GetActorQuat().Equals(StillStart, 1e-4f));
	TestTrue(TEXT("tumbling shell turns"), Spin->GetActorQuat().AngularDistance(SpinStart) > FMath::DegreesToRadians(10.f));
	TestTrue(TEXT("spin axis drifts"), FVector::DotProduct(Spin->GetTumbleAxis(), AxisStart) < 0.9999f);
	// Visual only: both shells on the same flight point.
	TestTrue(TEXT("flight path unchanged"), Spin->GetActorLocation().Equals(Still->GetActorLocation(), 0.01f)
		&& Spin->GetActorLocation().Equals(Spin->GetFlightPoint(0.3f), 0.5f));
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
