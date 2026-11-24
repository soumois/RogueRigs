// Rogue Rigs - Riftstone console commands for captures (debug only, compiled out of shipping, task-593-08): rr.Riftstone.Goto [n]
// moves the miner onto the floor next to the n-th nearest Riftstone deposit, rr.Riftstone.Dig [n] breaks it as the drone would,
// rr.Riftstone.Grant <n> adds n to the run stock.

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"

#if !UE_BUILD_SHIPPING

namespace RRRiftstoneCommands
{
	const FName RiftstoneId(TEXT("Riftstone"));

	/** Standing Riftstone deposits of Grid, nearest to Miner first. */
	TArray<int32> SortedDeposits(const ARRArenaGrid& Grid, const ARRMiner& Miner)
	{
		TArray<int32> Ids;
		for (int32 Id = 0; Id < Grid.GetDepositCount(); ++Id)
		{
			const FRRGridDeposit* Deposit = Grid.GetDeposit(Id);
			if (Deposit->OreId == RiftstoneId && Deposit->Cells.Num() > 0 && Grid.GetDepositId(Deposit->Cells[0]) == Id)
			{
				Ids.Add(Id);
			}
		}
		const FVector From = Miner.GetActorLocation();
		Ids.Sort([&Grid, From](int32 A, int32 B)
		{
			const FIntPoint CA = Grid.GetDeposit(A)->Cells[0];
			const FIntPoint CB = Grid.GetDeposit(B)->Cells[0];
			return FVector::DistSquared2D(Grid.GetCellCenter(CA.X, CA.Y), From) < FVector::DistSquared2D(Grid.GetCellCenter(CB.X, CB.Y), From);
		});
		return Ids;
	}

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.Riftstone.Goto"),
		TEXT("rr.Riftstone.Goto [n] [cells]: moves the player miner onto the floor nearest to the n-th nearest Riftstone deposit (default 0), then [cells] (default 2) further."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			if (!Grid || !Miner)
			{
				return;
			}
			const TArray<int32> Ids = SortedDeposits(*Grid, *Miner);
			const int32 Index = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const int32 Away = FMath::Max(Args.Num() > 1 ? FCString::Atoi(*Args[1]) : 2, 1);
			if (!Ids.IsValidIndex(Index))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Riftstone.Goto: no Riftstone deposit %d (%d standing)."), Index, Ids.Num());
				return;
			}
			// Nearest floor cell around the deposit (ring search), then a few cells further away in the same direction while open.
			const FRRGridDeposit* Deposit = Grid->GetDeposit(Ids[Index]);
			const FIntPoint Center = Deposit->Cells[0];
			FIntPoint Best(-1, -1);
			FIntPoint Dir(0, 0);
			for (int32 Radius = 1; Radius <= 12 && Best.X < 0; ++Radius)
			{
				for (const FIntPoint& Step : { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) })
				{
					for (const FIntPoint& Cell : Deposit->Cells)
					{
						const FIntPoint Candidate = Cell + Step * Radius;
						if (Grid->GetCellType(Candidate) == ERRCellType::Floor)
						{
							Best = Candidate;
							Dir = Step;
							break;
						}
					}
					if (Best.X >= 0)
					{
						break;
					}
				}
			}
			if (Best.X < 0)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Riftstone.Goto: no floor near deposit %d."), Ids[Index]);
				return;
			}
			for (int32 Step = 1; Step < Away && Grid->GetCellType(Best + Dir) == ERRCellType::Floor; ++Step)
			{
				Best += Dir;
			}
			const FVector Location = Grid->GetCellCenter(Best.X, Best.Y);
			Miner->SetActorLocation(FVector(Location.X, Location.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Riftstone.Goto: miner at cell (%d, %d), Riftstone deposit %d at (%d, %d)."), Best.X, Best.Y, Ids[Index], Center.X, Center.Y);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs DigCommand(
		TEXT("rr.Riftstone.Dig"),
		TEXT("rr.Riftstone.Dig [n]: breaks the n-th nearest Riftstone deposit (default 0) as the drone would: its chunks pop."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			if (!Grid || !Miner)
			{
				return;
			}
			const TArray<int32> Ids = SortedDeposits(*Grid, *Miner);
			const int32 Index = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			bool bDug = false;
			if (Ids.IsValidIndex(Index))
			{
				const TArray<FIntPoint> Cells = Grid->GetDeposit(Ids[Index])->Cells;
				for (const FIntPoint& Cell : Cells)
				{
					bDug |= Grid->DestroyCell(Cell, ERRTerrainDamageSource::Drone);
				}
			}
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Riftstone.Dig %d: %s."), Index, bDug ? TEXT("broken") : TEXT("refused"));
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GrantCommand(
		TEXT("rr.Riftstone.Grant"),
		TEXT("rr.Riftstone.Grant <n>: adds n Riftstone to the run stock (as n chunks picked up)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			URRRunFlowSubsystem* RunFlow = World ? World->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
			if (RunFlow && Args.Num() > 0)
			{
				RunFlow->AddRiftstone(FCString::Atoi(*Args[0]));
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Riftstone.Grant: run stock %d."), RunFlow->GetRiftstoneRunStock());
			}
		}),
		ECVF_Cheat);
}

#endif
