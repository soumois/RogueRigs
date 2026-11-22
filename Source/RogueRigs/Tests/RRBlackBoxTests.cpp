// Rogue Rigs - automation tests of the black boxes (task-558, rules of task-577): placement on the 4 level layouts, health lowered
// by shots and explosions (row Health), hit feedback (damage number, flash, health bar), destruction that counts, the data chip
// (big XP chip, row ChipXP) as a reward, no drone dig.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Grid/RRArenaGrid.h"
#include "Grid/RRGridItemPlacement.h"
#include "Damage/RRDamageNumberSubsystem.h"
#include "Objectives/RRBlackBox.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickup.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"

namespace RRBlackBoxTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** BP_ArenaGrid on a 240 x 240 level layout at the game cell size, ore veins on, seed 1, black boxes forced (or drawn when bForce is false). */
	ARRArenaGrid* SpawnLevelGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FString& Layout, bool bForce = true, bool bPlaceItems = true)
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
		FGridAccess::ForcedSecondaryObjectiveOf(Grid) = bForce ? static_cast<uint8>(ERRSecondaryObjectiveType::BlackBoxes) : 0;
		if (!FGridAccess::OreClassRef(Grid))
		{
			FGridAccess::OreClassRef(Grid) = LoadTestClass<ARRPickup>(Test, OrePickupClassPath);
		}
		Grid->FinishSpawning(Origin);
		Test.TestTrue(*FString::Printf(TEXT("layout %s loaded"), *Layout), Grid->GetGridSize() == FIntPoint(240, 240));
		return Grid;
	}

	/** Live data chips of the black boxes: big XP chips of the grid's chip class carrying the row ChipXP (a reward, never counted itself). */
	TArray<ARRPickup*> FindChips(UWorld* World, const ARRArenaGrid* Grid, float ChipXP)
	{
		TArray<ARRPickup*> Chips;
		for (TActorIterator<ARRPickup> It(World); It; ++It)
		{
			if (!URRActorPoolSubsystem::IsPooledIdle(*It) && It->GetClass() == Grid->GetBlackBoxChipClass() && FMath::IsNearlyEqual(It->GetXPAmount(), ChipXP))
			{
				Chips.Add(*It);
			}
		}
		return Chips;
	}

	bool IsStanding(const ARRArenaGrid* Grid, FIntPoint Min)
	{
		bool bStanding = true;
		const int32 Side = Grid->GetBlackBoxCells();
		for (int32 Index = 0; Index < Side * Side; ++Index)
		{
			bStanding &= Grid->GetCellType(Min + FIntPoint(Index % Side, Index / Side)) == ERRCellType::BlackBox;
		}
		return bStanding;
	}

	bool IsFloor(const ARRArenaGrid* Grid, FIntPoint Min)
	{
		bool bFloor = true;
		const int32 Side = Grid->GetBlackBoxCells();
		for (int32 Index = 0; Index < Side * Side; ++Index)
		{
			bFloor &= Grid->GetCellType(Min + FIntPoint(Index % Side, Index / Side)) == ERRCellType::Floor;
		}
		return bFloor;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRBlackBoxPlacementTest, "RogueRigs.BlackBox.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRBlackBoxPlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRBlackBoxTests;

	FRRSecondaryObjectiveRow Row;
	if (!TestTrue(TEXT("SecondaryObjectives.csv row BlackBoxes"), URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row)))
	{
		return false;
	}
	TestTrue(TEXT("black boxes are a built type"), URRSecondaryObjectiveSubsystem::GetBuiltTypes().Contains(ERRSecondaryObjectiveType::BlackBoxes));

	const TCHAR* const Layouts[] = { FineLayoutName, TEXT("arena_l2"), TEXT("arena_l3"), TEXT("arena_l4") };
	for (const TCHAR* const Layout : Layouts)
	{
		FTestWorld TestWorld;
		ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, Layout);
		if (!Grid)
		{
			return false;
		}
		TestEqual(*FString::Printf(TEXT("%s: %d black boxes"), Layout, Row.ItemCount), Grid->GetBlackBoxCount(), Row.ItemCount);
		TestEqual(*FString::Printf(TEXT("%s: no armored crate"), Layout), Grid->GetArmoredCrateCount(), 0);
		TestTrue(*FString::Printf(TEXT("%s: row FreeCells 3"), Layout), Row.FreeCells == 3);
		// Walkable floor from the spawn, from the built cells (black boxes block like rock).
		// Task-590 (owner Q4): twice the task-577 size, 4 x 4 cells, the pod drawn x2 above a collision taller than it.
		const int32 Side = Grid->GetBlackBoxCells();
		TestEqual(*FString::Printf(TEXT("%s: black box 4 x 4 cells"), Layout), Side, 4);
		const FIntPoint Size = Grid->GetGridSize();
		TArray<ERRCellType> Types;
		Types.Reserve(Size.X * Size.Y);
		for (int32 Y = 0; Y < Size.Y; ++Y)
		{
			for (int32 X = 0; X < Size.X; ++X)
			{
				Types.Add(Grid->GetCellType(FIntPoint(X, Y)));
			}
		}
		const TArray<int32> PathDistance = RRGridItemPlacement::ComputePathDistances(Types, Size.X, Size.Y, Grid->GetSpawnCell());
		FString Report;
		for (int32 Id = 0; Id < Grid->GetBlackBoxCount(); ++Id)
		{
			const FIntPoint Min = Grid->GetBlackBox(Id)->MinCell;
			bool bCells = true;
			bool bOpen = true;
			for (int32 DY = -Row.FreeCells; DY < Side + Row.FreeCells; ++DY)
			{
				for (int32 DX = -Row.FreeCells; DX < Side + Row.FreeCells; ++DX)
				{
					const FIntPoint Cell = Min + FIntPoint(DX, DY);
					if (DX >= 0 && DX < Side && DY >= 0 && DY < Side)
					{
						bCells &= Grid->GetCellType(Cell) == ERRCellType::BlackBox && Grid->GetBlackBoxId(Cell) == Id;
					}
					else
					{
						bOpen &= Grid->GetCellType(Cell) == ERRCellType::Floor;
					}
				}
			}
			// The floor right beside it is walkable from the spawn (task-569 path rule).
			const FIntPoint Beside = Min - FIntPoint(1, 0);
			const bool bReachable = PathDistance.IsValidIndex(Beside.Y * Size.X + Beside.X) && PathDistance[Beside.Y * Size.X + Beside.X] == 0;
			TestTrue(*FString::Printf(TEXT("%s black box %d: 4 x 4 black box cells"), Layout, Id), bCells);
			TestTrue(*FString::Printf(TEXT("%s black box %d: %d free floor cells all around (measured %d)"), Layout, Id, Row.FreeCells, Grid->GetBlackBox(Id)->FreeCells),
				bOpen && Grid->GetBlackBox(Id)->FreeCells >= Row.FreeCells);
			TestTrue(*FString::Printf(TEXT("%s black box %d: reachable from the spawn"), Layout, Id), bReachable);
			const FIntPoint Spawn = Grid->GetSpawnCell();
			const int32 SpawnDistance = FMath::Max(FMath::Max(Spawn.X - (Min.X + Side - 1), Min.X - Spawn.X), FMath::Max(Spawn.Y - (Min.Y + Side - 1), Min.Y - Spawn.Y));
			TestTrue(*FString::Printf(TEXT("%s black box %d: clear of the arrival extractor (%d cells from the spawn)"), Layout, Id, SpawnDistance), SpawnDistance > 10);
			TestFalse(*FString::Printf(TEXT("%s black box %d: the drone does not dig it"), Layout, Id), Grid->IsDiggableCell(Min));
			TestEqual(*FString::Printf(TEXT("%s black box %d: health (row Health)"), Layout, Id), Grid->GetBlackBox(Id)->Health, Row.Health);
			if (const ARRBlackBox* Actor = Grid->GetBlackBoxActor(Id); TestNotNull(*FString::Printf(TEXT("%s black box %d: display actor"), Layout, Id), Actor))
			{
				const float Half = 0.5f * Side * Grid->GetCellSize();
				const FVector Expected = Grid->GetActorTransform().TransformPosition(FVector((Min.X * Grid->GetCellSize()) + Half, (Min.Y * Grid->GetCellSize()) + Half, 0.f));
				TestTrue(*FString::Printf(TEXT("%s black box %d: actor at the centre of its 4 x 4 cells"), Layout, Id), Actor->GetActorLocation().Equals(Expected, 0.5f));
				TestTrue(*FString::Printf(TEXT("%s black box %d: pod drawn x2"), Layout, Id), Actor->GetBody()->GetComponentScale().Equals(FVector(2.f), 1e-3f));
				// The pod at x2 (bounds) fits its square and stays under the collision top.
				const FBox Bounds = Actor->GetBody()->Bounds.GetBox();
				TestTrue(*FString::Printf(TEXT("%s black box %d: pod within its %.0f uu square (%.0f x %.0f)"), Layout, Id, 2.f * Half, Bounds.GetSize().X, Bounds.GetSize().Y),
					Bounds.GetSize().X <= 2.f * Half + 1.f && Bounds.GetSize().Y <= 2.f * Half + 1.f && Bounds.GetSize().X > Half);
			}
			Report += FString::Printf(TEXT(" (%d, %d) free %d;"), Min.X, Min.Y, Grid->GetBlackBox(Id)->FreeCells);
		}
		const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
		if (TestNotNull(TEXT("secondary objective subsystem"), Objective))
		{
			TestEqual(*FString::Printf(TEXT("%s: objective type"), Layout), Objective->GetType(), ERRSecondaryObjectiveType::BlackBoxes);
			TestEqual(*FString::Printf(TEXT("%s: counter text"), Layout), Objective->GetCounterText().ToString(), FString::Printf(TEXT("%s 0/%d"), *Row.Label, Row.TargetCount));
		}
		AddInfo(FString::Printf(TEXT("%s: %d black boxes, cells and free rings:%s"), Layout, Grid->GetBlackBoxCount(), *Report));

		// Same layout and seed: same black boxes; items off: none.
		ARRArenaGrid* Same = SpawnLevelGrid(*this, TestWorld, Layout);
		ARRArenaGrid* Off = SpawnLevelGrid(*this, TestWorld, Layout, /*bForce*/ true, /*bPlaceItems*/ false);
		if (Same && Off)
		{
			bool bSame = Same->GetBlackBoxCount() == Grid->GetBlackBoxCount();
			for (int32 Id = 0; bSame && Id < Grid->GetBlackBoxCount(); ++Id)
			{
				bSame &= Same->GetBlackBox(Id)->MinCell == Grid->GetBlackBox(Id)->MinCell;
			}
			TestTrue(*FString::Printf(TEXT("%s: deterministic"), Layout), bSame);
			TestEqual(*FString::Printf(TEXT("%s: none when off"), Layout), Off->GetBlackBoxCount(), 0);
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRBlackBoxShotsTest, "RogueRigs.BlackBox.Shots",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRBlackBoxShotsTest::RunTest(const FString& Parameters)
{
	using namespace RRBlackBoxTests;

	FRRSecondaryObjectiveRow Row;
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row)
		|| !TestTrue(TEXT("black boxes placed"), Grid->GetBlackBoxCount() >= Row.TargetCount) || !TestEqual(TEXT("row Health"), Row.Health, 150.f))
	{
		return false;
	}
	const FIntPoint Min = Grid->GetBlackBox(0)->MinCell;
	ARRBlackBox* Actor = Grid->GetBlackBoxActor(0);
	if (!TestNotNull(TEXT("display actor"), Actor))
	{
		return false;
	}
	TestFalse(TEXT("no health bar before the first hit"), Actor->IsHealthBarShown());

	// The drone no longer digs it: no dig target, no terrain damage.
	TestFalse(TEXT("not diggable"), Grid->IsDiggableCell(Min));
	TestFalse(TEXT("drone damage refused"), Grid->ApplyTerrainDamage(Min, 100.f, ERRTerrainDamageSource::Drone));
	TestFalse(TEXT("drone destruction refused"), Grid->DestroyCell(Min, ERRTerrainDamageSource::Drone));
	TestEqual(TEXT("health untouched by the drone"), Grid->GetBlackBox(0)->Health, Row.Health);

	// A shot on any of its cells lowers the health of the whole box and shows the hit.
	URRDamageNumberSubsystem* Numbers = TestWorld.Get()->GetSubsystem<URRDamageNumberSubsystem>();
	const int32 NumbersBefore = Numbers ? Numbers->GetPendingCount() + Numbers->GetTotalPushedCount() : 0;
	TestFalse(TEXT("first shot does not destroy it"), Grid->ApplyShotDamage(Min + FIntPoint(1, 1), 25.f));
	TestEqual(TEXT("health 150 - 25"), Grid->GetBlackBox(0)->Health, Row.Health - 25.f);
	TestTrue(TEXT("white flash on"), Actor->IsFlashing());
	TestTrue(TEXT("health bar shown after the first hit"), Actor->IsHealthBarShown());
	TestEqual(TEXT("health bar fraction"), Actor->GetHealthBarFraction(), (Row.Health - 25.f) / Row.Health);
	if (Numbers && Numbers->AreNumbersShown())
	{
		TestEqual(TEXT("one damage number per hit"), Numbers->GetPendingCount() + Numbers->GetTotalPushedCount(), NumbersBefore + 1);
	}
	Actor->EndFlash();
	TestFalse(TEXT("flash ends"), Actor->IsFlashing());

	// Shots until 0: it breaks apart at once and counts, without waiting for the chip.
	int32 Shots = 1;
	bool bDestroyed = false;
	while (!bDestroyed && Shots < 100)
	{
		++Shots;
		bDestroyed = Grid->ApplyShotDamage(Min, 25.f);
	}
	TestEqual(TEXT("destroyed by the 6th shot of 25"), Shots, 6);
	TestTrue(TEXT("destroyed"), Grid->GetBlackBox(0)->bOpened);
	TestTrue(TEXT("its 16 cells are floor"), IsFloor(Grid, Min));
	TestTrue(TEXT("display actor broken"), Actor->IsBroken());
	TestFalse(TEXT("health bar hidden once broken"), Actor->IsHealthBarShown());
	TestEqual(TEXT("counter 1 at the destruction"), Objective->GetCount(), 1);
	TestFalse(TEXT("a destroyed black box takes no more shots"), Grid->ApplyShotDamage(Min, 25.f));
	TestFalse(TEXT("nor explosions"), Grid->DamageBlackBox(0, 40.f, ERRTerrainDamageSource::Kamikaze));
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TArray<ARRPickup*> Chips = FindChips(TestWorld.Get(), Grid, Row.ChipXP);
	if (!TestEqual(TEXT("one data chip popped"), Chips.Num(), 1))
	{
		return false;
	}
	TestEqual(TEXT("data chip is an XP pickup"), Chips[0]->GetPickupType(), ERRPickupType::XP);
	TestEqual(TEXT("the chip does not count itself"), Chips[0]->GetSecondaryObjectiveItem(), static_cast<uint8>(0));

	// Picking the chip up gives its XP and leaves the counter at 1.
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, Min);
	if (!TestNotNull(TEXT("miner"), Miner) || !RRTestHarness::PossessWithPlayerController(*this, TestWorld, Miner))
	{
		return false;
	}
	for (int32 Frame = 0; Frame < 360 && FindChips(TestWorld.Get(), Grid, Row.ChipXP).Num() > 0; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("chip picked up"), FindChips(TestWorld.Get(), Grid, Row.ChipXP).Num(), 0);
	TestEqual(TEXT("counter still 1 after the pickup"), Objective->GetCount(), 1);
	AddInfo(FString::Printf(TEXT("black box (%d, %d) destroyed by %d shots of 25, chip %.0f XP, counter '%s'"), Min.X, Min.Y, Shots, Row.ChipXP,
		*Objective->GetCounterText().ToString()));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRBlackBoxExplosionTest, "RogueRigs.BlackBox.Explosion",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRBlackBoxExplosionTest::RunTest(const FString& Parameters)
{
	using namespace RRBlackBoxTests;

	FRRSecondaryObjectiveRow Row;
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row)
		|| !TestTrue(TEXT("black boxes placed"), Grid->GetBlackBoxCount() >= 2))
	{
		return false;
	}
	// The terrain pass of an explosion leaves the black box standing: it takes the explosion's damage instead.
	const FIntPoint Min = Grid->GetBlackBox(0)->MinCell;
	Grid->DestroyCellsInRadius(Grid->GetCellCenter(Min.X, Min.Y), 10.f, ERRTerrainDamageSource::Barrel);
	TestTrue(TEXT("terrain pass: black box 0 still standing"), IsStanding(Grid, Min) && !Grid->GetBlackBox(0)->bOpened);
	TestEqual(TEXT("one box in the radius"), Grid->DamageBlackBoxesInRadius(Grid->GetCellCenter(Min.X, Min.Y), 10.f, 40.f, ERRTerrainDamageSource::Barrel), 1);
	TestEqual(TEXT("health 150 - 40"), Grid->GetBlackBox(0)->Health, Row.Health - 40.f);
	TestEqual(TEXT("black box 1 untouched"), Grid->GetBlackBox(1)->Health, Row.Health);
	int32 Explosions = 1;
	while (!Grid->GetBlackBox(0)->bOpened && Explosions < 20)
	{
		++Explosions;
		Grid->DamageBlackBoxesInRadius(Grid->GetBlackBoxCenter(0), 50.f, 40.f, ERRTerrainDamageSource::Kamikaze);
	}
	TestEqual(TEXT("destroyed by the 4th explosion of 40"), Explosions, 4);
	TestTrue(TEXT("its 16 cells are floor"), IsFloor(Grid, Min));
	TestEqual(TEXT("counter 1"), Objective->GetCount(), 1);

	// The extractor removes a black box without counting it; its chip appears at rest.
	const FIntPoint Second = Grid->GetBlackBox(1)->MinCell;
	TestTrue(TEXT("extractor removes black box 1"), Grid->DestroyCell(Second, ERRTerrainDamageSource::Extractor));
	TestTrue(TEXT("its cells are floor"), IsFloor(Grid, Second));
	TestEqual(TEXT("extractor removal not counted"), Objective->GetCount(), 1);
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("one chip per black box"), FindChips(TestWorld.Get(), Grid, Row.ChipXP).Num(), 2);
	TestEqual(TEXT("destroyed count"), Grid->GetOpenedBlackBoxCount(), 2);
	return true;
}

#endif
