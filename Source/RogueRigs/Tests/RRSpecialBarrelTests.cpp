// Rogue Rigs - automation tests of the special barrels (task-559; task-578-07: on open floor): placement on the
// 4 level layouts, barrel rules unchanged (shot health, 1.5 s fuse), every destruction counted (explosions included), not the extractor.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "Components/StaticMeshComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickup.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"

namespace RRSpecialBarrelTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** BP_ArenaGrid on a 240 x 240 level layout at the game cell size, seed 1, special barrels forced (items off when bPlaceItems is false). */
	ARRArenaGrid* SpawnLevelGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FString& Layout, bool bPlaceItems = true)
	{
		UClass* GridClass = LoadTestClass<ARRArenaGrid>(Test, ArenaGridClassPath);
		if (!GridClass)
		{
			return nullptr;
		}
		const FTransform Origin(FVector::ZeroVector);
		ARRArenaGrid* Grid = TestWorld.Get()->SpawnActorDeferred<ARRArenaGrid>(GridClass, Origin, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Test.TestNotNull(TEXT("grid spawned"), Grid))
		{
			return nullptr;
		}
		FGridAccess::LayoutNameOf(Grid) = Layout;
		FGridAccess::CellSizeOf(Grid) = FineCellSize;
		FGridAccess::PlaceArmoredCratesOf(Grid) = bPlaceItems;
		FGridAccess::ForcedSecondaryObjectiveOf(Grid) = static_cast<uint8>(ERRSecondaryObjectiveType::SpecialBarrels);
		if (!FGridAccess::OreClassRef(Grid))
		{
			FGridAccess::OreClassRef(Grid) = LoadTestClass<ARRPickup>(Test, OrePickupClassPath);
		}
		Grid->FinishSpawning(Origin);
		Test.TestTrue(*FString::Printf(TEXT("layout %s loaded"), *Layout), Grid->GetGridSize() == FIntPoint(240, 240));
		return Grid;
	}

	bool IsRockMassType(ERRCellType Type)
	{
		return Type == ERRCellType::Rock || Type == ERRCellType::Ore || Type == ERRCellType::HealOre || Type == ERRCellType::SpecialOre;
	}

	/** Ticks until the barrel in Cell is broken (its fuse and explosion), at most Seconds of frames; returns the frames ticked. */
	int32 TickUntilBroken(const FTestWorld& TestWorld, const ARRArenaGrid* Grid, FIntPoint Cell, float Seconds)
	{
		const int32 MaxFrames = FMath::CeilToInt32(Seconds / FrameSeconds);
		int32 Frame = 0;
		while (Frame < MaxFrames && Grid->GetCellType(Cell) == ERRCellType::Barrel)
		{
			TestWorld.Tick();
			++Frame;
		}
		return Frame;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSpecialBarrelPlacementTest, "RogueRigs.SpecialBarrel.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSpecialBarrelPlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRSpecialBarrelTests;

	FRRSecondaryObjectiveRow Row;
	if (!TestTrue(TEXT("SecondaryObjectives.csv row SpecialBarrels"), URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::SpecialBarrels, Row)))
	{
		return false;
	}
	TestTrue(TEXT("special barrels are a built type"), URRSecondaryObjectiveSubsystem::GetBuiltTypes().Contains(ERRSecondaryObjectiveType::SpecialBarrels));
	TestEqual(TEXT("row: 16 per level"), Row.ItemCount, 16);
	TestEqual(TEXT("row: 6 to destroy"), Row.TargetCount, 6);

	const TCHAR* const Layouts[] = { FineLayoutName, TEXT("arena_l2"), TEXT("arena_l3"), TEXT("arena_l4") };
	for (const TCHAR* const Layout : Layouts)
	{
		FTestWorld TestWorld;
		ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, Layout);
		if (!Grid)
		{
			return false;
		}
		TestEqual(*FString::Printf(TEXT("%s: %d special barrels"), Layout, Row.ItemCount), Grid->GetSpecialBarrelCount(), Row.ItemCount);
		TestEqual(*FString::Printf(TEXT("%s: no armored crate"), Layout), Grid->GetArmoredCrateCount(), 0);
		TestEqual(*FString::Printf(TEXT("%s: no black box"), Layout), Grid->GetBlackBoxCount(), 0);
		// Task-578-07: on open floor; the crate overhang and FreeCells rings beyond it are plain floor (nothing touches rock).
		const int32 Rings = Grid->GetSpecialBarrelOverhangRings() + Row.FreeCells;
		int32 TouchingRock = 0;
		FString Report;
		for (int32 Id = 0; Id < Grid->GetSpecialBarrelCount(); ++Id)
		{
			const FRRGridSpecialBarrel* SpecialBarrel = Grid->GetSpecialBarrel(Id);
			const FIntPoint Cell = SpecialBarrel->Cell;
			TestEqual(*FString::Printf(TEXT("%s special barrel %d: a barrel cell"), Layout, Id), Grid->GetCellType(Cell), ERRCellType::Barrel);
			TestEqual(*FString::Printf(TEXT("%s special barrel %d: id"), Layout, Id), Grid->GetSpecialBarrelId(Cell), Id);
			TestNearlyEqual(*FString::Printf(TEXT("%s special barrel %d: barrel shot health"), Layout, Id), Grid->GetCellShotHealth(Cell), 20.f);
			bool bOpen = true;
			bool bRock = false;
			for (int32 DY = -Rings; DY <= Rings; ++DY)
			{
				for (int32 DX = -Rings; DX <= Rings; ++DX)
				{
					if (DX == 0 && DY == 0)
					{
						continue;
					}
					const ERRCellType Type = Grid->GetCellType(Cell + FIntPoint(DX, DY));
					bOpen &= Type == ERRCellType::Floor;
					bRock |= IsRockMassType(Type);
				}
			}
			TouchingRock += bRock ? 1 : 0;
			TestTrue(*FString::Printf(TEXT("%s special barrel %d: %d rings of open floor around"), Layout, Id, Rings), bOpen);
			TestTrue(*FString::Printf(TEXT("%s special barrel %d: free rings %d >= %d"), Layout, Id, SpecialBarrel->FreeCells, Row.FreeCells),
				SpecialBarrel->FreeCells >= Row.FreeCells);
			TestNotNull(*FString::Printf(TEXT("%s special barrel %d: crate visual"), Layout, Id), Grid->GetSpecialBarrelMarker(Id));
			Report += FString::Printf(TEXT(" (%d, %d) free %d;"), Cell.X, Cell.Y, SpecialBarrel->FreeCells);
		}
		TestEqual(*FString::Printf(TEXT("%s: special barrels touching rock"), Layout), TouchingRock, 0);
		const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
		if (TestNotNull(TEXT("secondary objective subsystem"), Objective))
		{
			TestEqual(*FString::Printf(TEXT("%s: objective type"), Layout), Objective->GetType(), ERRSecondaryObjectiveType::SpecialBarrels);
			TestEqual(*FString::Printf(TEXT("%s: counter text"), Layout), Objective->GetCounterText().ToString(), FString::Printf(TEXT("SPECIAL BARRELS 0/%d"), Row.TargetCount));
		}
		AddInfo(FString::Printf(TEXT("%s: %d special barrels on open floor, %d touching rock:%s"), Layout, Grid->GetSpecialBarrelCount(), TouchingRock, *Report));

		// Same layout and seed: same barrels; items off: none.
		ARRArenaGrid* Same = SpawnLevelGrid(*this, TestWorld, Layout);
		ARRArenaGrid* Off = SpawnLevelGrid(*this, TestWorld, Layout, /*bPlaceItems*/ false);
		if (Same && Off)
		{
			bool bSame = Same->GetSpecialBarrelCount() == Grid->GetSpecialBarrelCount();
			for (int32 Id = 0; bSame && Id < Grid->GetSpecialBarrelCount(); ++Id)
			{
				bSame &= Same->GetSpecialBarrel(Id)->Cell == Grid->GetSpecialBarrel(Id)->Cell;
			}
			TestTrue(*FString::Printf(TEXT("%s: deterministic"), Layout), bSame);
			TestEqual(*FString::Printf(TEXT("%s: none when off"), Layout), Off->GetSpecialBarrelCount(), 0);
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSpecialBarrelDestructionTest, "RogueRigs.SpecialBarrel.Destruction",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSpecialBarrelDestructionTest::RunTest(const FString& Parameters)
{
	using namespace RRSpecialBarrelTests;

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !TestTrue(TEXT("special barrels placed"), Grid->GetSpecialBarrelCount() >= 4))
	{
		return false;
	}

	// 1. Shots: two rifle bullets (health 20) light the fuse; it stands 1.5 s, explodes and counts.
	const FIntPoint Shot = Grid->GetSpecialBarrel(0)->Cell;
	Grid->ApplyShotDamage(Shot, 10.f);
	TestEqual(TEXT("one bullet: still standing"), Grid->GetCellType(Shot), ERRCellType::Barrel);
	Grid->ApplyShotDamage(Shot, 10.f);
	TestTrue(TEXT("two bullets: fuse lit"), Grid->IsBarrelFusing(Shot));
	TestEqual(TEXT("not counted while it fuses"), Objective->GetCount(), 0);
	TestNotNull(TEXT("marker stays during the fuse"), Grid->GetSpecialBarrelMarker(0));
	const int32 Frames = TickUntilBroken(TestWorld, Grid, Shot, Grid->GetBarrelFuseSeconds() + 1.f);
	TestEqual(TEXT("exploded"), Grid->GetCellType(Shot), ERRCellType::Floor);
	TestTrue(*FString::Printf(TEXT("explodes after the fuse (%d frames)"), Frames), Frames * FrameSeconds >= Grid->GetBarrelFuseSeconds() - 2.f * FrameSeconds);
	TestEqual(TEXT("counter 1"), Objective->GetCount(), 1);
	TestTrue(TEXT("destroyed"), Grid->GetSpecialBarrel(0)->bDestroyed);
	TestNull(TEXT("marker gone"), Grid->GetSpecialBarrelMarker(0));

	// 2. Another explosion (a kamikaze) reaching it lights it too; it counts once it explodes.
	const FIntPoint Blast = Grid->GetSpecialBarrel(1)->Cell;
	Grid->DestroyCellsInRadius(Grid->GetCellCenter(Blast.X, Blast.Y), 10.f, ERRTerrainDamageSource::Kamikaze);
	TickUntilBroken(TestWorld, Grid, Blast, Grid->GetBarrelFuseSeconds() + 1.f);
	TestEqual(TEXT("explosion: exploded"), Grid->GetCellType(Blast), ERRCellType::Floor);
	TestEqual(TEXT("explosion: counter 2"), Objective->GetCount(), 2);

	// 3. The extractor removes one without exploding: not counted.
	const FIntPoint Extracted = Grid->GetSpecialBarrel(2)->Cell;
	TestTrue(TEXT("extractor removes it"), Grid->DestroyCell(Extracted, ERRTerrainDamageSource::Extractor));
	TestEqual(TEXT("extractor: floor"), Grid->GetCellType(Extracted), ERRCellType::Floor);
	TestTrue(TEXT("extractor: destroyed"), Grid->GetSpecialBarrel(2)->bDestroyed);
	TestEqual(TEXT("extractor: counter still 2"), Objective->GetCount(), 2);
	TestEqual(TEXT("destroyed count"), Grid->GetDestroyedSpecialBarrelCount(), 3);
	AddInfo(FString::Printf(TEXT("counter '%s' after a shot barrel (%d frames), an exploded one and an extracted one"), *Objective->GetCounterText().ToString(), Frames));
	return true;
}

#endif
