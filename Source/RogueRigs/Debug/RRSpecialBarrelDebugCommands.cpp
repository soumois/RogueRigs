// Rogue Rigs - special barrel console commands for captures (debug only, compiled out of shipping, task-559): rr.SpecialBarrel.List
// logs the special barrels, rr.SpecialBarrel.Goto <id> [cells] moves the miner to the open floor nearest to one, rr.SpecialBarrel.Blast
// <id> destroys it as a shot would (its fuse lights, it explodes 1.5 s later and counts).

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

namespace RRSpecialBarrelCommands
{
	ARRArenaGrid* FindGrid(UWorld*& World)
	{
		World = World ? World : RRCheats::FindCheatWorld();
		return World ? RRWorld::FindArenaGrid(World) : nullptr;
	}

	/** Nearest Floor cell to Cell (square rings outward, up to 40 cells), or (-1, -1). */
	FIntPoint FindNearestFloor(const ARRArenaGrid* Grid, FIntPoint Cell)
	{
		for (int32 Ring = 1; Ring <= 40; ++Ring)
		{
			FIntPoint Best(-1, -1);
			double BestDistance = TNumericLimits<double>::Max();
			for (int32 DY = -Ring; DY <= Ring; ++DY)
			{
				for (int32 DX = -Ring; DX <= Ring; ++DX)
				{
					const FIntPoint Candidate = Cell + FIntPoint(DX, DY);
					if ((FMath::Abs(DX) == Ring || FMath::Abs(DY) == Ring) && Grid->GetCellType(Candidate) == ERRCellType::Floor)
					{
						const double Distance = FVector2D(DX, DY).Size();
						if (Distance < BestDistance)
						{
							BestDistance = Distance;
							Best = Candidate;
						}
					}
				}
			}
			if (Best.X >= 0)
			{
				return Best;
			}
		}
		return FIntPoint(-1, -1);
	}

	FAutoConsoleCommandWithWorldAndArgs ListCommand(
		TEXT("rr.SpecialBarrel.List"),
		TEXT("rr.SpecialBarrel.List: logs every special barrel of the level (id, cell, wall or rock depth, destroyed) and the secondary objective counter."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const ARRArenaGrid* Grid = FindGrid(World);
			if (!Grid)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.SpecialBarrel.List: no grid."));
				return;
			}
			for (int32 Id = 0; Id < Grid->GetSpecialBarrelCount(); ++Id)
			{
				const FRRGridSpecialBarrel* SpecialBarrel = Grid->GetSpecialBarrel(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.SpecialBarrel.List: special barrel %d cell (%d, %d) %s, %s."), Id, SpecialBarrel->Cell.X, SpecialBarrel->Cell.Y,
					SpecialBarrel->bInWall ? TEXT("in a wall") : *FString::Printf(TEXT("in rock, depth %d"), SpecialBarrel->BurialDepth),
					SpecialBarrel->bDestroyed ? TEXT("destroyed") : TEXT("standing"));
			}
			if (const URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.SpecialBarrel.List: objective '%s', completed %d."), *Objective->GetCounterText().ToString(), Objective->IsCompleted() ? 1 : 0);
			}
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.SpecialBarrel.Goto"),
		TEXT("rr.SpecialBarrel.Goto <id> [cells]: moves the player miner onto the open floor nearest to special barrel <id>, then [cells] (default 2) further away from it."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const int32 Away = Args.Num() > 1 ? FCString::Atoi(*Args[1]) : 2;
			const FRRGridSpecialBarrel* SpecialBarrel = Grid ? Grid->GetSpecialBarrel(Id) : nullptr;
			const FIntPoint Floor = SpecialBarrel ? FindNearestFloor(Grid, SpecialBarrel->Cell) : FIntPoint(-1, -1);
			if (!Miner || Floor.X < 0)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.SpecialBarrel.Goto: refused (no grid, no miner, no special barrel %d or no floor near it)."), Id);
				return;
			}
			// Step further along the barrel-to-floor direction while the floor stays open.
			const FVector2D Direction = FVector2D(Floor - SpecialBarrel->Cell).GetSafeNormal();
			FIntPoint Target = Floor;
			for (int32 Step = 1; Step <= Away; ++Step)
			{
				const FIntPoint Next(FMath::RoundToInt32(Floor.X + Direction.X * Step), FMath::RoundToInt32(Floor.Y + Direction.Y * Step));
				if (Grid->GetCellType(Next) != ERRCellType::Floor)
				{
					break;
				}
				Target = Next;
			}
			const FVector Location = Grid->GetCellCenter(Target.X, Target.Y);
			Miner->SetActorLocation(FVector(Location.X, Location.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.SpecialBarrel.Goto: miner at cell (%d, %d), special barrel %d at (%d, %d)."), Target.X, Target.Y, Id,
				SpecialBarrel->Cell.X, SpecialBarrel->Cell.Y);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs BlastCommand(
		TEXT("rr.SpecialBarrel.Blast"),
		TEXT("rr.SpecialBarrel.Blast <id>: destroys special barrel <id> as a shot would: its fuse lights and it explodes 1.5 s later."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const FRRGridSpecialBarrel* SpecialBarrel = Grid ? Grid->GetSpecialBarrel(Id) : nullptr;
			const bool bLit = SpecialBarrel && !SpecialBarrel->bDestroyed && Grid->DestroyCell(SpecialBarrel->Cell, ERRTerrainDamageSource::Shot);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.SpecialBarrel.Blast: special barrel %d %s."), Id, bLit ? TEXT("fuse lit") : TEXT("refused"));
		}),
		ECVF_Cheat);
}

#endif
