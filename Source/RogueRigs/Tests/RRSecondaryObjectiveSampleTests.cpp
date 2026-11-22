// Rogue Rigs - logged sample of the secondary objective on generated run levels (task-569): per level the drawn objective, the
// items placed of each type and how far each one stands from the floor paths the miner walks from his spawn.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "Algo/BinarySearch.h"
#include "Grid/RRArenaGrid.h"
#include "Grid/RRLayoutData.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Run/RRLayoutProvider.h"
#include "Run/RRRunSettings.h"
#include "Run/RRRunSubsystem.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"

namespace RRSecondaryObjectiveSampleTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Run seeds of the sample (any values: each gives 4 generated levels, as a new run would). */
	const int32 RunSeeds[] = { 101, 2024, 51074102, 247356698, 681372781, 960487942 };

	/** Seed of the grid in the game (BP_ArenaGrid OreSeed): the objective draw of a level uses it. */
	constexpr int32 GameOreSeed = 1;

	/** Walk and dig distances of the level, from the miner's spawn over open floor (4 neighbours). */
	struct FReach
	{
		int32 Width = 0;
		int32 Height = 0;
		/** Walk distance in cells from the spawn, INDEX_NONE when the floor cell cannot be walked to (or not floor). */
		TArray<int32> Walk;
		/** Sorted walk distances of every reachable floor cell (percentiles). */
		TArray<int32> SortedWalk;

		int32 Index(FIntPoint Cell) const { return Cell.Y * Width + Cell.X; }
		bool IsValid(FIntPoint Cell) const { return Cell.X >= 0 && Cell.Y >= 0 && Cell.X < Width && Cell.Y < Height; }

		/** Share (0..100) of the reachable floor nearer the spawn than Distance. */
		float Percentile(int32 Distance) const
		{
			if (SortedWalk.IsEmpty())
			{
				return 0.f;
			}
			const int32 Below = Algo::LowerBound(SortedWalk, Distance);
			return 100.f * Below / SortedWalk.Num();
		}
	};

	FReach ComputeReach(const ARRArenaGrid* Grid)
	{
		FReach Reach;
		const FIntPoint Size = Grid->GetGridSize();
		Reach.Width = Size.X;
		Reach.Height = Size.Y;
		Reach.Walk.Init(INDEX_NONE, Size.X * Size.Y);
		const FIntPoint Spawn = Grid->GetSpawnCell();
		if (!Reach.IsValid(Spawn))
		{
			return Reach;
		}
		TArray<FIntPoint> Queue;
		Queue.Add(Spawn);
		Reach.Walk[Reach.Index(Spawn)] = 0;
		const FIntPoint Sides[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
		for (int32 Head = 0; Head < Queue.Num(); ++Head)
		{
			const FIntPoint Cell = Queue[Head];
			const int32 Distance = Reach.Walk[Reach.Index(Cell)];
			Reach.SortedWalk.Add(Distance);
			for (const FIntPoint& Side : Sides)
			{
				const FIntPoint Next = Cell + Side;
				if (!Reach.IsValid(Next) || Reach.Walk[Reach.Index(Next)] != INDEX_NONE)
				{
					continue;
				}
				const ERRCellType Type = Grid->GetCellType(Next);
				if (Type == ERRCellType::Floor || Type == ERRCellType::Spawn)
				{
					Reach.Walk[Reach.Index(Next)] = Distance + 1;
					Queue.Add(Next);
				}
			}
		}
		Reach.SortedWalk.Sort();
		return Reach;
	}

	/** One item: its cells to dig from the nearest walkable floor (Chebyshev, 1 = touching) and the walk to that floor. */
	struct FItemReach
	{
		int32 Dig = INDEX_NONE;
		int32 Walk = INDEX_NONE;
	};

	FItemReach MeasureItem(const FReach& Reach, FIntPoint Min, int32 Side)
	{
		FItemReach Result;
		for (int32 Ring = 1; Ring <= 120 && Result.Dig == INDEX_NONE; ++Ring)
		{
			for (int32 DY = -Ring; DY < Side + Ring; ++DY)
			{
				for (int32 DX = -Ring; DX < Side + Ring; ++DX)
				{
					const bool bOnRing = DX == -Ring || DX == Side - 1 + Ring || DY == -Ring || DY == Side - 1 + Ring;
					const FIntPoint Cell = Min + FIntPoint(DX, DY);
					if (!bOnRing || !Reach.IsValid(Cell) || Reach.Walk[Reach.Index(Cell)] == INDEX_NONE)
					{
						continue;
					}
					const int32 Walk = Reach.Walk[Reach.Index(Cell)];
					Result.Dig = Ring;
					Result.Walk = Result.Walk == INDEX_NONE ? Walk : FMath::Min(Result.Walk, Walk);
				}
			}
		}
		return Result;
	}

	/** Totals of one objective type over the sample. */
	struct FTypeTotals
	{
		int32 Levels = 0;
		int32 Wanted = 0;
		int32 Placed = 0;
		int32 Unreachable = 0;
		int32 FarDig = 0;
		int64 DigSum = 0;
		int32 MaxDig = 0;
		double PercentileSum = 0.0;
		int32 NearHalf = 0;
	};

	/** Builds Layout on a fresh grid with Type forced and logs its items; returns false when the grid did not build. */
	bool SampleType(FAutomationTestBase& Test, UClass* GridClass, const FRRLayoutData& Layout, int32 Level, int32 RunSeed, ERRSecondaryObjectiveType Type,
		bool bDrawn, FTypeTotals& Totals)
	{
		FTestWorld TestWorld(TEXT("RRSecondaryObjectiveSampleWorld"));
		const FTransform Origin(FVector::ZeroVector);
		ARRArenaGrid* Grid = TestWorld.Get()->SpawnActorDeferred<ARRArenaGrid>(GridClass, Origin, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Grid)
		{
			return false;
		}
		Grid->SetExternalBuild(true);
		FGridAccess::CellSizeOf(Grid) = FineCellSize;
		FGridAccess::OreSeedOf(Grid) = GameOreSeed;
		FGridAccess::ForcedSecondaryObjectiveOf(Grid) = static_cast<uint8>(Type);
		Grid->FinishSpawning(Origin);
		if (!Grid->BeginIncrementalBuild(Layout))
		{
			return false;
		}
		// The drawn type gets the whole build (display actors, objective subsystem); the others only the placement unit.
		if (bDrawn)
		{
			while (!Grid->StepIncrementalBuild(1000.0))
			{
			}
		}
		else
		{
			Grid->StepIncrementalBuild(0.0);
		}

		FRRSecondaryObjectiveRow Row;
		URRSecondaryObjectiveSubsystem::GetRow(Type, Row);
		const FReach Reach = ComputeReach(Grid);
		TArray<TPair<FIntPoint, int32>> Items;
		if (Type == ERRSecondaryObjectiveType::ArmoredCrates)
		{
			for (int32 Id = 0; Id < Grid->GetArmoredCrateCount(); ++Id)
			{
				Items.Emplace(Grid->GetArmoredCrate(Id)->MinCell, 2);
			}
		}
		else if (Type == ERRSecondaryObjectiveType::BlackBoxes)
		{
			for (int32 Id = 0; Id < Grid->GetBlackBoxCount(); ++Id)
			{
				Items.Emplace(Grid->GetBlackBox(Id)->MinCell, Grid->GetBlackBoxCells());
			}
		}
		else if (Type == ERRSecondaryObjectiveType::RareOre)
		{
			for (int32 Id = 0; Id < Grid->GetRareVeinCount(); ++Id)
			{
				Items.Emplace(Grid->GetRareVein(Id)->Cell, 1);
			}
		}
		else
		{
			for (int32 Id = 0; Id < Grid->GetSpecialBarrelCount(); ++Id)
			{
				Items.Emplace(Grid->GetSpecialBarrel(Id)->Cell, 1);
			}
		}

		// Out of reach: no walkable floor within 120 cells, or more rock to dig than the burial rule asks plus 2 cells.
		// Crates and black boxes (task-577) stand on walkable floor; rare veins (task-579) touch it.
		// Special barrels (task-578-07) stand on walkable open floor too.
		const int32 FarLimit = (Type == ERRSecondaryObjectiveType::ArmoredCrates || Type == ERRSecondaryObjectiveType::BlackBoxes
			|| Type == ERRSecondaryObjectiveType::RareOre || Type == ERRSecondaryObjectiveType::SpecialBarrels ? 1 : FMath::Max(Row.BurialDepth, 1) + 1) + 2;
		// Task-578-07: no special barrel crate inside or against rock (its overhang and FreeCells rings are plain floor).
		if (Type == ERRSecondaryObjectiveType::SpecialBarrels)
		{
			const int32 Rings = Grid->GetSpecialBarrelOverhangRings() + Row.FreeCells;
			int32 TouchingRock = 0;
			for (const TPair<FIntPoint, int32>& Item : Items)
			{
				bool bOpen = true;
				for (int32 DY = -Rings; DY <= Rings; ++DY)
				{
					for (int32 DX = -Rings; DX <= Rings; ++DX)
					{
						bOpen &= (DX == 0 && DY == 0) || Grid->GetCellType(Item.Key + FIntPoint(DX, DY)) == ERRCellType::Floor;
					}
				}
				TouchingRock += bOpen ? 0 : 1;
			}
			UE_LOG(LogRogueRigs, Display, TEXT("RRSecondarySample run %d level %d %s special barrels not on open floor: %d"), RunSeed, Level, *Layout.Name, TouchingRock);
			Test.TestEqual(*FString::Printf(TEXT("run %d level %d: special barrels not on open floor"), RunSeed, Level), TouchingRock, 0);
		}
		FString Spots;
		for (const TPair<FIntPoint, int32>& Item : Items)
		{
			const FItemReach ItemReach = MeasureItem(Reach, Item.Key, Item.Value);
			const float Percentile = ItemReach.Walk == INDEX_NONE ? 100.f : Reach.Percentile(ItemReach.Walk);
			Spots += FString::Printf(TEXT("%s(%d,%d) dig %d walk %d p%.0f"), Spots.IsEmpty() ? TEXT("") : TEXT(", "), Item.Key.X, Item.Key.Y,
				ItemReach.Dig, ItemReach.Walk, Percentile);
			if (ItemReach.Dig == INDEX_NONE)
			{
				++Totals.Unreachable;
				continue;
			}
			Totals.DigSum += ItemReach.Dig;
			Totals.MaxDig = FMath::Max(Totals.MaxDig, ItemReach.Dig);
			Totals.FarDig += ItemReach.Dig > FarLimit ? 1 : 0;
			Totals.PercentileSum += Percentile;
			Totals.NearHalf += Percentile < 50.f ? 1 : 0;
		}
		++Totals.Levels;
		Totals.Wanted += Row.ItemCount;
		Totals.Placed += Items.Num();
		UE_LOG(LogRogueRigs, Display, TEXT("RRSecondarySample run %d level %d %s %s%s: %d of %d placed (reachable floor %d cells, spawn (%d,%d)): %s"),
			RunSeed, Level, *Layout.Name, *URRSecondaryObjectiveSubsystem::GetRowName(Type).ToString(), bDrawn ? TEXT(" [drawn]") : TEXT(""),
			Items.Num(), Row.ItemCount, Reach.SortedWalk.Num(), Grid->GetSpawnCell().X, Grid->GetSpawnCell().Y, *Spots);

		Test.TestEqual(*FString::Printf(TEXT("run %d level %d %s: every item placed"), RunSeed, Level, *URRSecondaryObjectiveSubsystem::GetRowName(Type).ToString()),
			Items.Num(), Row.ItemCount);
		if (bDrawn)
		{
			// A1: the drawn objective is active with its counter (target from the row).
			const URRSecondaryObjectiveSubsystem* Objective = TestWorld.Get()->GetSubsystem<URRSecondaryObjectiveSubsystem>();
			if (Test.TestNotNull(TEXT("secondary objective subsystem"), Objective))
			{
				Test.TestEqual(*FString::Printf(TEXT("run %d level %d: drawn objective active"), RunSeed, Level), Objective->GetType(), Type);
				Test.TestEqual(*FString::Printf(TEXT("run %d level %d: counter"), RunSeed, Level), Objective->GetCounterText().ToString(),
					FString::Printf(TEXT("%s 0/%d"), *Row.Label, Row.TargetCount));
			}
		}
		Grid->Destroy();
		return true;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRSecondaryObjectiveSampleTest, "RogueRigs.SecondaryObjective.Sample",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRSecondaryObjectiveSampleTest::RunTest(const FString& Parameters)
{
	using namespace RRSecondaryObjectiveSampleTests;

	UClass* GridClass = LoadTestClass<ARRArenaGrid>(*this, ArenaGridClassPath);
	if (!GridClass)
	{
		return false;
	}
	const URRRunSettings* Settings = GetDefault<URRRunSettings>();
	const FRRGeneratorLayoutProvider Provider;
	const TArray<ERRSecondaryObjectiveType> DrawnTypes = URRSecondaryObjectiveSubsystem::GetBuiltTypes();
	// Rare ore is out of the draw until task-579 (task-583) but its placement is still sampled, forced.
	TArray<ERRSecondaryObjectiveType> Types = DrawnTypes;
	Types.AddUnique(ERRSecondaryObjectiveType::RareOre);
	TMap<ERRSecondaryObjectiveType, FTypeTotals> Totals;
	for (const int32 RunSeed : RunSeeds)
	{
		for (int32 Level = 1; Level <= Settings->LevelLayouts.Num(); ++Level)
		{
			FRRLayoutRequest Request;
			Request.LevelIndex = Level;
			Request.LayoutName = Settings->LevelLayouts[Level - 1];
			Request.RunSeed = RunSeed;
			Request.LevelSeed = URRRunSubsystem::DeriveLevelSeed(RunSeed, Level);
			const TSharedRef<FRRLayoutData> Layout = Provider.BuildLayout(Request);
			if (!TestTrue(*FString::Printf(TEXT("run %d level %d: layout built (%s)"), RunSeed, Level, *Layout->Error), Layout->IsValid()))
			{
				continue;
			}
			// A1: every level draws one of the built types.
			const ERRSecondaryObjectiveType Drawn = URRSecondaryObjectiveSubsystem::DrawType(Level, GameOreSeed);
			TestTrue(*FString::Printf(TEXT("run %d level %d: one objective drawn"), RunSeed, Level), DrawnTypes.Contains(Drawn));
			for (const ERRSecondaryObjectiveType Type : Types)
			{
				if (!SampleType(*this, GridClass, *Layout, Level, RunSeed, Type, Type == Drawn, Totals.FindOrAdd(Type)))
				{
					AddError(FString::Printf(TEXT("run %d level %d: grid not built"), RunSeed, Level));
				}
			}
		}
	}
	for (const ERRSecondaryObjectiveType Type : Types)
	{
		const FTypeTotals& T = Totals.FindOrAdd(Type);
		const int32 Reached = FMath::Max(T.Placed - T.Unreachable, 1);
		UE_LOG(LogRogueRigs, Display, TEXT("RRSecondarySample total %s: %d levels, %d of %d placed, %d with no walkable floor near, %d past the dig limit, dig mean %.1f max %d, walk percentile mean %.0f, %d in the nearer half of the paths."),
			*URRSecondaryObjectiveSubsystem::GetRowName(Type).ToString(), T.Levels, T.Placed, T.Wanted, T.Unreachable, T.FarDig,
			static_cast<double>(T.DigSum) / Reached, T.MaxDig, T.PercentileSum / Reached, T.NearHalf);
		// A3: no item out of reach of the paths.
		TestEqual(*FString::Printf(TEXT("%s: every item near a walkable path"), *URRSecondaryObjectiveSubsystem::GetRowName(Type).ToString()), T.Unreachable + T.FarDig, 0);
	}
	return true;
}

#endif
