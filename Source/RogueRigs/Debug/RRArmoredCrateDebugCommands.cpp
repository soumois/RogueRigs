// Rogue Rigs - armored crate console commands for captures (debug only, compiled out of shipping, task-557): rr.Crate.List logs the
// crates of the level, rr.Crate.Goto <id> [distance] moves the miner next to a crate, rr.Crate.Blast <id> lights the barrel nearest
// to a crate as a shot would (its explosion 1.5 s later opens the crate when it reaches it).

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "World/RRWorld.h"

#if !UE_BUILD_SHIPPING

namespace RRArmoredCrateCommands
{
	ARRArenaGrid* FindGrid(UWorld*& World)
	{
		World = World ? World : RRCheats::FindCheatWorld();
		return World ? RRWorld::FindArenaGrid(World) : nullptr;
	}

	FAutoConsoleCommandWithWorldAndArgs ListCommand(
		TEXT("rr.Crate.List"),
		TEXT("rr.Crate.List: logs every armored crate of the level (id, cells, centre, nearest barrel, opened) and the secondary objective counter."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const ARRArenaGrid* Grid = FindGrid(World);
			if (!Grid)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Crate.List: no grid."));
				return;
			}
			for (int32 Id = 0; Id < Grid->GetArmoredCrateCount(); ++Id)
			{
				const FRRGridArmoredCrate* Crate = Grid->GetArmoredCrate(Id);
				const FVector Center = Grid->GetArmoredCrateCenter(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Crate.List: crate %d cells (%d, %d) centre (%.0f, %.0f) nearest barrel %.0f uu, %s."), Id, Crate->MinCell.X,
					Crate->MinCell.Y, Center.X, Center.Y, Crate->BarrelDistance, Crate->bOpened ? TEXT("opened") : TEXT("closed"));
			}
			if (const URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Crate.List: objective '%s', completed %d."), *Objective->GetCounterText().ToString(), Objective->IsCompleted() ? 1 : 0);
			}
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.Crate.Goto"),
		TEXT("rr.Crate.Goto <id> [Distance]: moves the player miner Distance uu (default 250) from armored crate <id>, on the first free spot."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			if (!Grid || !Miner || !Grid->GetArmoredCrate(Id))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Crate.Goto: refused (no grid, no miner or no crate %d)."), Id);
				return;
			}
			const float Distance = Args.Num() > 1 ? FCString::Atof(*Args[1]) : 250.f;
			const FVector Target = Grid->GetArmoredCrateCenter(Id);
			for (int32 Turn = 0; Turn < 12; ++Turn)
			{
				const FVector Candidate = Target + FVector(0.f, 1.f, 0.f).RotateAngleAxis(30.f * static_cast<float>(Turn), FVector::ZAxisVector) * Distance;
				if (!Grid->IsBlockCell(Grid->GetCellAtWorld(Candidate)) && Grid->GetCellType(Grid->GetCellAtWorld(Candidate)) != ERRCellType::Void)
				{
					Miner->SetActorLocation(FVector(Candidate.X, Candidate.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
					UE_LOG(LogRogueRigs, Log, TEXT("rr.Crate.Goto: miner at (%.0f, %.0f), %.0f uu from crate %d."), Candidate.X, Candidate.Y, Distance, Id);
					return;
				}
			}
			UE_LOG(LogRogueRigs, Warning, TEXT("rr.Crate.Goto: no free spot %.0f uu from crate %d."), Distance, Id);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs BlastCommand(
		TEXT("rr.Crate.Blast"),
		TEXT("rr.Crate.Blast <id>: lights the fuse of the barrel nearest to armored crate <id> as a shot would."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			if (!Grid || !Grid->GetArmoredCrate(Id))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Crate.Blast: refused (no grid or no crate %d)."), Id);
				return;
			}
			const FVector Center = Grid->GetArmoredCrateCenter(Id);
			const FIntPoint Size = Grid->GetGridSize();
			FIntPoint Best(-1, -1);
			double BestDistance = TNumericLimits<double>::Max();
			for (int32 Y = 0; Y < Size.Y; ++Y)
			{
				for (int32 X = 0; X < Size.X; ++X)
				{
					if (Grid->GetCellType(FIntPoint(X, Y)) == ERRCellType::Barrel && !Grid->IsBarrelFusing(FIntPoint(X, Y)))
					{
						const double Distance = FVector::Dist2D(Grid->GetCellCenter(X, Y), Center);
						if (Distance < BestDistance)
						{
							BestDistance = Distance;
							Best = FIntPoint(X, Y);
						}
					}
				}
			}
			const bool bLit = Best.X >= 0 && Grid->DestroyCell(Best, ERRTerrainDamageSource::Shot);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Crate.Blast: crate %d, barrel (%d, %d) %.0f uu away %s."), Id, Best.X, Best.Y, BestDistance, bLit ? TEXT("lit") : TEXT("not lit"));
		}),
		ECVF_Cheat);
}

#endif
