// Rogue Rigs - automation tests of the ore deposits (task-070-01, task-088-02): ore type table, 2 x 2 Duskite placement, whole-deposit mining, drops, the pickup spawn cap and the 2 x 2 heal veins.

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "Drone/RRDrone.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"
#include "GAS/RRAbilitySystemComponent.h"
#include "Grid/RRArenaGrid.h"
#include "Grid/RROreTypeRow.h"
#include "Objectives/RRConsole.h"
#include "Pickups/RRPickup.h"
#include "Pool/RRActorPoolSubsystem.h"
#include "Pickups/RRPickupSubsystem.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestEventRecorder.h"
#include "Tests/RRTestHarness.h"
#include "Tests/RRTestStatsRows.h"
#include "UObject/StrongObjectPtr.h"
#include "Weapons/RRWeapon.h"

namespace RROreDepositTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	/** Ore id of Duskite in OreTypes.csv. */
	const FName DuskiteId(TEXT("Duskite"));

	/** Ore id of the heal veins in OreTypes.csv (task-088-02). */
	const FName HealId(TEXT("Heal"));

	/** Blueprint heal pickup, set on the grid by the heal vein test. */
	const TCHAR* const HealPickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupHeal.BP_PickupHeal_C");

	/** A block of the 2 x 2 heal vein (147-148, 135-136) of arena_m1_fine (task-088-01). */
	const FIntPoint HealVeinCell(148, 136);

	/** Floor cell north of that vein, where the heal vein test stands the miner. */
	const FIntPoint HealVeinNorthFloorCell(148, 134);

	/** Blueprint ore pickup, used when BP_ArenaGrid has no OrePickupClass. */
	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** Spawns BP_ArenaGrid on a 240 x 240 level layout (default the game layout arena_m1_fine, 67 uu) with ore deposits on or off and the given seed. */
	ARRArenaGrid* SpawnOreGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, bool bPlaceDeposits, int32 Seed = 1, const FString& Layout = FineLayoutName)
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
		FGridAccess::PlaceOreDepositsOf(Grid) = bPlaceDeposits;
		// The plain grid is the bare layout: no secondary objective items either (task-569: black boxes now lie by the paths,
		// where the deposits of the other grid stand, so they would differ there).
		FGridAccess::PlaceArmoredCratesOf(Grid) = bPlaceDeposits;
		FGridAccess::OreSeedOf(Grid) = Seed;
		if (!FGridAccess::OreClassRef(Grid))
		{
			FGridAccess::OreClassRef(Grid) = LoadTestClass<ARRPickup>(Test, OrePickupClassPath);
		}
		Grid->FinishSpawning(Origin);
		Test.TestTrue(*FString::Printf(TEXT("layout %s loaded"), *Layout), Grid->GetGridSize() == FIntPoint(240, 240));
		return Grid;
	}

	/** Ids of every deposit placed from the ore table. */
	/** Duskite deposits placed from the ore table (the Riftstone row of task-593-03 has its own test, RogueRigs.Riftstone.Placement). */
	TArray<int32> GetTableDepositIds(const ARRArenaGrid* Grid)
	{
		TArray<int32> Ids;
		for (int32 Id = 0; Id < Grid->GetDepositCount(); ++Id)
		{
			if (Grid->GetDeposit(Id)->bPlacedFromTable && Grid->GetDeposit(Id)->OreId == DuskiteId)
			{
				Ids.Add(Id);
			}
		}
		return Ids;
	}

	/** Live Ore pickups in the world; OutValueSum receives the sum of their ore values. */
	/**
	 * Loot over the dig (task-235-01): a dug 2 x 2 deposit pops pickup k at dig progress k / 4, so 4 pops 0.5 s (30 frames)
	 * apart, the last on BreakFrame. PopFrames = frame at which each pickup popped.
	 */
	void CheckPopTiming(FAutomationTestBase& Test, const TArray<int32>& PopFrames, int32 BreakFrame)
	{
		FString Frames;
		for (const int32 Frame : PopFrames)
		{
			Frames += FString::Printf(TEXT(" %d"), Frame);
		}
		Test.AddInfo(FString::Printf(TEXT("pickups popped at frames%s; break frame %d"), *Frames, BreakFrame));
		if (!Test.TestEqual(TEXT("4 pickups popped during the dig"), PopFrames.Num(), 4))
		{
			return;
		}
		Test.TestEqual(TEXT("the last pickup pops on the break frame"), PopFrames.Last(), BreakFrame);
		for (int32 Pop = 1; Pop < PopFrames.Num(); ++Pop)
		{
			const int32 Gap = PopFrames[Pop] - PopFrames[Pop - 1];
			Test.TestTrue(FString::Printf(TEXT("pickups %d and %d are 0.5 s apart (%d frames, 30 +- 1)"), Pop, Pop + 1, Gap), Gap >= 29 && Gap <= 31);
		}
	}

	int32 CountOrePickups(UWorld* World, int32& OutValueSum)
	{
		int32 Count = 0;
		OutValueSum = 0;
		for (TActorIterator<ARRPickup> It(World); It; ++It)
		{
			// task-092-01: idle pool pickups are not live pickups.
			if (URRActorPoolSubsystem::IsPooledIdle(*It))
			{
				continue;
			}
			if (IsValid(*It) && It->GetPickupType() == ERRPickupType::Ore)
			{
				++Count;
				OutValueSum += It->GetOreValue();
			}
		}
		return Count;
	}

	/** Mean world center of a deposit's cells. */
	FVector GetDepositCenter(const ARRArenaGrid* Grid, const FRRGridDeposit& Deposit)
	{
		FVector Sum = FVector::ZeroVector;
		for (const FIntPoint& Cell : Deposit.Cells)
		{
			Sum += Grid->GetCellCenter(Cell.X, Cell.Y);
		}
		return Deposit.Cells.Num() > 0 ? Sum / Deposit.Cells.Num() : Sum;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROreTableRowTest, "RogueRigs.Ore.TableRow",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROreTableRowTest::RunTest(const FString& Parameters)
{
	using namespace RROreDepositTests;

	// OreTypes.csv, row Duskite (owner 2026-10-10, renamed 2026-10-11; veins task-552): a vein target, a vein count cap, a length range, square deposits, a chunk value, no colour (alpha 0, violet material kept).
	// The numbers live in the CSV (task-420): the row must be usable; RogueRigs.Ore.Placement derives its checks from it.
	FRROreTypeRow Duskite;
	if (!TestTrue(TEXT("row Duskite found in OreTypes.csv"), ARRArenaGrid::GetOreType(DuskiteId, Duskite)))
	{
		return false;
	}
	TestEqual(TEXT("Duskite is the Ore block type"), Duskite.CellType, ERRCellType::Ore);
	TestTrue(TEXT("Duskite vein block target > 0"), Duskite.VeinBlockTarget > 0);
	TestTrue(TEXT("Duskite vein count cap > 0"), Duskite.VeinCountMax > 0);
	TestTrue(TEXT("Duskite vein lengths 1 <= min <= max"), Duskite.VeinLengthMin >= 1 && Duskite.VeinLengthMin <= Duskite.VeinLengthMax);
	TestTrue(TEXT("Duskite deposits are at least 1 x 1"), Duskite.GroupSize >= 1);
	TestTrue(TEXT("Duskite chunk value > 0"), Duskite.ChunkValue > 0);
	TestTrue(TEXT("Duskite writes no colour (alpha 0)"), Duskite.Color.A <= 0.f);
	AddExpectedError(TEXT("row 'Silver' not found"), EAutomationExpectedErrorFlags::Contains, 1);
	FRROreTypeRow Missing;
	TestFalse(TEXT("an unknown ore id is not found"), ARRArenaGrid::GetOreType(TEXT("Silver"), Missing));
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROrePlacementTest, "RogueRigs.Ore.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROrePlacementTest::RunTest(const FString& Parameters)
{
	using namespace RROreDepositTests;

	// Veins (task-552, ore-blocks owner 2026-11-14): checked on the 4 level layouts, figures reported against the baseline of
	// the uniform scatter (359 / 375 / 387 / 381 single deposits).
	const FRROreTypeRow DuskiteRow = RRTestStats::OreRow(*this, RRTestStats::DuskiteRow);
	const int32 Size = DuskiteRow.GroupSize;
	const int32 GroupCells = Size * Size;
	if (!TestTrue(TEXT("CSV: Duskite GroupSize >= 1"), GroupCells >= 1))
	{
		return false;
	}
	const TCHAR* const Layouts[] = { FineLayoutName, TEXT("arena_l2"), TEXT("arena_l3"), TEXT("arena_l4") };
	const int32 Baseline[] = { 359, 375, 387, 381 };

	for (int32 LayoutIndex = 0; LayoutIndex < UE_ARRAY_COUNT(Layouts); ++LayoutIndex)
	{
		const FString Layout = Layouts[LayoutIndex];
		FTestWorld TestWorld;
		ARRArenaGrid* Grid = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ true, 1, Layout);
		ARRArenaGrid* Plain = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ false, 1, Layout);
		ARRArenaGrid* Same = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ true, 1, Layout);
		if (!Grid || !Plain || !Same)
		{
			return false;
		}
		const FIntPoint GridSize = Grid->GetGridSize();
		auto IsOpenIn = [Plain, GridSize](FIntPoint Cell)
		{
			const bool bInside = Cell.X >= 0 && Cell.Y >= 0 && Cell.X < GridSize.X && Cell.Y < GridSize.Y;
			const ERRCellType Type = bInside ? Plain->GetCellType(Cell) : ERRCellType::Void;
			return Type == ERRCellType::Floor || Type == ERRCellType::Spawn;
		};

		// Group the table deposits by vein, in placement order (deposit ids follow the walk).
		const TArray<int32> Ids = GetTableDepositIds(Grid);
		const int32 VeinCount = Grid->GetPlacedVeinCount(DuskiteId);
		TArray<TArray<int32>> Veins;
		Veins.SetNum(VeinCount);
		int32 Errors = 0;
		TSet<FIntPoint> Seen;
		for (const int32 Id : Ids)
		{
			const FRRGridDeposit& Deposit = *Grid->GetDeposit(Id);
			FIntPoint Min(TNumericLimits<int32>::Max(), TNumericLimits<int32>::Max());
			FIntPoint Max(TNumericLimits<int32>::Min(), TNumericLimits<int32>::Min());
			bool bOk = Deposit.Cells.Num() == GroupCells && Deposit.OreId == DuskiteId && Deposit.CellType == ERRCellType::Ore
				&& Deposit.ChunkValue == DuskiteRow.ChunkValue && Veins.IsValidIndex(Deposit.VeinId);
			for (const FIntPoint& Cell : Deposit.Cells)
			{
				Min = FIntPoint(FMath::Min(Min.X, Cell.X), FMath::Min(Min.Y, Cell.Y));
				Max = FIntPoint(FMath::Max(Max.X, Cell.X), FMath::Max(Max.Y, Cell.Y));
				bool bAlreadySeen = false;
				Seen.Add(Cell, &bAlreadySeen);
				bOk &= !bAlreadySeen && Grid->GetCellType(Cell) == ERRCellType::Ore && Plain->GetCellType(Cell) == ERRCellType::Rock
					&& Grid->GetDepositId(Cell) == Id && Grid->IsTableDepositCell(Cell);
			}
			bOk &= Max - Min == FIntPoint(Size - 1, Size - 1);
			if (bOk)
			{
				Veins[Deposit.VeinId].Add(Id);
			}
			else if (++Errors <= 5)
			{
				AddError(FString::Printf(TEXT("%s: deposit %d is not a GroupSize square of Duskite on rock in a vein (%d cells, vein %d)"), *Layout, Id, Deposit.Cells.Num(), Deposit.VeinId));
			}
		}
		TestEqual(*FString::Printf(TEXT("%s: every deposit is a GroupSize square of Duskite on former rock, in a vein"), *Layout), Errors, 0);
		TestEqual(*FString::Printf(TEXT("%s: one table deposit per placed count"), *Layout), Ids.Num(), Grid->GetPlacedDepositCount(DuskiteId));

		// A1: each vein is a clump of GroupSize squares, each touching another of its vein, grown from an open floor face (task-570,
		// owner 2026-11-20: grouped, chaotic, never a straight line); veins never touch (no Duskite of another vein in the
		// 8-neighbourhood), so no isolated deposit remains.
		const FVector SpawnCenter = Grid->GetCellCenter(Grid->GetSpawnCell().X, Grid->GetSpawnCell().Y);
		TMap<int32, int32> LengthCounts;
		int32 ShapeErrors = 0;
		int32 Spanning = 0;
		int32 LineErrors = 0;
		TSet<FString> Shapes;
		double Nearest = TNumericLimits<double>::Max();
		TArray<TPair<double, int32>> VeinDistances;
		for (int32 Vein = 0; Vein < Veins.Num(); ++Vein)
		{
			const TArray<int32>& Chain = Veins[Vein];
			TArray<FIntPoint> Anchors;
			for (const int32 Id : Chain)
			{
				FIntPoint Anchor(TNumericLimits<int32>::Max(), TNumericLimits<int32>::Max());
				for (const FIntPoint& Cell : Grid->GetDeposit(Id)->Cells)
				{
					Anchor = FIntPoint(FMath::Min(Anchor.X, Cell.X), FMath::Min(Anchor.Y, Cell.Y));
				}
				Anchors.Add(Anchor);
			}
			LengthCounts.FindOrAdd(Chain.Num())++;
			bool bOk = Chain.Num() >= DuskiteRow.VeinLengthMin && Chain.Num() <= DuskiteRow.VeinLengthMax;
			// A1 (task-570): every deposit touches an earlier deposit of its vein (shares a cell edge), so the vein is one group.
			auto Touch = [Size](FIntPoint A, FIntPoint B)
			{
				const FIntPoint D = B - A;
				return (FMath::Abs(D.X) == Size && FMath::Abs(D.Y) < Size) || (FMath::Abs(D.Y) == Size && FMath::Abs(D.X) < Size);
			};
			for (int32 K = 1; K < Anchors.Num(); ++K)
			{
				bool bTouches = false;
				for (int32 J = 0; J < K; ++J)
				{
					bTouches |= Touch(Anchors[J], Anchors[K]);
				}
				bOk &= bTouches;
			}
			// A2 (task-570): a vein of 3 or more deposits spans at least 2 deposits in both axes (never a straight line).
			FIntPoint BoxMin = Anchors.Num() > 0 ? Anchors[0] : FIntPoint::ZeroValue;
			FIntPoint BoxMax = BoxMin;
			for (const FIntPoint& Anchor : Anchors)
			{
				BoxMin = FIntPoint(FMath::Min(BoxMin.X, Anchor.X), FMath::Min(BoxMin.Y, Anchor.Y));
				BoxMax = FIntPoint(FMath::Max(BoxMax.X, Anchor.X), FMath::Max(BoxMax.Y, Anchor.Y));
			}
			const bool bSpans = BoxMax.X - BoxMin.X >= Size && BoxMax.Y - BoxMin.Y >= Size;
			if (Chain.Num() >= 3)
			{
				bOk &= bSpans;
				Spanning += bSpans ? 1 : 0;
				LineErrors += bSpans ? 0 : 1;
			}
			// A3 figure: the shape of the vein (anchors relative to its box, sorted), counted once per distinct shape.
			TArray<FIntPoint> Shape;
			for (const FIntPoint& Anchor : Anchors)
			{
				Shape.Add(Anchor - BoxMin);
			}
			Shape.Sort([](const FIntPoint& A, const FIntPoint& B) { return A.Y != B.Y ? A.Y < B.Y : A.X < B.X; });
			FString ShapeKey;
			for (const FIntPoint& Point : Shape)
			{
				ShapeKey += FString::Printf(TEXT("%d,%d;"), Point.X, Point.Y);
			}
			Shapes.Add(ShapeKey);
			// Start: one side of the first square is open floor along its whole width (the vein grows from a floor face).
			if (Anchors.Num() >= 1)
			{
				bool bAnyBackOpen = false;
				for (const FIntPoint Dir : { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) })
				{
					bool bBackOpen = true;
					for (int32 K = 0; K < Size; ++K)
					{
						const FIntPoint Back = Dir.X != 0
							? FIntPoint(Dir.X > 0 ? Anchors[0].X - 1 : Anchors[0].X + Size, Anchors[0].Y + K)
							: FIntPoint(Anchors[0].X + K, Dir.Y > 0 ? Anchors[0].Y - 1 : Anchors[0].Y + Size);
						bBackOpen &= IsOpenIn(Back);
					}
					bAnyBackOpen |= bBackOpen;
				}
				bOk &= bAnyBackOpen;
			}
			// No Duskite of another vein around any cell of this vein.
			for (const int32 Id : Chain)
			{
				for (const FIntPoint& Cell : Grid->GetDeposit(Id)->Cells)
				{
					for (int32 DY = -1; DY <= 1; ++DY)
					{
						for (int32 DX = -1; DX <= 1; ++DX)
						{
							const int32 Other = Grid->GetDepositId(Cell + FIntPoint(DX, DY));
							bOk &= Other == INDEX_NONE || !Grid->GetDeposit(Other)->bPlacedFromTable || Grid->GetDeposit(Other)->VeinId == Vein;
						}
					}
				}
			}
			double VeinNearest = TNumericLimits<double>::Max();
			for (const int32 Id : Chain)
			{
				VeinNearest = FMath::Min(VeinNearest, FVector::Dist2D(GetDepositCenter(Grid, *Grid->GetDeposit(Id)), SpawnCenter));
			}
			Nearest = FMath::Min(Nearest, VeinNearest);
			VeinDistances.Emplace(VeinNearest, Chain.Num());
			if (!bOk && ++ShapeErrors <= 5)
			{
				AddError(FString::Printf(TEXT("%s: vein %d (%d deposits from %s) breaks the vein shape (length, touching deposits, spans both axes, floor start, no touching vein)"),
					*Layout, Vein, Chain.Num(), Anchors.Num() > 0 ? *Anchors[0].ToString() : TEXT("-")));
			}
		}
		TestEqual(*FString::Printf(TEXT("%s: every vein has the vein shape"), *Layout), ShapeErrors, 0);
		TestEqual(*FString::Printf(TEXT("%s: no vein of 3 or more deposits is a straight line"), *Layout), LineErrors, 0);
		// A3: veins differ in shape: distinct shapes (up to translation) reach at least 3 in 4 of the veins.
		TestTrue(*FString::Printf(TEXT("%s: veins differ in shape (%d distinct of %d)"), *Layout, Shapes.Num(), Veins.Num()),
			Shapes.Num() * 4 >= Veins.Num() * 3);

		// A2: about 14 veins (12 to 16) and about 300 Duskite (250 to 350).
		const int32 Duskite = Ids.Num() * GroupCells * DuskiteRow.ChunkValue;
		TestTrue(*FString::Printf(TEXT("%s: 12 to 16 veins (%d)"), *Layout, VeinCount), VeinCount >= 12 && VeinCount <= 16);
		TestTrue(*FString::Printf(TEXT("%s: 250 to 350 Duskite (%d)"), *Layout, Duskite), Duskite >= 250 && Duskite <= 350);

		// A5 figures (information): lengths, crossings, nearest vein to the spawn, mean length per third of the distance range.
		FString Lengths;
		LengthCounts.KeySort([](int32 A, int32 B) { return A < B; });
		for (const TPair<int32, int32>& Pair : LengthCounts)
		{
			Lengths += FString::Printf(TEXT(" %dx%d"), Pair.Value, Pair.Key);
		}
		VeinDistances.Sort([](const TPair<double, int32>& A, const TPair<double, int32>& B) { return A.Key < B.Key; });
		FString Thirds;
		for (int32 Third = 0; Third < 3; ++Third)
		{
			const int32 From = VeinDistances.Num() * Third / 3;
			const int32 To = VeinDistances.Num() * (Third + 1) / 3;
			int32 Sum = 0;
			for (int32 K = From; K < To; ++K)
			{
				Sum += VeinDistances[K].Value;
			}
			Thirds += FString::Printf(TEXT(" %.1f"), To > From ? static_cast<float>(Sum) / (To - From) : 0.f);
		}
		const FString Figures = FString::Printf(TEXT("%s: %d veins, %d deposits, %d Duskite (baseline %d single deposits = %d); lengths (count x deposits):%s; %d of 3+ spanning both axes, %d distinct shapes; nearest vein to spawn %.0f uu; mean length near/mid/far third:%s"),
			*Layout, VeinCount, Ids.Num(), Duskite, Baseline[LayoutIndex], Baseline[LayoutIndex] * GroupCells, *Lengths, Spanning, Shapes.Num(), Nearest, *Thirds);
		UE_LOG(LogRogueRigs, Display, TEXT("RogueRigs.Ore.Placement: %s"), *Figures);
		AddInfo(Figures);

		// A4: heal veins and barrels untouched (same cells as the plain build).
		int32 Changed = 0;
		for (int32 Y = 0; Y < GridSize.Y; ++Y)
		{
			for (int32 X = 0; X < GridSize.X; ++X)
			{
				const ERRCellType PlainType = Plain->GetCellType(FIntPoint(X, Y));
				if ((PlainType == ERRCellType::HealOre || PlainType == ERRCellType::Barrel) && Grid->GetCellType(FIntPoint(X, Y)) != PlainType)
				{
					++Changed;
				}
			}
		}
		TestEqual(*FString::Printf(TEXT("%s: heal ore and barrel cells unchanged"), *Layout), Changed, 0);
		TestEqual(*FString::Printf(TEXT("%s: no deposit without the table"), *Layout), GetTableDepositIds(Plain).Num(), 0);

		// Deterministic: same layout, table and seed give the same deposits.
		const TArray<int32> SameIds = GetTableDepositIds(Same);
		bool bSame = SameIds.Num() == Ids.Num();
		for (int32 Index = 0; bSame && Index < Ids.Num(); ++Index)
		{
			bSame = Grid->GetDeposit(Ids[Index])->Cells == Same->GetDeposit(SameIds[Index])->Cells;
		}
		TestTrue(*FString::Printf(TEXT("%s: same seed, same deposits"), *Layout), bSame);

		if (LayoutIndex != 0)
		{
			continue;
		}

		// Level 1 only. Mining unit: every block of a deposit returns its 4 blocks, never a neighbouring deposit's.
		int32 WrongUnits = 0;
		TArray<FIntPoint> Unit;
		for (const int32 Id : Ids)
		{
			for (const FIntPoint& Cell : Grid->GetDeposit(Id)->Cells)
			{
				if (Grid->GetDepositCells(Cell, Unit) != GroupCells || !Unit.ContainsByPredicate([Id, Grid](const FIntPoint& C) { return Grid->GetDepositId(C) == Id; }))
				{
					++WrongUnits;
				}
			}
		}
		TestEqual(TEXT("each deposit block mines exactly its 4 blocks"), WrongUnits, 0);

		// Consoles mark every rock in their zone, table deposit blocks included (objective-console, owner 2026-10-13).
		if (Ids.Num() > 0)
		{
			const FIntPoint Center = Grid->GetDeposit(Ids[0])->Cells[0];
			const TArray<FIntPoint> Markable = GetDefault<ARRConsole>()->FindMarkableCells(Grid, Center);
			TestTrue(TEXT("console marks rocks around a deposit"), Markable.Num() > 0);
			TestTrue(TEXT("console marks the deposit block at its centre"), Markable.Contains(Center));
		}

		// Colour (task-100-01): row Duskite has alpha 0, so no deposit carries a colour.
		int32 Coloured = 0;
		for (const int32 Id : Ids)
		{
			Coloured += Grid->GetDeposit(Id)->bHasColor ? 1 : 0;
		}
		TestEqual(TEXT("no Duskite deposit writes a colour"), Coloured, 0);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROreMineDepositTest, "RogueRigs.Ore.MineDeposit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROreMineDepositTest::RunTest(const FString& Parameters)
{
	using namespace RROreDepositTests;

	// The miner stands on a floor cell touching a Duskite deposit block from the north, with no input: the drone digs the arc,
	// the whole deposit takes the damage, shakes together and breaks at once after 2 s; its 4 chunks of value 1 pop one by one
	// during the dig, every 0.5 s, the last on the break frame (task-235-01).
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ true);
	if (!Grid)
	{
		return false;
	}
	int32 TargetId = INDEX_NONE;
	FIntPoint StandCell(-1, -1);
	for (const int32 Id : GetTableDepositIds(Grid))
	{
		for (const FIntPoint& Cell : Grid->GetDeposit(Id)->Cells)
		{
			const FIntPoint North = Cell - FIntPoint(0, 1);
			// Open 3 x 2 area north of the block so the capsule stands on floor.
			bool bOpen = true;
			for (int32 DX = -1; DX <= 1 && bOpen; ++DX)
			{
				for (int32 DY = 0; DY <= 1 && bOpen; ++DY)
				{
					const ERRCellType Type = Grid->GetCellType(North + FIntPoint(DX, -DY));
					bOpen = Type == ERRCellType::Floor || Type == ERRCellType::Spawn;
				}
			}
			if (bOpen)
			{
				TargetId = Id;
				StandCell = North;
				break;
			}
		}
		if (TargetId != INDEX_NONE)
		{
			break;
		}
	}
	if (!TestTrue(TEXT("a Duskite deposit with open floor to its north exists"), TargetId != INDEX_NONE))
	{
		return false;
	}
	const TArray<FIntPoint> DepositCells = Grid->GetDeposit(TargetId)->Cells;
	AddInfo(FString::Printf(TEXT("deposit %d at %s, miner on %s"), TargetId, *DepositCells[0].ToString(), *StandCell.ToString()));

	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, StandCell);
	ARRDrone* Drone = Miner ? Miner->GetDrone() : nullptr;
	if (!TestNotNull(TEXT("BP_Miner spawned its drone"), Drone))
	{
		return false;
	}
	RRTestHarness::StopMinerWeapons(Miner);

	// Every deposit dug by the arc, recorded each frame; frames at which each target cell broke; frames at which the target
	// deposit popped each of its pickups (task-235-01: pickup k at dig progress k / 4).
	TArray<int32> PopFrames;
	TSet<int32> DugDeposits;
	TArray<int32> BreakFrames;
	BreakFrames.Init(INDEX_NONE, DepositCells.Num());
	bool bAllShookTogether = false;
	for (int32 Frame = 1; Frame <= 180; ++Frame)
	{
		TestWorld.Tick();
		while (PopFrames.Num() < Grid->GetDeposit(TargetId)->PoppedPickups)
		{
			PopFrames.Add(Frame);
		}
		for (const FIntPoint& Cell : Drone->GetDigCells())
		{
			const int32 Id = Grid->GetDepositId(Cell);
			if (Id != INDEX_NONE)
			{
				DugDeposits.Add(Id);
			}
		}
		if (Frame == 30)
		{
			bAllShookTogether = true;
			for (const FIntPoint& Cell : DepositCells)
			{
				bAllShookTogether &= FGridAccess::Shaking(Grid).Contains(Cell);
			}
		}
		bool bAllBroken = true;
		for (int32 Index = 0; Index < DepositCells.Num(); ++Index)
		{
			if (BreakFrames[Index] == INDEX_NONE && !Grid->IsBlockCell(DepositCells[Index]))
			{
				BreakFrames[Index] = Frame;
			}
			bAllBroken &= BreakFrames[Index] != INDEX_NONE;
		}
		if (bAllBroken)
		{
			break;
		}
	}
	TestTrue(TEXT("the deposit was dug"), DugDeposits.Contains(TargetId));
	TestTrue(TEXT("the 4 blocks shake together while mined"), bAllShookTogether);
	AddInfo(FString::Printf(TEXT("break frames %d %d %d %d"), BreakFrames[0], BreakFrames[1], BreakFrames[2], BreakFrames[3]));
	for (int32 Index = 0; Index < DepositCells.Num(); ++Index)
	{
		TestEqual(FString::Printf(TEXT("block %s breaks with the first"), *DepositCells[Index].ToString()), BreakFrames[Index], BreakFrames[0]);
	}
	TestTrue(TEXT("the deposit breaks after about 2 s"), BreakFrames[0] >= 119 && BreakFrames[0] <= 121);
	CheckPopTiming(*this, PopFrames, BreakFrames[0]);

	// Drops: 4 chunks of value 1 per broken deposit; another deposit of the arc still standing has popped its share so far.
	for (int32 Frame = 0; Frame < 4; ++Frame)
	{
		TestWorld.Tick();
	}
	int32 Broken = 0;
	int32 Popped = 0;
	for (const int32 Id : DugDeposits)
	{
		Popped += Grid->GetDeposit(Id)->PoppedPickups;
		bool bGone = true;
		for (const FIntPoint& Cell : Grid->GetDeposit(Id)->Cells)
		{
			bGone &= !Grid->IsBlockCell(Cell);
		}
		Broken += bGone ? 1 : 0;
	}
	int32 ValueSum = 0;
	const int32 Chunks = CountOrePickups(TestWorld.Get(), ValueSum);
	AddInfo(FString::Printf(TEXT("%d deposit(s) broken, %d ore chunks, value %d"), Broken, Chunks, ValueSum));
	TestTrue(TEXT("4 chunks per broken deposit"), Chunks >= 4 * Broken);
	TestEqual(TEXT("chunks = pickups popped by the dug deposits"), Chunks, Popped);
	TestEqual(TEXT("each chunk is worth 1"), ValueSum, Chunks);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROreExplosionDropsTest, "RogueRigs.Ore.ExplosionDrops",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROreExplosionDropsTest::RunTest(const FString& Parameters)
{
	using namespace RROreDepositTests;

	// No start-zone protection: the deposit nearest the spawn is blown up (as an arrival capsule or a barrel would); its
	// chunks are thrown like any explosion drop. Then three deposits broken in one frame are created by the actor pool within
	// 3 frames (task-092-01, replaces the 4-per-frame queue), and reuse collected chunks at once.
	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ true);
	URRPickupSubsystem* Pickups = TestWorld.Get()->GetSubsystem<URRPickupSubsystem>();
	if (!Grid || !TestNotNull(TEXT("pickup subsystem"), Pickups))
	{
		return false;
	}
	TestEqual(TEXT("pickups created within 3 frames"), Pickups->GetSpawnMaxFrames(), 3);
	TArray<int32> Ids = GetTableDepositIds(Grid);
	if (!TestTrue(TEXT("at least 4 deposits"), Ids.Num() >= 4))
	{
		return false;
	}
	const FVector SpawnCenter = Grid->GetCellCenter(Grid->GetSpawnCell().X, Grid->GetSpawnCell().Y);
	Ids.Sort([Grid, SpawnCenter](int32 A, int32 B)
	{
		return FVector::DistSquared2D(GetDepositCenter(Grid, *Grid->GetDeposit(A)), SpawnCenter)
			< FVector::DistSquared2D(GetDepositCenter(Grid, *Grid->GetDeposit(B)), SpawnCenter);
	});
	const FRRGridDeposit& Nearest = *Grid->GetDeposit(Ids[0]);
	AddInfo(FString::Printf(TEXT("nearest deposit to the spawn at %s, %.0f uu away"), *Nearest.Cells[0].ToString(),
		FVector::Dist2D(GetDepositCenter(Grid, Nearest), SpawnCenter)));

	// Radius 0.75 cell around the deposit centre: exactly its 4 blocks (their centres are 0.71 cell away, the next 1.58).
	const int32 Destroyed = Grid->DestroyCellsInRadius(GetDepositCenter(Grid, Nearest), 0.75f * Grid->GetCellSize(), ERRTerrainDamageSource::Barrel);
	TestEqual(TEXT("explosion breaks the 4 blocks"), Destroyed, 4);
	int32 ValueSum = 0;
	TestEqual(TEXT("4 chunk creations queued in the pool"), Pickups->GetQueuedSpawnCount(), 4);
	for (int32 Frame = 0; Frame < 3 && Pickups->GetQueuedSpawnCount() > 0; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("4 chunks thrown within 3 frames"), CountOrePickups(TestWorld.Get(), ValueSum), 4);
	TestEqual(TEXT("chunks worth 1 each"), ValueSum, 4);
	for (TActorIterator<ARRPickup> It(TestWorld.Get()); It; ++It)
	{
		// task-092-01: idle pool pickups are not live pickups.
		if (URRActorPoolSubsystem::IsPooledIdle(*It))
		{
			continue;
		}
		TestEqual(TEXT("chunk pops from the grid"), It->GetPhase(), ERRPickupPhase::Pop);
	}

	// Next frame: three more deposits in one frame = 12 chunks, created by the pool over 3 frames (ceil(12 / 3) = 4 per frame).
	TestWorld.Tick();
	for (int32 Index = 1; Index <= 3; ++Index)
	{
		for (const FIntPoint& Cell : Grid->GetDeposit(Ids[Index])->Cells)
		{
			Grid->DestroyCell(Cell, ERRTerrainDamageSource::Kamikaze);
		}
	}
	TestEqual(TEXT("12 queued"), Pickups->GetQueuedSpawnCount(), 12);
	int32 MaxCreatedPerFrame = 0;
	int32 Frames = 0;
	while (Pickups->GetQueuedSpawnCount() > 0 && Frames < 10)
	{
		TestWorld.Tick();
		++Frames;
		MaxCreatedPerFrame = FMath::Max(MaxCreatedPerFrame, Pickups->GetPoolStats().CreatedThisFrame);
	}
	TestTrue(TEXT("12 chunks created within 3 frames"), Frames <= 3);
	TestEqual(TEXT("at most 4 created per frame"), MaxCreatedPerFrame, 4);
	TestEqual(TEXT("16 chunks on the floor"), CountOrePickups(TestWorld.Get(), ValueSum), 16);
	TestEqual(TEXT("queue empty"), Pickups->GetQueuedSpawnCount(), 0);
	TestEqual(TEXT("16 chunks worth 16"), ValueSum, 16);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRROreHealVeinTest, "RogueRigs.Ore.HealVein",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRROreHealVeinTest::RunTest(const FString& Parameters)
{
	using namespace RROreDepositTests;

	// heal-ore (owner 2026-10-10): 12 veins of 2 x 2 (48 cells), each one deposit; HealValue HP per pickup (OreTypes.csv row Heal, 30),
	// so a vein restores 4 x HealValue (120). Every heal pickup is collected, even those that pop inside the pickup radius.
	FRROreTypeRow HealRow;
	if (!TestTrue(TEXT("row Heal found in OreTypes.csv"), ARRArenaGrid::GetOreType(HealId, HealRow)))
	{
		return false;
	}
	TestEqual(TEXT("row Heal is the HealOre block type"), HealRow.CellType, ERRCellType::HealOre);
	TestNearlyEqual(TEXT("row Heal never placed on rock (veins come from the layout)"), static_cast<float>(HealRow.VeinBlockTarget), 0.f);
	TestTrue(TEXT("row Heal: HealValue > 0 HP per pickup"), HealRow.HealValue > 0.f);
	TestTrue(TEXT("row Heal writes no colour (alpha 0)"), HealRow.Color.A <= 0.f);

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnOreGrid(*this, TestWorld, /*bPlaceDeposits*/ false);
	UClass* HealClass = LoadTestClass<ARRPickup>(*this, HealPickupClassPath);
	if (!Grid || !HealClass)
	{
		return false;
	}
	if (FGridAccess::HealClass(Grid) != HealClass)
	{
		FGridAccess::HealClass(Grid) = HealClass;
	}

	// 12 heal deposits, each a 2 x 2 square, 48 cells in all.
	int32 Veins = 0;
	int32 VeinCells = 0;
	int32 TargetId = INDEX_NONE;
	for (int32 Id = 0; Id < Grid->GetDepositCount(); ++Id)
	{
		const FRRGridDeposit& Deposit = *Grid->GetDeposit(Id);
		if (Deposit.CellType != ERRCellType::HealOre)
		{
			continue;
		}
		++Veins;
		VeinCells += Deposit.Cells.Num();
		FIntPoint Min(INT32_MAX, INT32_MAX);
		FIntPoint Max(INT32_MIN, INT32_MIN);
		for (const FIntPoint& Cell : Deposit.Cells)
		{
			Min = FIntPoint(FMath::Min(Min.X, Cell.X), FMath::Min(Min.Y, Cell.Y));
			Max = FIntPoint(FMath::Max(Max.X, Cell.X), FMath::Max(Max.Y, Cell.Y));
		}
		TestTrue(FString::Printf(TEXT("heal vein at %s is a 2 x 2 square"), *Min.ToString()), Deposit.Cells.Num() == 4 && Max - Min == FIntPoint(1, 1));
		TestTrue(FString::Printf(TEXT("heal vein at %s: row Heal, its HealValue, no colour"), *Min.ToString()),
			Deposit.OreId == HealId && FMath::IsNearlyEqual(Deposit.HealValue, HealRow.HealValue) && !Deposit.bHasColor);
		if (Deposit.Cells.Contains(HealVeinCell))
		{
			TargetId = Id;
		}
	}
	TestEqual(TEXT("12 heal veins"), Veins, 12);
	TestEqual(TEXT("48 heal vein cells"), VeinCells, 48);
	if (!TestTrue(TEXT("(148, 136) is in a heal vein"), TargetId != INDEX_NONE))
	{
		return false;
	}
	const TArray<FIntPoint> VeinCellsOfTarget = Grid->GetDeposit(TargetId)->Cells;
	TArray<FIntPoint> FromOneBlock;
	Grid->GetDepositCells(HealVeinCell, FromOneBlock);
	TestEqual(TEXT("touching one block reaches the 4 blocks of its vein"), FromOneBlock.Num(), 4);

	// Miner north of the vein, damaged, possessed (pickups look for the player 0 pawn), weapons silent.
	ARRMiner* Miner = SpawnMiner(*this, TestWorld, Grid, HealVeinNorthFloorCell);
	ARRDrone* Drone = Miner ? Miner->GetDrone() : nullptr;
	URRAbilitySystemComponent* ASC = Miner ? Miner->GetRRAbilitySystemComponent() : nullptr;
	APlayerController* Controller = Miner ? TestWorld.Spawn<APlayerController>(APlayerController::StaticClass(), Miner->GetActorLocation()) : nullptr;
	if (!TestNotNull(TEXT("BP_Miner spawned its drone"), Drone) || !TestNotNull(TEXT("miner ASC"), ASC) || !TestNotNull(TEXT("player controller"), Controller))
	{
		return false;
	}
	Controller->Possess(Miner);
	RRTestHarness::StopMinerWeapons(Miner);
	// Max 200: the 4 pickups of the vein (4 x 30 = 120 since task-490) all heal without reaching the cap.
	ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetMaxHealthAttribute(), 200.f);
	ASC->SetNumericAttributeBase(URRHealthAttributeSet::GetHealthAttribute(), 10.f);
	TStrongObjectPtr<URRTestEventRecorder> Recorder(NewObject<URRTestEventRecorder>());
	Miner->OnPickupCollected.AddDynamic(Recorder.Get(), &URRTestEventRecorder::HandlePickupCollected);

	// Dig: the 4 blocks shake together and break on the same frame, about 2 s in; the 4 heal pickups worth HealValue pop one by one
	// during the dig, every 0.5 s, the last on the break frame (task-235-01).
	// task-213-02: each pickup pops at a random yaw and 80-300 uu (task-195-02) from the global FMath stream, clock-seeded; a
	// pickup popping away from the miner can land beyond the pickup radius and stay there. Seeded only so the logged numbers
	// repeat; since task-250-01 the result no longer depends on the seed (the miner walks to a pickup left beyond the radius).
	FMath::RandInit(5);
	TArray<int32> BreakFrames;
	BreakFrames.Init(INDEX_NONE, VeinCellsOfTarget.Num());
	int32 MaxVeinBlocksInArc = 0;
	bool bAllShookTogether = false;
	int32 HealPickupsSeen = 0;
	TSet<TWeakObjectPtr<ARRPickup>> Seen;
	TArray<int32> PopFrames;
	for (int32 Frame = 1; Frame <= 180; ++Frame)
	{
		TestWorld.Tick();
		while (PopFrames.Num() < Grid->GetDeposit(TargetId)->PoppedPickups)
		{
			PopFrames.Add(Frame);
		}
		int32 InArc = 0;
		for (const FIntPoint& Cell : Drone->GetDigCells())
		{
			InArc += VeinCellsOfTarget.Contains(Cell) ? 1 : 0;
		}
		MaxVeinBlocksInArc = FMath::Max(MaxVeinBlocksInArc, InArc);
		if (Frame == 30)
		{
			bAllShookTogether = true;
			for (const FIntPoint& Cell : VeinCellsOfTarget)
			{
				bAllShookTogether &= FGridAccess::Shaking(Grid).Contains(Cell);
			}
		}
		for (TActorIterator<ARRPickup> It(TestWorld.Get()); It; ++It)
		{
			// task-092-01: idle pool pickups are not live pickups. task-259-01: with the 2 s dig the first pickup is collected
			// before the last pops, and the pool hands its actor back for the last one: an idle actor leaves Seen, so its next
			// life counts as a new pickup.
			if (URRActorPoolSubsystem::IsPooledIdle(*It))
			{
				Seen.Remove(*It);
				continue;
			}
			if (It->GetPickupType() == ERRPickupType::Heal && !Seen.Contains(*It))
			{
				Seen.Add(*It);
				++HealPickupsSeen;
				TestNearlyEqual(TEXT("heal pickup worth the row Heal HealValue"), It->GetHealAmount(), HealRow.HealValue);
			}
		}
		bool bAllBroken = true;
		for (int32 Index = 0; Index < VeinCellsOfTarget.Num(); ++Index)
		{
			if (BreakFrames[Index] == INDEX_NONE && !Grid->IsBlockCell(VeinCellsOfTarget[Index]))
			{
				BreakFrames[Index] = Frame;
			}
			bAllBroken &= BreakFrames[Index] != INDEX_NONE;
		}
		if (bAllBroken && HealPickupsSeen >= 4)
		{
			break;
		}
	}
	AddInfo(FString::Printf(TEXT("vein blocks in the arc at most %d; break frames %d %d %d %d"), MaxVeinBlocksInArc,
		BreakFrames[0], BreakFrames[1], BreakFrames[2], BreakFrames[3]));
	TestTrue(TEXT("the drone arc touched the vein"), MaxVeinBlocksInArc >= 1);
	TestTrue(TEXT("the 4 blocks shake together while mined"), bAllShookTogether);
	for (int32 Index = 0; Index < VeinCellsOfTarget.Num(); ++Index)
	{
		TestEqual(FString::Printf(TEXT("block %s breaks with the first"), *VeinCellsOfTarget[Index].ToString()), BreakFrames[Index], BreakFrames[0]);
	}
	TestTrue(TEXT("the vein breaks after about 2 s"), BreakFrames[0] >= 119 && BreakFrames[0] <= 121);
	CheckPopTiming(*this, PopFrames, BreakFrames[0]);
	TestEqual(TEXT("4 heal pickups"), HealPickupsSeen, 4);

	// Miner standing still: every heal pickup that settles inside the pickup radius is collected (task-250-01).
	for (int32 Frame = 0; Frame < 600 && Recorder->GetCollectedPickups().Num() < 4; ++Frame)
	{
		TestWorld.Tick();
	}
	const int32 CollectedInPlace = Recorder->GetCollectedPickups().Num();

	// task-250-01: a pickup pops 80-300 uu (task-195-02) from its own block (task-235-01), up to 2 cells from the miner, so it
	// can settle beyond the 300 uu pickup radius (heal-ore: collected within the radius only). Such a pickup must stay on the
	// floor, at rest, never consumed, and be collected once the miner walks near it (miner teleported to the nearest floor cell).
	TArray<TWeakObjectPtr<ARRPickup>> LeftPickups;
	for (TActorIterator<ARRPickup> It(TestWorld.Get()); It; ++It)
	{
		if (!URRActorPoolSubsystem::IsPooledIdle(*It) && It->GetPickupType() == ERRPickupType::Heal)
		{
			const float LeftDistance = FVector::Dist2D(It->GetActorLocation(), Miner->GetActorLocation());
			AddInfo(FString::Printf(TEXT("heal pickup left by the still miner %.1f uu away (pickup radius %.1f), phase %d"),
				LeftDistance, Miner->GetPickupRadius(), static_cast<int32>(It->GetPhase())));
			TestTrue(TEXT("a pickup left by the still miner rests beyond the pickup radius"),
				It->GetPhase() == ERRPickupPhase::Rest && LeftDistance > Miner->GetPickupRadius());
			LeftPickups.Add(*It);
		}
	}
	TestEqual(TEXT("every heal pickup is collected or still in the world (none lost)"), CollectedInPlace + LeftPickups.Num(), 4);
	int32 Walks = 0;
	for (const TWeakObjectPtr<ARRPickup>& LeftPtr : LeftPickups)
	{
		ARRPickup* Left = LeftPtr.Get();
		if (!Left || URRActorPoolSubsystem::IsPooledIdle(Left))
		{
			continue; // collected meanwhile (pulled in on the way to another one)
		}
		const FIntPoint LeftCell = Grid->GetCellAtWorld(Left->GetActorLocation());
		FIntPoint WalkCell(INDEX_NONE, INDEX_NONE);
		float BestDistance = TNumericLimits<float>::Max();
		for (int32 DY = -3; DY <= 3; ++DY)
		{
			for (int32 DX = -3; DX <= 3; ++DX)
			{
				const FIntPoint Cell = LeftCell + FIntPoint(DX, DY);
				const float Distance = FVector::Dist2D(Grid->GetCellCenter(Cell.X, Cell.Y), Left->GetActorLocation());
				if (Grid->GetCellType(Cell) == ERRCellType::Floor && Distance < BestDistance)
				{
					BestDistance = Distance;
					WalkCell = Cell;
				}
			}
		}
		if (!TestTrue(TEXT("a floor cell next to the left pickup"), WalkCell.X != INDEX_NONE))
		{
			break;
		}
		const FVector WalkCenter = Grid->GetCellCenter(WalkCell.X, WalkCell.Y);
		Miner->SetActorLocation(FVector(WalkCenter.X, WalkCenter.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
		++Walks;
		auto IsGone = [&LeftPtr]() { return !LeftPtr.IsValid() || URRActorPoolSubsystem::IsPooledIdle(LeftPtr.Get()); };
		for (int32 Frame = 0; Frame < 300 && !IsGone(); ++Frame)
		{
			TestWorld.Tick();
		}
		TestTrue(TEXT("a pickup left beyond the radius is collected once the miner is near it"), IsGone());
	}
	AddInfo(FString::Printf(TEXT("heal pickups collected in place %d, after walking to the rest %d (walks %d)"), CollectedInPlace,
		Recorder->GetCollectedPickups().Num() - CollectedInPlace, Walks));
	int32 HealCollected = 0;
	for (const ERRPickupType Type : Recorder->GetCollectedPickups())
	{
		HealCollected += Type == ERRPickupType::Heal ? 1 : 0;
	}
	TestEqual(TEXT("the 4 heal pickups are collected"), HealCollected, 4);
	TestNearlyEqual(TEXT("the vein restored 4 x HealValue (10 -> 130 of 200)"), ASC->GetNumericAttribute(URRHealthAttributeSet::GetHealthAttribute()),
		10.f + 4.f * HealRow.HealValue, 0.01f);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
