// Rogue Rigs - automation tests of the rare ore veins (task-579): draw (out of it since task-583), placement in walls along paths on the 4 level layouts
// (row RareOre), drone dig in about 2 s, one shard per vein (no Duskite, no XP), the pickup counts, 5 pickups finish the objective.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "EngineUtils.h"
#include "Grid/RRArenaGrid.h"
#include "Objectives/RRRareOreVein.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Pickups/RRPickup.h"
#include "Player/RRMiner.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"

namespace RRRareOreTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** BP_ArenaGrid on a 240 x 240 level layout at the game cell size, seed 1, rare ore forced (items off when bPlaceItems is false;
	 *  Forced 0 = the level's own draw). */
	ARRArenaGrid* SpawnLevelGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FString& Layout, bool bPlaceItems = true,
		uint8 Forced = static_cast<uint8>(ERRSecondaryObjectiveType::RareOre))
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
		FGridAccess::ForcedSecondaryObjectiveOf(Grid) = Forced;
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

	/** Live pickups of the world: the rare ore shards (they count for RareOre) and, apart, every other pickup of OtherClass. */
	TArray<ARRPickup*> FindPickups(UWorld* World, bool bShards, UClass* OtherClass = nullptr)
	{
		TArray<ARRPickup*> Found;
		for (TActorIterator<ARRPickup> It(World); It; ++It)
		{
			if (URRActorPoolSubsystem::IsPooledIdle(*It) || It->GetPhase() == ERRPickupPhase::Collected)
			{
				continue;
			}
			const bool bShard = It->GetSecondaryObjectiveItem() == static_cast<uint8>(ERRSecondaryObjectiveType::RareOre);
			if (bShards ? bShard : (!bShard && (!OtherClass || It->GetClass() == OtherClass)))
			{
				Found.Add(*It);
			}
		}
		return Found;
	}

	/** Moves Miner onto the floor in front of rare vein Id (two cells out) and ticks until no shard is left, at most Seconds. */
	bool CollectShards(const FTestWorld& TestWorld, const ARRArenaGrid* Grid, ARRMiner* Miner, int32 Id, float Seconds)
	{
		const FRRGridRareVein* RareVein = Grid->GetRareVein(Id);
		FIntPoint Floor = RareVein->Cell + RareVein->FloorSide;
		if (Grid->GetCellType(Floor + RareVein->FloorSide) == ERRCellType::Floor)
		{
			Floor += RareVein->FloorSide;
		}
		const FVector Location = Grid->GetCellCenter(Floor.X, Floor.Y);
		Miner->SetActorLocation(FVector(Location.X, Location.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
		const int32 MaxFrames = FMath::CeilToInt32(Seconds / FrameSeconds);
		for (int32 Frame = 0; Frame < MaxFrames && FindPickups(TestWorld.Get(), /*bShards*/ true).Num() > 0; ++Frame)
		{
			TestWorld.Tick();
		}
		return FindPickups(TestWorld.Get(), /*bShards*/ true).Num() == 0;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRareOrePlacementTest, "RogueRigs.RareOre.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRareOrePlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRRareOreTests;

	FRRSecondaryObjectiveRow Row;
	if (!TestTrue(TEXT("SecondaryObjectives.csv row RareOre"), URRSecondaryObjectiveSubsystem::GetRow(ERRSecondaryObjectiveType::RareOre, Row)))
	{
		return false;
	}
	TestEqual(TEXT("row: label"), Row.Label, FString(TEXT("RARE ORE")));
	TestEqual(TEXT("row: 10 per level"), Row.ItemCount, 10);
	TestEqual(TEXT("row: 5 to collect"), Row.TargetCount, 5);
	TestNearlyEqual(TEXT("row: 2 s dig"), Row.Health, 2.f);
	TestNearlyEqual(TEXT("row: +3 luck"), Row.LuckReward, 3.f);
	TestEqual(TEXT("row: no Duskite"), Row.DuskiteDrop, 0);

	// Rare ore is out of the draw until its meshes are integrated (owner 2026-11-22, task-583); task-579 restores the draw and
	// these two checks (built type, drawn at least once). The placement below forces the type.
	TestFalse(TEXT("rare ore is not a built type"), URRSecondaryObjectiveSubsystem::GetBuiltTypes().Contains(ERRSecondaryObjectiveType::RareOre));
	{
		int32 RareDraws = 0;
		for (int32 Level = 1; Level <= 4; ++Level)
		{
			for (int32 Seed = 1; Seed <= 16; ++Seed)
			{
				RareDraws += URRSecondaryObjectiveSubsystem::DrawType(Level, Seed) == ERRSecondaryObjectiveType::RareOre ? 1 : 0;
			}
		}
		TestEqual(*FString::Printf(TEXT("draw: rare ore drawn %d times over 64 level-seed pairs"), RareDraws), RareDraws, 0);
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
		TestEqual(*FString::Printf(TEXT("%s: %d rare veins"), Layout, Row.ItemCount), Grid->GetRareVeinCount(), Row.ItemCount);
		TestEqual(*FString::Printf(TEXT("%s: no special barrel"), Layout), Grid->GetSpecialBarrelCount(), 0);
		const FIntPoint Spawn = Grid->GetSpawnCell();
		FString Report;
		for (int32 Id = 0; Id < Grid->GetRareVeinCount(); ++Id)
		{
			const FRRGridRareVein* RareVein = Grid->GetRareVein(Id);
			const FIntPoint Cell = RareVein->Cell;
			const FIntPoint Side = RareVein->FloorSide;
			const FIntPoint Along(Side.Y, Side.X);
			TestEqual(*FString::Printf(TEXT("%s rare vein %d: a special ore cell"), Layout, Id), Grid->GetCellType(Cell), ERRCellType::SpecialOre);
			TestEqual(*FString::Printf(TEXT("%s rare vein %d: id"), Layout, Id), Grid->GetRareVeinId(Cell), Id);
			TestEqual(*FString::Printf(TEXT("%s rare vein %d: open floor on its face"), Layout, Id), Grid->GetCellType(Cell + Side), ERRCellType::Floor);
			TestTrue(*FString::Printf(TEXT("%s rare vein %d: in a wall (rock behind and along)"), Layout, Id), IsRockMassType(Grid->GetCellType(Cell - Side))
				&& IsRockMassType(Grid->GetCellType(Cell + Along)) && IsRockMassType(Grid->GetCellType(Cell - Along)));
			TestTrue(*FString::Printf(TEXT("%s rare vein %d: away from the spawn"), Layout, Id), FMath::Max(FMath::Abs(Cell.X - Spawn.X), FMath::Abs(Cell.Y - Spawn.Y)) > 12);
			TestNearlyEqual(*FString::Printf(TEXT("%s rare vein %d: dig health 2 s"), Layout, Id), Grid->GetCellHealth(Cell), Row.Health);
			TestTrue(*FString::Printf(TEXT("%s rare vein %d: diggable"), Layout, Id), Grid->IsDiggableCell(Cell));
			const ARRRareOreVein* Actor = Grid->GetRareVeinActor(Id);
			if (TestNotNull(*FString::Printf(TEXT("%s rare vein %d: display actor"), Layout, Id), Actor))
			{
				TestNotNull(*FString::Printf(TEXT("%s rare vein %d: beacon mesh"), Layout, Id), Actor->GetBeacon()->GetStaticMesh().Get());
			}
			Report += FString::Printf(TEXT(" (%d, %d);"), Cell.X, Cell.Y);
		}
		const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
		if (TestNotNull(TEXT("secondary objective subsystem"), Objective))
		{
			TestEqual(*FString::Printf(TEXT("%s: objective type"), Layout), Objective->GetType(), ERRSecondaryObjectiveType::RareOre);
			TestEqual(*FString::Printf(TEXT("%s: counter text"), Layout), Objective->GetCounterText().ToString(), FString(TEXT("RARE ORE 0/5")));
		}
		AddInfo(FString::Printf(TEXT("%s: %d rare veins:%s"), Layout, Grid->GetRareVeinCount(), *Report));

		// Same layout and seed: same veins; items off: none.
		ARRArenaGrid* Same = SpawnLevelGrid(*this, TestWorld, Layout);
		ARRArenaGrid* Off = SpawnLevelGrid(*this, TestWorld, Layout, /*bPlaceItems*/ false);
		if (Same && Off)
		{
			bool bSame = Same->GetRareVeinCount() == Grid->GetRareVeinCount();
			for (int32 Id = 0; bSame && Id < Grid->GetRareVeinCount(); ++Id)
			{
				bSame &= Same->GetRareVein(Id)->Cell == Grid->GetRareVein(Id)->Cell;
			}
			TestTrue(*FString::Printf(TEXT("%s: deterministic"), Layout), bSame);
			TestEqual(*FString::Printf(TEXT("%s: none when off"), Layout), Off->GetRareVeinCount(), 0);
		}
		// Task-583: the level's own draw (not forced) never places rare veins while rare ore is out of the draw.
		if (ARRArenaGrid* Drawn = SpawnLevelGrid(*this, TestWorld, Layout, /*bPlaceItems*/ true, /*Forced*/ 0))
		{
			TestEqual(*FString::Printf(TEXT("%s: no rare vein from the draw"), Layout), Drawn->GetRareVeinCount(), 0);
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRareOreDigPickupTest, "RogueRigs.RareOre.DigAndPickup",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRareOreDigPickupTest::RunTest(const FString& Parameters)
{
	using namespace RRRareOreTests;

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, FineLayoutName);
	URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
	if (!Grid || !TestNotNull(TEXT("objective"), Objective) || !TestTrue(TEXT("6 rare veins placed"), Grid->GetRareVeinCount() >= 6))
	{
		return false;
	}
	UClass* OreClass = FGridAccess::OreClass(Grid);

	// 1. The drone digs it like an ore deposit: drone damage at mining speed 1 breaks it in about 2 s, then one shard pops.
	const FIntPoint Cell = Grid->GetRareVein(0)->Cell;
	ARRRareOreVein* Actor = Grid->GetRareVeinActor(0);
	const int32 OreBefore = FindPickups(TestWorld.Get(), /*bShards*/ false, OreClass).Num();
	int32 Frames = 0;
	bool bDug = false;
	while (!bDug && Frames < 600)
	{
		bDug = Grid->ApplyTerrainDamage(Cell, FrameSeconds, ERRTerrainDamageSource::Drone);
		++Frames;
	}
	const float DigSeconds = Frames * FrameSeconds;
	TestTrue(*FString::Printf(TEXT("dug in about 2 s (%.2f s)"), DigSeconds), bDug && FMath::Abs(DigSeconds - 2.f) <= 2.f * FrameSeconds);
	TestEqual(TEXT("dug: floor"), Grid->GetCellType(Cell), ERRCellType::Floor);
	TestTrue(TEXT("dug: recorded"), Grid->GetRareVein(0)->bDug);
	TestEqual(TEXT("dug: id gone"), Grid->GetRareVeinId(Cell), INDEX_NONE);
	if (TestNotNull(TEXT("display actor"), Actor))
	{
		TestTrue(TEXT("display actor dug"), Actor->IsDug());
	}
	TestEqual(TEXT("the dig does not count, the pickup does"), Objective->GetCount(), 0);
	for (int32 Frame = 0; Frame < 10; ++Frame)
	{
		TestWorld.Tick();
	}
	TArray<ARRPickup*> Shards = FindPickups(TestWorld.Get(), /*bShards*/ true);
	if (!TestEqual(TEXT("one shard popped"), Shards.Num(), 1))
	{
		return false;
	}
	TestNearlyEqual(TEXT("the shard gives no XP"), Shards[0]->GetXPAmount(), 0.f);
	TestEqual(TEXT("the vein drops no Duskite"), FindPickups(TestWorld.Get(), /*bShards*/ false, OreClass).Num(), OreBefore);

	// 2. The miner picks it up: RARE ORE 1/5, no Duskite carried.
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, Cell + Grid->GetRareVein(0)->FloorSide * 2);
	if (!TestNotNull(TEXT("miner"), Miner) || !RRTestHarness::PossessWithPlayerController(*this, TestWorld, Miner))
	{
		return false;
	}
	const URRRunFlowSubsystem* RunFlow = TestWorld.Get()->GetSubsystem<URRRunFlowSubsystem>();
	const int32 CarriedBefore = RunFlow ? RunFlow->GetCarriedOre() : 0;
	TestTrue(TEXT("shard picked up"), CollectShards(TestWorld, Grid, Miner, 0, 6.f));
	TestEqual(TEXT("counter 1 after the pickup"), Objective->GetCount(), 1);
	TestEqual(TEXT("counter text"), Objective->GetCounterText().ToString(), FString(TEXT("RARE ORE 1/5")));
	if (RunFlow)
	{
		TestEqual(TEXT("the shard is not Duskite"), RunFlow->GetCarriedOre(), CarriedBefore);
	}

	// 3. An explosion breaking a vein pops its shard too; four more pickups finish the objective (+3 luck).
	const FIntPoint Blast = Grid->GetRareVein(1)->Cell;
	Grid->DestroyCellsInRadius(Grid->GetCellCenter(Blast.X, Blast.Y), 10.f, ERRTerrainDamageSource::Kamikaze);
	TestTrue(TEXT("explosion: dug"), Grid->GetRareVein(1)->bDug);
	TestTrue(TEXT("explosion: shard picked up"), CollectShards(TestWorld, Grid, Miner, 1, 6.f));
	for (int32 Id = 2; Id <= 4; ++Id)
	{
		const FIntPoint Vein = Grid->GetRareVein(Id)->Cell;
		TestTrue(*FString::Printf(TEXT("vein %d dug"), Id), Grid->DestroyCell(Vein, ERRTerrainDamageSource::Drone));
		TestTrue(*FString::Printf(TEXT("vein %d: shard picked up"), Id), CollectShards(TestWorld, Grid, Miner, Id, 6.f));
	}
	TestEqual(TEXT("counter 5"), Objective->GetCount(), 5);
	TestTrue(TEXT("completed at 5"), Objective->IsCompleted());
	TestTrue(TEXT("luck reward given"), Objective->WasRewardGranted());
	if (RunFlow)
	{
		TestEqual(TEXT("still no Duskite carried"), RunFlow->GetCarriedOre(), CarriedBefore);
	}

	// 4. The extractor removing a vein leaves its shard at rest (nothing lost).
	const FIntPoint Extracted = Grid->GetRareVein(5)->Cell;
	TestTrue(TEXT("extractor removes it"), Grid->DestroyCell(Extracted, ERRTerrainDamageSource::Extractor));
	TestEqual(TEXT("extractor: shard left"), FindPickups(TestWorld.Get(), /*bShards*/ true).Num(), 1);
	TestEqual(TEXT("dug count"), Grid->GetDugRareVeinCount(), 6);
	AddInfo(FString::Printf(TEXT("vein dug in %.2f s; counter '%s' after 5 pickups"), DigSeconds, *Objective->GetCounterText().ToString()));
	return true;
}

#endif
