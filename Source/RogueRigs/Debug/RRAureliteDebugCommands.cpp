// Rogue Rigs - Aurelite console commands for captures (debug only, compiled out of shipping, task-593-08): rr.Aurelite.Goto [n]
// moves the miner onto the floor next to the n-th nearest Aurelite deposit, rr.Aurelite.Dig [n] breaks it as the drone would,
// rr.Aurelite.Grant <n> adds n to the run stock.

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"

#if !UE_BUILD_SHIPPING

namespace RRAureliteCommands
{
	const FName AureliteId(TEXT("Aurelite"));

	/** Standing Aurelite deposits of Grid, nearest to Miner first. */
	TArray<int32> SortedDeposits(const ARRArenaGrid& Grid, const ARRMiner& Miner)
	{
		TArray<int32> Ids;
		for (int32 Id = 0; Id < Grid.GetDepositCount(); ++Id)
		{
			const FRRGridDeposit* Deposit = Grid.GetDeposit(Id);
			if (Deposit->OreId == AureliteId && Deposit->Cells.Num() > 0 && Grid.GetDepositId(Deposit->Cells[0]) == Id)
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
		TEXT("rr.Aurelite.Goto"),
		TEXT("rr.Aurelite.Goto [n] [cells]: moves the player miner onto the floor nearest to the n-th nearest Aurelite deposit (default 0), then [cells] (default 2) further."),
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
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Aurelite.Goto: no Aurelite deposit %d (%d standing)."), Index, Ids.Num());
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
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Aurelite.Goto: no floor near deposit %d."), Ids[Index]);
				return;
			}
			for (int32 Step = 1; Step < Away && Grid->GetCellType(Best + Dir) == ERRCellType::Floor; ++Step)
			{
				Best += Dir;
			}
			const FVector Location = Grid->GetCellCenter(Best.X, Best.Y);
			Miner->SetActorLocation(FVector(Location.X, Location.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Aurelite.Goto: miner at cell (%d, %d), Aurelite deposit %d at (%d, %d)."), Best.X, Best.Y, Ids[Index], Center.X, Center.Y);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs DigCommand(
		TEXT("rr.Aurelite.Dig"),
		TEXT("rr.Aurelite.Dig [n]: breaks the n-th nearest Aurelite deposit (default 0) as the drone would: its chunks pop."),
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
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Aurelite.Dig %d: %s."), Index, bDug ? TEXT("broken") : TEXT("refused"));
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GrantCommand(
		TEXT("rr.Aurelite.Grant"),
		TEXT("rr.Aurelite.Grant <n>: adds n Aurelite to the run stock (as n chunks picked up)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			URRRunFlowSubsystem* RunFlow = World ? World->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
			if (RunFlow && Args.Num() > 0)
			{
				RunFlow->AddAurelite(FCString::Atoi(*Args[0]));
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Aurelite.Grant: run stock %d."), RunFlow->GetAureliteRunStock());
			}
		}),
		ECVF_Cheat);
}

#endif
