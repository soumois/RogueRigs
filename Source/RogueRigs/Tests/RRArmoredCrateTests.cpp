// Rogue Rigs - automation tests of the armored crates and the secondary objective (task-557): placement on the 4 level layouts,
// explosion-only opening with the Duskite drop, and the counter with its luck reward.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "EngineUtils.h"
#include "GAS/RRPlayerAttributeSet.h"
#include "AbilitySystemComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Objectives/RRArmoredCrate.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickup.h"
#include "Pickups/RRPickupSubsystem.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "Upgrades/RRUpgradeComponent.h"

namespace RRArmoredCrateTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** BP_ArenaGrid on a 240 x 240 level layout at the game cell size, ore veins on, seed 1. */
	ARRArenaGrid* SpawnLevelGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FString& Layout, bool bPlaceCrates = true)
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
		FGridAccess::PlaceArmoredCratesOf(Grid) = bPlaceCrates;
		// Task-558: the draw also gives black boxes; these tests are about the crates.
		FGridAccess::ForcedSecondaryObjectiveOf(Grid) = static_cast<uint8>(ERRSecondaryObjectiveType::ArmoredCrates);
		if (!FGridAccess::OreClassRef(Grid))
		{
			FGridAccess::OreClassRef(Grid) = LoadTestClass<ARRPickup>(Test, OrePickupClassPath);
		}
		Grid->FinishSpawning(Origin);
		Test.TestTrue(*FString::Printf(TEXT("layout %s loaded"), *Layout), Grid->GetGridSize() == FIntPoint(240, 240));
		return Grid;
	}

	/** Live ore pickups and the sum of their values. */
	int32 CountOre(UWorld* World, int32& OutValue)
	{
		int32 Count = 0;
		OutValue = 0;
		for (TActorIterator<ARRPickup> It(World); It; ++It)
		{
			if (!URRActorPoolSubsystem::IsPooledIdle(*It) && It->GetPickupType() == ERRPickupType::Ore)
			{
				++Count;
				OutValue += It->GetOreValue();
			}
		}
		return Count;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArmoredCratePlacementTest, "RogueRigs.ArmoredCrate.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRArmoredCratePlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRArmoredCrateTests;

	FRRSecondaryObjectiveRow Row;
	if (!TestTrue(TEXT("SecondaryObjectives.csv row ArmoredCrates"), URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::ArmoredCrates, Row)))
	{
		return false;
	}
	// Task-558, task-559, task-583: the draw picks among the built types (armored crates, black boxes, special barrels; rare ore
	// out until task-579), the same for the same level and seed.
	TestEqual(TEXT("draw: built types"), URRSecondaryObjectiveSubsystem::GetBuiltTypes().Num(), 3);
	TestEqual(TEXT("draw: deterministic"), URRSecondaryObjectiveSubsystem::DrawType(3, 7), URRSecondaryObjectiveSubsystem::DrawType(3, 7));
	{
		TSet<ERRSecondaryObjectiveType> Drawn;
		for (int32 Level = 1; Level <= 4; ++Level)
		{
			for (int32 Seed = 1; Seed <= 8; ++Seed)
			{
				Drawn.Add(URRSecondaryObjectiveSubsystem::DrawType(Level, Seed));
			}
		}
		TestTrue(TEXT("draw: crates, black boxes and special barrels all drawn over 32 level-seed pairs"), Drawn.Contains(ERRSecondaryObjectiveType::ArmoredCrates)
			&& Drawn.Contains(ERRSecondaryObjectiveType::BlackBoxes) && Drawn.Contains(ERRSecondaryObjectiveType::SpecialBarrels));
	}

	const TCHAR* const Layouts[] = { FineLayoutName, TEXT("arena_l2"), TEXT("arena_l3"), TEXT("arena_l4") };
	for (const TCHAR* const Layout : Layouts)
	{
		FTestWorld TestWorld;
		ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, Layout);
		if (!Grid)
		{
			return false;
		}
		TestEqual(*FString::Printf(TEXT("%s: %d crates"), Layout, Row.ItemCount), Grid->GetArmoredCrateCount(), Row.ItemCount);
		FString Report;
		for (int32 Id = 0; Id < Grid->GetArmoredCrateCount(); ++Id)
		{
			const FIntPoint Min = Grid->GetArmoredCrate(Id)->MinCell;
			bool bCells = true;
			bool bRing = true;
			for (int32 DY = -1; DY <= 2; ++DY)
			{
				for (int32 DX = -1; DX <= 2; ++DX)
				{
					const FIntPoint Cell = Min + FIntPoint(DX, DY);
					const bool bInside = DX >= 0 && DX <= 1 && DY >= 0 && DY <= 1;
					if (bInside)
					{
						bCells &= Grid->GetCellType(Cell) == ERRCellType::ArmoredCrate && Grid->GetArmoredCrateId(Cell) == Id;
					}
					else
					{
						bRing &= Grid->GetCellType(Cell) == ERRCellType::Floor;
					}
				}
			}
			TestTrue(*FString::Printf(TEXT("%s crate %d: 2 x 2 crate cells"), Layout, Id), bCells);
			TestTrue(*FString::Printf(TEXT("%s crate %d: floor ring around it"), Layout, Id), bRing);
			// Nearest barrel measured again from the cells.
			const FVector Center = Grid->GetArmoredCrateCenter(Id);
			double Nearest = TNumericLimits<double>::Max();
			for (int32 Y = 0; Y < 240; ++Y)
			{
				for (int32 X = 0; X < 240; ++X)
				{
					if (Grid->GetCellType(FIntPoint(X, Y)) == ERRCellType::Barrel)
					{
						Nearest = FMath::Min(Nearest, FVector::Dist2D(Grid->GetCellCenter(X, Y), Center));
					}
				}
			}
			TestTrue(*FString::Printf(TEXT("%s crate %d: barrel within %.0f uu (%.0f)"), Layout, Id, Row.BarrelMaxDistance, Nearest), Nearest <= Row.BarrelMaxDistance + 0.5);
			TestFalse(*FString::Printf(TEXT("%s crate %d: the drone cannot dig it"), Layout, Id), Grid->IsDiggableCell(Min));
			TestNotNull(*FString::Printf(TEXT("%s crate %d: display actor"), Layout, Id), Grid->GetArmoredCrateActor(Id));
			Report += FString::Printf(TEXT(" (%d, %d) %.0f uu;"), Min.X, Min.Y, Nearest);
		}
		const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
		if (TestNotNull(TEXT("secondary objective subsystem"), Objective))
		{
			TestEqual(*FString::Printf(TEXT("%s: objective type"), Layout), Objective->GetType(), ERRSecondaryObjectiveType::ArmoredCrates);
			TestEqual(*FString::Printf(TEXT("%s: target"), Layout), Objective->GetTarget(), FMath::Min(Row.TargetCount, Grid->GetArmoredCrateCount()));
			TestEqual(*FString::Printf(TEXT("%s: counter text"), Layout), Objective->GetCounterText().ToString(), FString::Printf(TEXT("%s 0/%d"), *Row.Label, Row.TargetCount));
		}
		AddInfo(FString::Printf(TEXT("%s: %d crates, nearest barrel per crate:%s"), Layout, Grid->GetArmoredCrateCount(), *Report));

		// Same layout and seed: same crates; crates off: none.
		ARRArenaGrid* Same = SpawnLevelGrid(*this, TestWorld, Layout);
		ARRArenaGrid* Off = SpawnLevelGrid(*this, TestWorld, Layout, /*bPlaceCrates*/ false);
		if (Same && Off)
		{
			bool bSame = Same->GetArmoredCrateCount() == Grid->GetArmoredCrateCount();
			for (int32 Id = 0; bSame && Id < Grid->GetArmoredCrateCount(); ++Id)
			{
				bSame &= Same->GetArmoredCrate(Id)->MinCell == Grid->GetArmoredCrate(Id)->MinCell;
			}
			TestTrue(*FString::Printf(TEXT("%s: deterministic"), Layout), bSame);
			TestEqual(*FString::Printf(TEXT("%s: none when off"), Layout), Off->GetArmoredCrateCount(), 0);
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArmoredCrateOpeningTest, "RogueRigs.ArmoredCrate.Opening",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRArmoredCrateOpeningTest::RunTest(const FString& Parameters)
{
	using namespace RRArmoredCrateTests;

	FRRSecondaryObjectiveRow Row;
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::ArmoredCrates, Row)
		|| !TestTrue(TEXT("crates placed"), Grid->GetArmoredCrateCount() >= Row.TargetCount))
	{
		return false;
	}
	const FIntPoint Min = Grid->GetArmoredCrate(0)->MinCell;

	// Dig, shots and a plain destroy request leave it standing.
	TestFalse(TEXT("drone damage refused"), Grid->ApplyTerrainDamage(Min, 100.f, ERRTerrainDamageSource::Drone));
	TestFalse(TEXT("shot damage refused"), Grid->ApplyShotDamage(Min, 100.f));
	TestFalse(TEXT("shot destroy refused"), Grid->DestroyCell(Min, ERRTerrainDamageSource::Shot));
	TestFalse(TEXT("drone destroy refused"), Grid->DestroyCell(Min + FIntPoint(1, 1), ERRTerrainDamageSource::Drone));
	TestEqual(TEXT("still a crate"), Grid->GetCellType(Min), ERRCellType::ArmoredCrate);
	TestEqual(TEXT("nothing opened"), Grid->GetOpenedArmoredCrateCount(), 0);

	// A barrel explosion whose radius reaches one cell of it opens the whole crate.
	int32 OpenedEvents = 0;
	const FVector OneCell = Grid->GetCellCenter(Min.X, Min.Y);
	Grid->DestroyCellsInRadius(OneCell, 10.f, ERRTerrainDamageSource::Barrel);
	for (int32 DY = 0; DY < 2; ++DY)
	{
		for (int32 DX = 0; DX < 2; ++DX)
		{
			TestEqual(TEXT("crate cell is floor"), Grid->GetCellType(Min + FIntPoint(DX, DY)), ERRCellType::Floor);
		}
	}
	TestTrue(TEXT("crate 0 opened"), Grid->GetArmoredCrate(0)->bOpened);
	TestEqual(TEXT("counter 1"), Objective->GetCount(), 1);
	const ARRArmoredCrate* Actor = Grid->GetArmoredCrateActor(0);
	TestTrue(TEXT("display actor opened"), !Actor || Actor->IsOpened());
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	int32 Value = 0;
	const int32 Count = CountOre(TestWorld.Get(), Value);
	TestEqual(TEXT("Duskite popped"), Value, Row.DuskiteDrop);
	AddInfo(FString::Printf(TEXT("crate (%d, %d) opened: %d ore pickups worth %d"), Min.X, Min.Y, Count, Value));
	TestFalse(TEXT("an opened crate does not open twice"), Grid->DestroyCell(Min, ERRTerrainDamageSource::Kamikaze));
	TestEqual(TEXT("counter still 1"), Objective->GetCount(), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRArmoredCrateObjectiveTest, "RogueRigs.ArmoredCrate.Objective",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRArmoredCrateObjectiveTest::RunTest(const FString& Parameters)
{
	using namespace RRArmoredCrateTests;

	FRRSecondaryObjectiveRow Row;
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !Objective || !URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::ArmoredCrates, Row))
	{
		return false;
	}
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, Grid->GetSpawnCell());
	UAbilitySystemComponent* ASC = Miner ? Miner->GetAbilitySystemComponent() : nullptr;
	if (!TestNotNull(TEXT("miner ASC"), ASC))
	{
		return false;
	}
	const float LuckBefore = ASC->GetNumericAttribute(URRPlayerAttributeSet::GetLuckAttribute());
	for (int32 Id = 0; Id < Row.TargetCount; ++Id)
	{
		TestFalse(*FString::Printf(TEXT("not finished before crate %d"), Id), Objective->IsCompleted());
		Grid->DestroyCellsInRadius(Grid->GetArmoredCrateCenter(Id), 50.f, Id % 2 == 0 ? ERRTerrainDamageSource::Barrel : ERRTerrainDamageSource::Kamikaze);
		TestEqual(*FString::Printf(TEXT("counter %d"), Id + 1), Objective->GetCount(), Id + 1);
	}
	TestTrue(TEXT("finished at the target"), Objective->IsCompleted());
	TestTrue(TEXT("reward given"), Objective->WasRewardGranted());
	const float LuckAfter = ASC->GetNumericAttribute(URRPlayerAttributeSet::GetLuckAttribute());
	TestTrue(*FString::Printf(TEXT("luck +%.1f (%.2f -> %.2f)"), Row.LuckReward, LuckBefore, LuckAfter), FMath::IsNearlyEqual(LuckAfter - LuckBefore, Row.LuckReward, 0.01f));
	const TArray<FRRUpgradeCard>& Picked = Miner->GetUpgrades()->GetPickedUpgrades();
	TestTrue(TEXT("luck card recorded for the run snapshot"), Picked.Num() > 0 && Picked.Last().Stat == ERRUpgradeStat::Luck && FMath::IsNearlyEqual(Picked.Last().Value, Row.LuckReward));

	// The last crate counts but gives nothing more.
	if (Grid->GetArmoredCrateCount() > Row.TargetCount)
	{
		Grid->DestroyCellsInRadius(Grid->GetArmoredCrateCenter(Row.TargetCount), 50.f, ERRTerrainDamageSource::Barrel);
		TestEqual(TEXT("luck unchanged after the target"), ASC->GetNumericAttribute(URRPlayerAttributeSet::GetLuckAttribute()), LuckAfter);
	}
	AddInfo(FString::Printf(TEXT("counter '%s', luck %.1f -> %.1f"), *Objective->GetCounterText().ToString(), LuckBefore, LuckAfter));
	return true;
}

#endif
