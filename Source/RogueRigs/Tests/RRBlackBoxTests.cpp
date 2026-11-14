// Rogue Rigs - automation tests of the black boxes (task-558): placement deep in rock on the 4 level layouts, the 2 s dig of the
// 4 cells as one, explosion freeing, the data chip (big XP chip, row ChipXP) and the counter on its pickup.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "Grid/RRArenaGrid.h"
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

	bool IsRockMassType(ERRCellType Type)
	{
		return Type == ERRCellType::Rock || Type == ERRCellType::Ore || Type == ERRCellType::HealOre || Type == ERRCellType::SpecialOre;
	}

	/** Live data chips of the black boxes (pickups counting for BlackBoxes). */
	TArray<ARRPickup*> FindChips(UWorld* World)
	{
		TArray<ARRPickup*> Chips;
		for (TActorIterator<ARRPickup> It(World); It; ++It)
		{
			if (!URRActorPoolSubsystem::IsPooledIdle(*It) && It->GetSecondaryObjectiveItem() == static_cast<uint8>(ERRSecondaryObjectiveType::BlackBoxes))
			{
				Chips.Add(*It);
			}
		}
		return Chips;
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
		FString Report;
		for (int32 Id = 0; Id < Grid->GetBlackBoxCount(); ++Id)
		{
			const FIntPoint Min = Grid->GetBlackBox(Id)->MinCell;
			bool bCells = true;
			bool bBuried = true;
			for (int32 DY = -Row.BurialDepth; DY <= 1 + Row.BurialDepth; ++DY)
			{
				for (int32 DX = -Row.BurialDepth; DX <= 1 + Row.BurialDepth; ++DX)
				{
					const FIntPoint Cell = Min + FIntPoint(DX, DY);
					if (DX >= 0 && DX <= 1 && DY >= 0 && DY <= 1)
					{
						bCells &= Grid->GetCellType(Cell) == ERRCellType::BlackBox && Grid->GetBlackBoxId(Cell) == Id;
					}
					else
					{
						bBuried &= IsRockMassType(Grid->GetCellType(Cell));
					}
				}
			}
			// Measured again from the cells: rings of rock until the first open cell.
			int32 Depth = 0;
			for (bool bRing = true; bRing && Depth < 40; )
			{
				const int32 Ring = Depth + 1;
				for (int32 DY = -Ring; bRing && DY <= 1 + Ring; ++DY)
				{
					for (int32 DX = -Ring; bRing && DX <= 1 + Ring; ++DX)
					{
						if ((DX == -Ring || DX == 1 + Ring || DY == -Ring || DY == 1 + Ring) && !IsRockMassType(Grid->GetCellType(Min + FIntPoint(DX, DY))))
						{
							bRing = false;
						}
					}
				}
				Depth += bRing ? 1 : 0;
			}
			TestTrue(*FString::Printf(TEXT("%s black box %d: 2 x 2 black box cells"), Layout, Id), bCells);
			TestTrue(*FString::Printf(TEXT("%s black box %d: at least %d cells of rock all around (depth %d)"), Layout, Id, Row.BurialDepth, Depth), bBuried && Depth >= Row.BurialDepth);
			TestTrue(*FString::Printf(TEXT("%s black box %d: the drone can dig it"), Layout, Id), Grid->IsDiggableCell(Min));
			TestNotNull(*FString::Printf(TEXT("%s black box %d: display actor"), Layout, Id), Grid->GetBlackBoxActor(Id));
			Report += FString::Printf(TEXT(" (%d, %d) depth %d;"), Min.X, Min.Y, Depth);
		}
		const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
		if (TestNotNull(TEXT("secondary objective subsystem"), Objective))
		{
			TestEqual(*FString::Printf(TEXT("%s: objective type"), Layout), Objective->GetType(), ERRSecondaryObjectiveType::BlackBoxes);
			TestEqual(*FString::Printf(TEXT("%s: counter text"), Layout), Objective->GetCounterText().ToString(), FString::Printf(TEXT("%s 0/%d"), *Row.Label, Row.TargetCount));
		}
		AddInfo(FString::Printf(TEXT("%s: %d black boxes, cells and burial depth:%s"), Layout, Grid->GetBlackBoxCount(), *Report));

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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRBlackBoxDigTest, "RogueRigs.BlackBox.Dig",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRBlackBoxDigTest::RunTest(const FString& Parameters)
{
	using namespace RRBlackBoxTests;

	FRRSecondaryObjectiveRow Row;
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::BlackBoxes, Row)
		|| !TestTrue(TEXT("black boxes placed"), Grid->GetBlackBoxCount() >= Row.TargetCount))
	{
		return false;
	}
	const FIntPoint Min = Grid->GetBlackBox(0)->MinCell;

	// The drone expands a dug cell to the whole black box (as a deposit): 4 cells.
	TArray<FIntPoint> Targets;
	TestEqual(TEXT("dig targets: the 4 cells"), Grid->GetDepositCells(Min + FIntPoint(1, 0), Targets), 4);
	TestFalse(TEXT("shots do not damage it"), Grid->ApplyShotDamage(Min, 100.f));

	// Dig frame by frame as the drone does (every target takes DeltaSeconds per tick at mining speed 1).
	int32 Frames = 0;
	while (!Grid->GetBlackBox(0)->bOpened && Frames < 600)
	{
		++Frames;
		Grid->GetDepositCells(Min, Targets);
		for (const FIntPoint& Cell : Targets)
		{
			Grid->ApplyTerrainDamage(Cell, FrameSeconds, ERRTerrainDamageSource::Drone);
		}
	}
	const int32 Expected = FMath::RoundToInt32(FGridAccess::BlackBoxHealthOf(Grid) / FrameSeconds);
	TestTrue(*FString::Printf(TEXT("dug out in %d frames (expected %d +- 1, %.1f s)"), Frames, Expected, FGridAccess::BlackBoxHealthOf(Grid)), FMath::Abs(Frames - Expected) <= 1);
	for (int32 DY = 0; DY < 2; ++DY)
	{
		for (int32 DX = 0; DX < 2; ++DX)
		{
			TestEqual(TEXT("black box cell is floor"), Grid->GetCellType(Min + FIntPoint(DX, DY)), ERRCellType::Floor);
		}
	}
	const ARRBlackBox* Actor = Grid->GetBlackBoxActor(0);
	TestTrue(TEXT("display actor opened"), !Actor || Actor->IsOpened());
	TestEqual(TEXT("counter 0 until the chip is picked up"), Objective->GetCount(), 0);
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TArray<ARRPickup*> Chips = FindChips(TestWorld.Get());
	if (!TestEqual(TEXT("one data chip popped"), Chips.Num(), 1))
	{
		return false;
	}
	TestEqual(TEXT("data chip is an XP pickup"), Chips[0]->GetPickupType(), ERRPickupType::XP);
	TestEqual(TEXT("data chip XP (row ChipXP)"), Chips[0]->GetXPAmount(), Row.ChipXP);
	TestTrue(TEXT("data chip is the big XP chip class"), Chips[0]->GetClass() == Grid->GetBlackBoxChipClass());
	TestFalse(TEXT("an opened black box does not open twice"), Grid->DestroyCell(Min, ERRTerrainDamageSource::Kamikaze));

	// The miner picks it up: the counter goes up.
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, Min);
	if (!TestNotNull(TEXT("miner"), Miner))
	{
		return false;
	}
	// Pickups find the miner as the player 0 pawn: a player controller (no local player) possesses it.
	APlayerController* Controller = TestWorld.Spawn<APlayerController>(APlayerController::StaticClass(), Miner->GetActorLocation());
	if (!TestNotNull(TEXT("player controller"), Controller))
	{
		return false;
	}
	Controller->Possess(Miner);
	for (int32 Frame = 0; Frame < 360 && Objective->GetCount() == 0; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("counter 1 after the pickup"), Objective->GetCount(), 1);
	TestEqual(TEXT("no chip left"), FindChips(TestWorld.Get()).Num(), 0);
	AddInfo(FString::Printf(TEXT("black box (%d, %d) dug out in %d frames, chip %.0f XP, counter '%s'"), Min.X, Min.Y, Frames, Row.ChipXP,
		*Objective->GetCounterText().ToString()));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRBlackBoxExplosionTest, "RogueRigs.BlackBox.Explosion",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRBlackBoxExplosionTest::RunTest(const FString& Parameters)
{
	using namespace RRBlackBoxTests;

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	if (!Grid || !TestTrue(TEXT("black boxes placed"), Grid->GetBlackBoxCount() >= 2))
	{
		return false;
	}
	// An explosion whose radius reaches one cell frees the whole black box; a kamikaze frees the second.
	const FIntPoint Min = Grid->GetBlackBox(0)->MinCell;
	Grid->DestroyCellsInRadius(Grid->GetCellCenter(Min.X, Min.Y), 10.f, ERRTerrainDamageSource::Barrel);
	TestTrue(TEXT("black box 0 freed by a barrel"), Grid->GetBlackBox(0)->bOpened);
	TestEqual(TEXT("its 4 cells are floor"), Grid->GetCellType(Min + FIntPoint(1, 1)), ERRCellType::Floor);
	Grid->DestroyCellsInRadius(Grid->GetBlackBoxCenter(1), 50.f, ERRTerrainDamageSource::Kamikaze);
	TestTrue(TEXT("black box 1 freed by a kamikaze"), Grid->GetBlackBox(1)->bOpened);
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("one chip per black box"), FindChips(TestWorld.Get()).Num(), 2);
	TestEqual(TEXT("opened count"), Grid->GetOpenedBlackBoxCount(), 2);
	return true;
}

#endif
