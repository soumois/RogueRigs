// Rogue Rigs - automation tests of the flamethrower (RogueRigs.Weapons.Flamethrower.*, task-601): CSV row, cone rule, tick damage on every robot in the cone and none outside or behind a rock, magazine spent in ticks then reload, flame look, no burn.

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/RRChaser.h"
#include "GAS/RRHealthAttributeSet.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Grid/RRCellType.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestPickupXP.h"
#include "Tests/RRTestStatsRows.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRFlameCone.h"
#include "Weapons/RRFlameLookComponent.h"
#include "Weapons/RRFlamethrower.h"
#include "Weapons/RRWeaponAttributeSet.h"

namespace RRFlamethrowerTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Spawns a native ARRChaser with its feet at FloorLocation, ticking off (neither moves nor attacks), with Health health. */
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

	/** First cell of the grid whose square of half side Radius cells around it is all open floor; (-1, -1) when none. */
	FIntPoint FindOpenArea(const ARRArenaGrid* Grid, int32 Radius)
	{
		const FIntPoint Size = Grid->GetGridSize();
		for (int32 Y = Radius; Y < Size.Y - Radius; ++Y)
		{
			for (int32 X = Radius; X < Size.X - Radius; ++X)
			{
				bool bOpen = true;
				for (int32 DY = -Radius; DY <= Radius && bOpen; ++DY)
				{
					for (int32 DX = -Radius; DX <= Radius && bOpen; ++DX)
					{
						bOpen = Grid->GetCellType(FIntPoint(X + DX, Y + DY)) == ERRCellType::Floor;
					}
				}
				if (bOpen)
				{
					return FIntPoint(X, Y);
				}
			}
		}
		return FIntPoint(-1, -1);
	}

	/** A block cell with open floor on its west (X - 1) and east (X + 1) sides; (-1, -1) when none. */
	FIntPoint FindLoneBlockOnRow(const ARRArenaGrid* Grid)
	{
		const FIntPoint Size = Grid->GetGridSize();
		for (int32 Y = 1; Y < Size.Y - 1; ++Y)
		{
			for (int32 X = 1; X < Size.X - 1; ++X)
			{
				if (Grid->IsBlockCell(FIntPoint(X, Y)) && Grid->GetCellType(FIntPoint(X - 1, Y)) == ERRCellType::Floor
					&& Grid->GetCellType(FIntPoint(X + 1, Y)) == ERRCellType::Floor)
				{
					return FIntPoint(X, Y);
				}
			}
		}
		return FIntPoint(-1, -1);
	}

	/** Native flamethrower (no miner, crit 0) at Location facing Yaw, acquired. */
	ARRFlamethrower* SpawnFlamethrower(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FVector& Location, float Yaw)
	{
		ARRFlamethrower* Flamethrower = TestWorld.Spawn<ARRFlamethrower>(ARRFlamethrower::StaticClass(), Location, FRotator(0.f, Yaw, 0.f));
		if (!Test.TestNotNull(TEXT("flamethrower spawned"), Flamethrower) || !Test.TestTrue(TEXT("flamethrower acquired"), Flamethrower->Acquire(nullptr)))
		{
			return nullptr;
		}
		Flamethrower->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 0.f);
		return Flamethrower;
	}

	/** Open-floor scene: grid and a flamethrower facing +X at half block height over the centre of an open area. */
	struct FFlameScene
	{
		ARRArenaGrid* Grid = nullptr;
		ARRFlamethrower* Flamethrower = nullptr;
		FVector Floor = FVector::ZeroVector;
		FRRWeaponStatsRow Row;
	};

	bool SetUpOpenScene(FAutomationTestBase& Test, const FTestWorld& TestWorld, FFlameScene& Scene)
	{
		Scene.Row = RRTestStats::WeaponRow(Test, RRTestStats::FlamethrowerRow);
		Scene.Grid = SpawnGrid(Test, TestWorld);
		if (!Scene.Grid)
		{
			return false;
		}
		const FIntPoint Centre = FindOpenArea(Scene.Grid, FMath::CeilToInt32(600.f / Scene.Grid->GetCellSize()));
		if (!Test.TestTrue(TEXT("an open area exists in the test layout"), Centre.X >= 0))
		{
			return false;
		}
		Scene.Floor = Scene.Grid->GetCellCenter(Centre.X, Centre.Y);
		Scene.Flamethrower = SpawnFlamethrower(Test, TestWorld, Scene.Floor + FVector(0.f, 0.f, 0.5f * Scene.Grid->GetBlockHeight()), 0.f);
		return Scene.Flamethrower != nullptr;
	}

	/** Robot floor point Distance uu from the weapon at Angle degrees. */
	FVector RobotSpot(const FFlameScene& Scene, float Distance, float AngleDeg)
	{
		return Scene.Floor + FRotator(0.f, AngleDeg, 0.f).Vector() * Distance;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlamethrowerStatsTest, "RogueRigs.Weapons.Flamethrower.Stats",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlamethrowerStatsTest::RunTest(const FString& Parameters)
{
	using namespace RRFlamethrowerTests;
	FTestWorld TestWorld(TEXT("RRFlamethrowerStats"));
	FFlameScene Scene;
	if (!SetUpOpenScene(*this, TestWorld, Scene))
	{
		return false;
	}
	const ARRFlamethrower* Flamethrower = Scene.Flamethrower;
	const FRRWeaponStatsRow& Row = Scene.Row;
	UAbilitySystemComponent* ASC = Flamethrower->GetAbilitySystemComponent();
	// Ax1: its own row (Q1 values live there), an auto weapon without projectile.
	TestFalse(TEXT("auto weapon, not a click weapon"), Flamethrower->IsClickWeapon());
	TestEqual(TEXT("display name from the CSV"), Flamethrower->GetDisplayName().ToString(), Row.DisplayName);
	TestNull(TEXT("no projectile"), Flamethrower->GetProjectileClass().Get());
	TestNearlyEqual(TEXT("Damage from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetDamageAttribute()), Row.Damage);
	TestNearlyEqual(TEXT("FireRate (ticks per second) from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetFireRateAttribute()), Row.FireRate);
	TestNearlyEqual(TEXT("MagazineSize (ticks) from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetMagazineSizeAttribute()), Row.MagazineSize);
	TestNearlyEqual(TEXT("CritDamage from the CSV"), ASC->GetNumericAttribute(URRWeaponAttributeSet::GetCritDamageAttribute()), Row.CritDamage);
	TestNearlyEqual(TEXT("Range from the CSV"), Flamethrower->GetRange(), Row.Range);
	TestNearlyEqual(TEXT("cone half angle = CSV SpreadDeg"), Flamethrower->GetFlameCone().HalfAngleDeg, Row.SpreadDeg);
	TestNearlyEqual(TEXT("ReloadTime from the CSV"), Flamethrower->GetReloadTime(), Row.ReloadTime);
	TestEqual(TEXT("one tick per auto-fire shot"), Flamethrower->GetBurstCount(), 1);
	TestTrue(TEXT("the flame look exists"), Flamethrower->GetFlameLook() != nullptr);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlamethrowerConeRuleTest, "RogueRigs.Weapons.Flamethrower.ConeRule",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlamethrowerConeRuleTest::RunTest(const FString& Parameters)
{
	FRRFlameCone Cone;
	Cone.Origin = FVector(100.f, 50.f, 80.f);
	Cone.SightOrigin = Cone.Origin;
	Cone.Direction = FVector(1.f, 0.f, 0.3f);
	Cone.Range = 350.f;
	Cone.HalfAngleDeg = 20.f;
	const auto At = [&Cone](float Distance, float AngleDeg) { return Cone.Origin + FRotator(0.f, AngleDeg, 0.f).Vector() * Distance + FVector(0.f, 0.f, -60.f); };
	TestTrue(TEXT("on the axis, inside"), RRFlameCone::Touches(Cone, At(200.f, 0.f), 0.f));
	TestTrue(TEXT("on the edge angle, inside"), RRFlameCone::Touches(Cone, At(300.f, 19.5f), 0.f));
	TestFalse(TEXT("past the edge angle, a point is outside"), RRFlameCone::Touches(Cone, At(300.f, 25.f), 0.f));
	TestTrue(TEXT("past the edge angle, a body overlapping the edge is inside"), RRFlameCone::Touches(Cone, At(300.f, 25.f), 40.f));
	TestTrue(TEXT("at Range, inside"), RRFlameCone::Touches(Cone, At(349.f, 0.f), 0.f));
	TestFalse(TEXT("past Range, a point is outside"), RRFlameCone::Touches(Cone, At(380.f, 0.f), 0.f));
	TestTrue(TEXT("past Range, a body reaching back into Range is inside"), RRFlameCone::Touches(Cone, At(380.f, 0.f), 40.f));
	TestFalse(TEXT("behind the apex, outside"), RRFlameCone::Touches(Cone, At(200.f, 180.f), 40.f));
	TestTrue(TEXT("a body over the apex is inside"), RRFlameCone::Touches(Cone, At(20.f, 150.f), 40.f));
	Cone.Range = 0.f;
	TestFalse(TEXT("no Range, nothing inside"), RRFlameCone::Touches(Cone, At(10.f, 0.f), 40.f));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlamethrowerTickTest, "RogueRigs.Weapons.Flamethrower.Tick",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlamethrowerTickTest::RunTest(const FString& Parameters)
{
	using namespace RRFlamethrowerTests;
	FTestWorld TestWorld(TEXT("RRFlamethrowerTick"));
	FFlameScene Scene;
	if (!SetUpOpenScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRFlamethrower* Flamethrower = Scene.Flamethrower;
	const FRRWeaponStatsRow& Row = Scene.Row;
	const float Health = 100000.f;
	// A1: two robots in the cone (axis, near the edge), one beside it, one past Range, one behind.
	ARRChaser* Axis = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 0.5f * Row.Range, 0.f), Health);
	ARRChaser* Edge = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 0.8f * Row.Range, Row.SpreadDeg - 3.f), Health);
	ARRChaser* Beside = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 0.6f * Row.Range, 70.f), Health);
	ARRChaser* Far = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, Row.Range + 150.f, 0.f), Health);
	ARRChaser* Behind = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 0.5f * Row.Range, 180.f), Health);
	if (!Axis || !Edge || !Beside || !Far || !Behind)
	{
		return false;
	}
	TestEqual(TEXT("flame targets: the two robots in the cone"), Flamethrower->FindFlameTargets().Num(), 2);
	FHits AxisHits, EdgeHits, BesideHits, FarHits, BehindHits;
	Record(Axis, AxisHits);
	Record(Edge, EdgeHits);
	Record(Beside, BesideHits);
	Record(Far, FarHits);
	Record(Behind, BehindHits);

	// One second of fire: FireRate ticks, each hitting both robots in the cone.
	constexpr int32 Frames = 60;
	int32 MaxPuffs = 0;
	for (int32 Frame = 0; Frame < Frames; ++Frame)
	{
		TestWorld.Tick();
		MaxPuffs = FMath::Max(MaxPuffs, Flamethrower->GetFlameLook()->GetLivePuffCount());
	}
	const int32 Ticks = Flamethrower->GetTickCount();
	AddInfo(FString::Printf(TEXT("%d ticks in 1 s (CSV FireRate %g), hits axis %d edge %d beside %d far %d behind %d, puffs up to %d"), Ticks,
		Row.FireRate, AxisHits.Count, EdgeHits.Count, BesideHits.Count, FarHits.Count, BehindHits.Count, MaxPuffs));
	const int32 Expected = FMath::RoundToInt32(Row.FireRate);
	TestTrue(FString::Printf(TEXT("about FireRate ticks in 1 s (%d, expected %d +-1)"), Ticks, Expected), FMath::Abs(Ticks - Expected) <= 1);
	TestEqual(TEXT("axis robot hit by every tick"), AxisHits.Count, Ticks);
	TestEqual(TEXT("edge robot hit by every tick"), EdgeHits.Count, Ticks);
	TestEqual(TEXT("robot beside the cone never hit"), BesideHits.Count, 0);
	TestEqual(TEXT("robot past Range never hit"), FarHits.Count, 0);
	TestEqual(TEXT("robot behind never hit"), BehindHits.Count, 0);
	TestEqual(TEXT("CSV Damage per tick"), AxisHits.LastDamage, Row.Damage, 1e-3f);
	TestEqual(TEXT("two hits per tick"), Flamethrower->GetHitCount(), 2 * Ticks);
	// A3: the look sprays while firing, its puffs inside the cone.
	TestTrue(TEXT("the look sprays while firing"), Flamethrower->GetFlameLook()->IsSpraying());
	TestTrue(TEXT("flame puffs in flight while firing"), MaxPuffs > 5);
	const FRRFlameCone Cone = Flamethrower->GetFlameCone();
	for (const FVector& Puff : Flamethrower->GetFlameLook()->GetLivePuffLocations())
	{
		if (!RRFlameCone::Touches(Cone, Puff, 1.f))
		{
			AddError(FString::Printf(TEXT("puff outside the cone at %s"), *Puff.ToString()));
			break;
		}
	}

	// No burn: the edge robot leaves the cone, its hits stop at once.
	Edge->SetActorLocation(RobotSpot(Scene, 0.8f * Row.Range, 90.f) + FVector(0.0, 0.0, Edge->GetActorLocation().Z - Scene.Floor.Z));
	const int32 EdgeBefore = EdgeHits.Count;
	const int32 AxisBefore = AxisHits.Count;
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("no hit once out of the cone (no burn)"), EdgeHits.Count, EdgeBefore);
	TestTrue(TEXT("the robot still inside keeps taking ticks"), AxisHits.Count > AxisBefore);

	// Crit rolled per robot per tick: CritChance 1 -> every hit at Damage x CritDamage.
	Flamethrower->GetAbilitySystemComponent()->SetNumericAttributeBase(URRWeaponAttributeSet::GetCritChanceAttribute(), 1.f);
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("crit rolled on the flame tick"), AxisHits.bLastCritical);
	TestEqual(TEXT("crit damage = Damage x CritDamage"), AxisHits.LastDamage, Row.Damage * Row.CritDamage, 1e-3f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlamethrowerMagazineTest, "RogueRigs.Weapons.Flamethrower.Magazine",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlamethrowerMagazineTest::RunTest(const FString& Parameters)
{
	using namespace RRFlamethrowerTests;
	FTestWorld TestWorld(TEXT("RRFlamethrowerMagazine"));
	FFlameScene Scene;
	if (!SetUpOpenScene(*this, TestWorld, Scene))
	{
		return false;
	}
	ARRFlamethrower* Flamethrower = Scene.Flamethrower;
	const FRRWeaponStatsRow& Row = Scene.Row;
	ARRChaser* Robot = SpawnFrozenChaser(*this, TestWorld, RobotSpot(Scene, 0.5f * Row.Range, 0.f), 1000000.f);
	if (!Robot)
	{
		return false;
	}
	FHits Hits;
	Record(Robot, Hits);
	URRAutoFireComponent* AutoFire = Flamethrower->GetAutoFireComponent();
	const int32 Magazine = FMath::RoundToInt32(Row.MagazineSize);
	TestEqual(TEXT("full magazine at acquisition"), Flamethrower->GetRounds(), Magazine);

	// A2: one round per tick; the magazine is spent in MagazineSize ticks, then the reload starts and the flame goes out.
	const int32 MaxFrames = FMath::CeilToInt32((Row.MagazineSize / Row.FireRate + 1.f) / FrameSeconds);
	int32 Frame = 0;
	for (; Frame < MaxFrames && !AutoFire->IsReloading(); ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("reloading after the magazine"), AutoFire->IsReloading());
	TestEqual(TEXT("MagazineSize ticks before the reload"), Flamethrower->GetTickCount(), Magazine);
	TestEqual(TEXT("one hit per tick"), Hits.Count, Magazine);
	// The first tick fires at once, so the last one comes (MagazineSize - 1) / FireRate s later.
	TestNearlyEqual(TEXT("magazine lasts (MagazineSize - 1) / FireRate s (two frames of tolerance)"), Frame * FrameSeconds, (Row.MagazineSize - 1.f) / Row.FireRate, 2.f * FrameSeconds);
	TestEqual(TEXT("empty magazine"), Flamethrower->GetRounds(), 0);

	// During the reload: no tick, no hit, the look stops spraying and its puffs fade out.
	const int32 ReloadFrames = FMath::FloorToInt32(0.9f * Row.ReloadTime / FrameSeconds);
	for (int32 Step = 0; Step < ReloadFrames; ++Step)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("still reloading"), AutoFire->IsReloading());
	TestEqual(TEXT("no tick during the reload"), Flamethrower->GetTickCount(), Magazine);
	TestEqual(TEXT("no hit during the reload"), Hits.Count, Magazine);
	TestFalse(TEXT("the look stops spraying during the reload"), Flamethrower->GetFlameLook()->IsSpraying());
	TestEqual(TEXT("no puff left during the reload"), Flamethrower->GetFlameLook()->GetLivePuffCount(), 0);

	// After the reload the flame comes back with a full magazine.
	for (int32 Step = 0; Step < 60 && Flamethrower->GetTickCount() == Magazine; ++Step)
	{
		TestWorld.Tick();
	}
	TestFalse(TEXT("reload over"), AutoFire->IsReloading());
	TestTrue(TEXT("ticks again after the reload"), Flamethrower->GetTickCount() > Magazine);
	TestTrue(TEXT("hits again after the reload"), Hits.Count > Magazine);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRFlamethrowerRockTest, "RogueRigs.Weapons.Flamethrower.Rock",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRFlamethrowerRockTest::RunTest(const FString& Parameters)
{
	using namespace RRFlamethrowerTests;
	FTestWorld TestWorld(TEXT("RRFlamethrowerRock"));
	const FRRWeaponStatsRow Row = RRTestStats::WeaponRow(*this, RRTestStats::FlamethrowerRow);
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	if (!Grid)
	{
		return false;
	}
	const FIntPoint Block = FindLoneBlockOnRow(Grid);
	if (!TestTrue(TEXT("a block with floor on both sides exists in the test layout"), Block.X >= 0))
	{
		return false;
	}
	// Weapon near the west edge of the floor cell east of the block, facing west; robot on the floor cell west of the block, within Range.
	const float Cell = Grid->GetCellSize();
	const FVector East = Grid->GetCellCenter(Block.X + 1, Block.Y);
	const FVector West = Grid->GetCellCenter(Block.X - 1, Block.Y);
	const FVector WeaponSpot = East + FVector(-0.4f * Cell, 0.f, 0.5f * Grid->GetBlockHeight());
	const FVector HiddenSpot = West + FVector(0.4f * Cell, 0.f, 0.f);
	ARRFlamethrower* Flamethrower = SpawnFlamethrower(*this, TestWorld, WeaponSpot, 180.f);
	ARRChaser* Hidden = Flamethrower ? SpawnFrozenChaser(*this, TestWorld, HiddenSpot, 100000.f) : nullptr;
	if (!Hidden)
	{
		return false;
	}
	TestTrue(TEXT("layout: the hidden robot is within Range"), FVector::Dist2D(WeaponSpot, HiddenSpot) < Row.Range);
	TestTrue(TEXT("layout: the hidden robot is in the cone"), RRFlameCone::Touches(Flamethrower->GetFlameCone(), Hidden->GetActorLocation(), 0.f));
	TestFalse(TEXT("layout: the block hides the robot"), Grid->HasLineOfSight(WeaponSpot, Hidden->GetActorLocation()));
	TestEqual(TEXT("no flame target behind the block"), Flamethrower->FindFlameTargets().Num(), 0);
	FHits Hits;
	Record(Hidden, Hits);
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("the flame ticked"), Flamethrower->GetTickCount() > 0);
	TestEqual(TEXT("robot behind the block never hit"), Hits.Count, 0);

	// Same cone without the grid rock check: the robot would be reached (the block alone keeps it safe).
	TestEqual(TEXT("without the rock check it is reached"), RRFlameCone::FindTargets(TestWorld.Get(), Flamethrower->GetFlameCone(), nullptr).Num(), 1);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
