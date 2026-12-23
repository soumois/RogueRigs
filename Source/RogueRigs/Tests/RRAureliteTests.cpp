// Rogue Rigs - automation tests of Aurelite (task-593-03): deposits on the 4 run layouts (OreTypes.csv row Aurelite, own pickup
// class), an Aurelite chunk counts on the run stock and not on the Duskite, credit rules at the run end (80 % lost, x 1.2 won).

#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "RogueRigs.h"
#include "Grid/RRArenaGrid.h"
#include "Grid/RROreTypeRow.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Pickups/RRPickup.h"
#include "Player/RRMiner.h"
#include "Run/RRRunSettings.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"

namespace RRAureliteTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const FName AureliteId(TEXT("Aurelite"));
	const TCHAR* const OrePickupClassPath = TEXT("/Game/RogueRigs/Blueprints/Pickups/BP_PickupOre.BP_PickupOre_C");

	/** BP_ArenaGrid on a level layout at the game cell size, items off. */
	ARRArenaGrid* SpawnLevelGrid(FAutomationTestBase& Test, const FTestWorld& TestWorld, const FString& Layout)
	{
		UClass* GridClass = LoadTestClass<ARRArenaGrid>(Test, ArenaGridClassPath);
		if (!GridClass)
		{
			return nullptr;
		}
		ARRArenaGrid* Grid = TestWorld.Get()->SpawnActorDeferred<ARRArenaGrid>(GridClass, FTransform::Identity, nullptr, nullptr, ESpawnActorCollisionHandlingMethod::AlwaysSpawn);
		if (!Test.TestNotNull(TEXT("grid spawned"), Grid))
		{
			return nullptr;
		}
		FGridAccess::LayoutNameOf(Grid) = Layout;
		FGridAccess::CellSizeOf(Grid) = FineCellSize;
		FGridAccess::PlaceArmoredCratesOf(Grid) = false;
		if (!FGridAccess::OreClassRef(Grid))
		{
			FGridAccess::OreClassRef(Grid) = LoadTestClass<ARRPickup>(Test, OrePickupClassPath);
		}
		Grid->FinishSpawning(FTransform::Identity);
		return Grid;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRAurelitePlacementTest, "RogueRigs.Aurelite.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRAurelitePlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRAureliteTests;
	FRROreTypeRow Row;
	if (!TestTrue(TEXT("OreTypes.csv row Aurelite"), ARRArenaGrid::GetOreType(AureliteId, Row)))
	{
		return false;
	}
	const int32 BlocksPerDeposit = Row.GroupSize * Row.GroupSize;
	for (const FString& Layout : GetDefault<URRRunSettings>()->LevelLayouts)
	{
		FTestWorld TestWorld;
		ARRArenaGrid* Grid = SpawnLevelGrid(*this, TestWorld, Layout);
		if (!Grid)
		{
			return false;
		}
		const int32 Placed = Grid->GetPlacedDepositCount(AureliteId);
		const int32 Aurelite = Placed * BlocksPerDeposit * Row.ChunkValue;
		AddInfo(FString::Printf(TEXT("%s: %d Aurelite deposits, %d Aurelite, %d Duskite deposits."), *Layout, Placed, Aurelite,
			Grid->GetPlacedDepositCount(FName(TEXT("Duskite")))));
		TestTrue(FString::Printf(TEXT("%s: about the row target of Aurelite blocks (%d)"), *Layout, Aurelite),
			Placed * BlocksPerDeposit >= Row.VeinBlockTarget - BlocksPerDeposit && Placed <= Row.VeinCountMax);
		TestTrue(FString::Printf(TEXT("%s: Duskite still placed"), *Layout), Grid->GetPlacedDepositCount(FName(TEXT("Duskite"))) > 0);
		int32 Checked = 0;
		for (int32 Id = 0; Id < Grid->GetDepositCount(); ++Id)
		{
			const FRRGridDeposit* Deposit = Grid->GetDeposit(Id);
			if (Deposit->OreId != AureliteId)
			{
				continue;
			}
			++Checked;
			TestEqual(TEXT("Aurelite deposit is an ore block deposit"), Deposit->CellType, ERRCellType::Ore);
			TestTrue(TEXT("Aurelite deposit drops an Aurelite pickup"), Deposit->PickupClass && Deposit->PickupClass->GetDefaultObject<ARRPickup>()->IsAurelite());
			TestNotNull(TEXT("Aurelite deposit has its crystal material"), Deposit->CrystalMaterial.Get());
		}
		TestEqual(TEXT("every placed Aurelite deposit listed"), Checked, Placed);
		for (int32 Id = 0; Id < Grid->GetDepositCount(); ++Id)
		{
			const FRRGridDeposit* Deposit = Grid->GetDeposit(Id);
			if (Deposit->OreId == FName(TEXT("Duskite")))
			{
				TestFalse(TEXT("Duskite deposits keep the grid pickup"), Deposit->PickupClass != nullptr);
				break;
			}
		}
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRAurelitePickupTest, "RogueRigs.Aurelite.PickupAndCredit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRAurelitePickupTest::RunTest(const FString& Parameters)
{
	using namespace RRAureliteTests;
	// Credit rules: floor(0.8 x stock) lost, floor(1.2 x stock) won (URRRunSettings).
	const URRRunSettings* Settings = GetDefault<URRRunSettings>();
	for (const int32 Stock : { 0, 1, 7, 10, 83 })
	{
		TestEqual(FString::Printf(TEXT("lost credit of %d"), Stock), URRRunFlowSubsystem::ComputeAureliteCredit(Stock, false),
			FMath::FloorToInt32(Stock * Settings->AureliteKeptOnLoss + 1e-6));
		TestEqual(FString::Printf(TEXT("won credit of %d"), Stock), URRRunFlowSubsystem::ComputeAureliteCredit(Stock, true),
			FMath::FloorToInt32(Stock * Settings->AureliteWonMultiplier + 1e-6));
	}
	TestEqual(TEXT("10 lost keeps 8"), URRRunFlowSubsystem::ComputeAureliteCredit(10, false), 8);
	TestEqual(TEXT("10 won gives 12"), URRRunFlowSubsystem::ComputeAureliteCredit(10, true), 12);

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	ARRMiner* Miner = Grid ? SpawnMiner(*this, TestWorld, Grid, RockWestFloorCell) : nullptr;
	URRRunFlowSubsystem* RunFlow = TestWorld.Get()->GetSubsystem<URRRunFlowSubsystem>();
	FRROreTypeRow Row;
	if (!TestNotNull(TEXT("miner"), Miner) || !TestNotNull(TEXT("run flow"), RunFlow) || !TestTrue(TEXT("row"), ARRArenaGrid::GetOreType(AureliteId, Row)))
	{
		return false;
	}
	StopMinerWeapons(Miner);
	UClass* ChunkClass = Row.PickupClass.TryLoadClass<ARRPickup>();
	ARRPickup* Chunk = ChunkClass ? TestWorld.Spawn<ARRPickup>(ChunkClass, Miner->GetActorLocation() + FVector(300.f, 0.f, 0.f)) : nullptr;
	if (!TestNotNull(TEXT("Aurelite pickup spawned"), Chunk))
	{
		return false;
	}
	const int32 CarriedBefore = RunFlow->GetCarriedOre();
	const int32 StockBefore = RunFlow->GetAureliteRunStock();
	FPickupAccess::CollectBy(Chunk, Miner);
	TestEqual(TEXT("Aurelite run stock + chunk value"), RunFlow->GetAureliteRunStock(), StockBefore + Chunk->GetOreValue());
	TestEqual(TEXT("carried Duskite unchanged"), RunFlow->GetCarriedOre(), CarriedBefore);
	const int32 Stock = RunFlow->GetAureliteRunStock();
	TestEqual(TEXT("run end credit (no save slot: computed only)"), RunFlow->CreditAureliteAtRunEnd(false, TEXT("test")),
		URRRunFlowSubsystem::ComputeAureliteCredit(Stock, false));
	TestEqual(TEXT("last credit kept for the screens"), RunFlow->GetLastAureliteCredit(), URRRunFlowSubsystem::ComputeAureliteCredit(Stock, false));
	return true;
}

#endif
