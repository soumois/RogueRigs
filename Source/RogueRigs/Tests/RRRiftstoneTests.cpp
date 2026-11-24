// Rogue Rigs - automation tests of Riftstone (task-593-03): deposits on the 4 run layouts (OreTypes.csv row Riftstone, own pickup
// class), a Riftstone chunk counts on the run stock and not on the Duskite, credit rules at the run end (80 % lost, x 1.2 won).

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

namespace RRRiftstoneTests
{
	using namespace RRTestHarness;
	using namespace RRTestAccess;

	const FName RiftstoneId(TEXT("Riftstone"));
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRiftstonePlacementTest, "RogueRigs.Riftstone.Placement",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRiftstonePlacementTest::RunTest(const FString& Parameters)
{
	using namespace RRRiftstoneTests;
	FRROreTypeRow Row;
	if (!TestTrue(TEXT("OreTypes.csv row Riftstone"), ARRArenaGrid::GetOreType(RiftstoneId, Row)))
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
		const int32 Placed = Grid->GetPlacedDepositCount(RiftstoneId);
		const int32 Riftstone = Placed * BlocksPerDeposit * Row.ChunkValue;
		AddInfo(FString::Printf(TEXT("%s: %d Riftstone deposits, %d Riftstone, %d Duskite deposits."), *Layout, Placed, Riftstone,
			Grid->GetPlacedDepositCount(FName(TEXT("Duskite")))));
		TestTrue(FString::Printf(TEXT("%s: about the row target of Riftstone blocks (%d)"), *Layout, Riftstone),
			Placed * BlocksPerDeposit >= Row.VeinBlockTarget - BlocksPerDeposit && Placed <= Row.VeinCountMax);
		TestTrue(FString::Printf(TEXT("%s: Duskite still placed"), *Layout), Grid->GetPlacedDepositCount(FName(TEXT("Duskite"))) > 0);
		int32 Checked = 0;
		for (int32 Id = 0; Id < Grid->GetDepositCount(); ++Id)
		{
			const FRRGridDeposit* Deposit = Grid->GetDeposit(Id);
			if (Deposit->OreId != RiftstoneId)
			{
				continue;
			}
			++Checked;
			TestEqual(TEXT("Riftstone deposit is an ore block deposit"), Deposit->CellType, ERRCellType::Ore);
			TestTrue(TEXT("Riftstone deposit drops a Riftstone pickup"), Deposit->PickupClass && Deposit->PickupClass->GetDefaultObject<ARRPickup>()->IsRiftstone());
			TestNotNull(TEXT("Riftstone deposit has its crystal material"), Deposit->CrystalMaterial.Get());
		}
		TestEqual(TEXT("every placed Riftstone deposit listed"), Checked, Placed);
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

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRiftstonePickupTest, "RogueRigs.Riftstone.PickupAndCredit",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRiftstonePickupTest::RunTest(const FString& Parameters)
{
	using namespace RRRiftstoneTests;
	// Credit rules: floor(0.8 x stock) lost, floor(1.2 x stock) won (URRRunSettings).
	const URRRunSettings* Settings = GetDefault<URRRunSettings>();
	for (const int32 Stock : { 0, 1, 7, 10, 83 })
	{
		TestEqual(FString::Printf(TEXT("lost credit of %d"), Stock), URRRunFlowSubsystem::ComputeRiftstoneCredit(Stock, false),
			FMath::FloorToInt32(Stock * Settings->RiftstoneKeptOnLoss + 1e-6));
		TestEqual(FString::Printf(TEXT("won credit of %d"), Stock), URRRunFlowSubsystem::ComputeRiftstoneCredit(Stock, true),
			FMath::FloorToInt32(Stock * Settings->RiftstoneWonMultiplier + 1e-6));
	}
	TestEqual(TEXT("10 lost keeps 8"), URRRunFlowSubsystem::ComputeRiftstoneCredit(10, false), 8);
	TestEqual(TEXT("10 won gives 12"), URRRunFlowSubsystem::ComputeRiftstoneCredit(10, true), 12);

	FTestWorld TestWorld;
	ARRArenaGrid* Grid = SpawnGrid(*this, TestWorld);
	ARRMiner* Miner = Grid ? SpawnMiner(*this, TestWorld, Grid, RockWestFloorCell) : nullptr;
	URRRunFlowSubsystem* RunFlow = TestWorld.Get()->GetSubsystem<URRRunFlowSubsystem>();
	FRROreTypeRow Row;
	if (!TestNotNull(TEXT("miner"), Miner) || !TestNotNull(TEXT("run flow"), RunFlow) || !TestTrue(TEXT("row"), ARRArenaGrid::GetOreType(RiftstoneId, Row)))
	{
		return false;
	}
	StopMinerWeapons(Miner);
	UClass* RiftClass = Row.PickupClass.TryLoadClass<ARRPickup>();
	ARRPickup* Chunk = RiftClass ? TestWorld.Spawn<ARRPickup>(RiftClass, Miner->GetActorLocation() + FVector(300.f, 0.f, 0.f)) : nullptr;
	if (!TestNotNull(TEXT("Riftstone pickup spawned"), Chunk))
	{
		return false;
	}
	const int32 CarriedBefore = RunFlow->GetCarriedOre();
	const int32 StockBefore = RunFlow->GetRiftstoneRunStock();
	FPickupAccess::CollectBy(Chunk, Miner);
	TestEqual(TEXT("Riftstone run stock + chunk value"), RunFlow->GetRiftstoneRunStock(), StockBefore + Chunk->GetOreValue());
	TestEqual(TEXT("carried Duskite unchanged"), RunFlow->GetCarriedOre(), CarriedBefore);
	const int32 Stock = RunFlow->GetRiftstoneRunStock();
	TestEqual(TEXT("run end credit (no save slot: computed only)"), RunFlow->CreditRiftstoneAtRunEnd(false, TEXT("test")),
		URRRunFlowSubsystem::ComputeRiftstoneCredit(Stock, false));
	TestEqual(TEXT("last credit kept for the screens"), RunFlow->GetLastRiftstoneCredit(), URRRunFlowSubsystem::ComputeRiftstoneCredit(Stock, false));
	return true;
}

#endif
