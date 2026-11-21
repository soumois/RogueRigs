// Rogue Rigs - rare ore console commands for captures (debug only, compiled out of shipping, task-579): rr.RareOre.List logs the
// rare veins, rr.RareOre.Goto <id> [cells] moves the miner onto the floor in front of one, rr.RareOre.Dig <id> destroys it as the
// drone would (its shard pops).

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"

#if !UE_BUILD_SHIPPING

namespace RRRareOreCommands
{
	FAutoConsoleCommandWithWorldAndArgs ListCommand(
		TEXT("rr.RareOre.List"),
		TEXT("rr.RareOre.List: logs every rare ore vein of the level (id, cell, floor side, dug) and the secondary objective counter."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			if (!Grid)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.RareOre.List: no grid."));
				return;
			}
			for (int32 Id = 0; Id < Grid->GetRareVeinCount(); ++Id)
			{
				const FRRGridRareVein* RareVein = Grid->GetRareVein(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.RareOre.List: rare vein %d cell (%d, %d), floor side (%d, %d), %s."), Id, RareVein->Cell.X, RareVein->Cell.Y,
					RareVein->FloorSide.X, RareVein->FloorSide.Y, RareVein->bDug ? TEXT("dug") : TEXT("standing"));
			}
			if (const URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.RareOre.List: objective '%s', completed %d."), *Objective->GetCounterText().ToString(), Objective->IsCompleted() ? 1 : 0);
			}
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.RareOre.Goto"),
		TEXT("rr.RareOre.Goto <id> [cells]: moves the player miner onto the open floor in front of rare vein <id>, [cells] (default 2) away from its wall face."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const int32 Away = FMath::Max(Args.Num() > 1 ? FCString::Atoi(*Args[1]) : 2, 1);
			const FRRGridRareVein* RareVein = Grid ? Grid->GetRareVein(Id) : nullptr;
			if (!Miner || !RareVein)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.RareOre.Goto: refused (no grid, no miner or no rare vein %d)."), Id);
				return;
			}
			// Along the floor side while the floor stays open.
			FIntPoint Target = RareVein->Cell + RareVein->FloorSide;
			for (int32 Step = 2; Step <= Away; ++Step)
			{
				const FIntPoint Next = RareVein->Cell + RareVein->FloorSide * Step;
				if (Grid->GetCellType(Next) != ERRCellType::Floor)
				{
					break;
				}
				Target = Next;
			}
			const FVector Location = Grid->GetCellCenter(Target.X, Target.Y);
			Miner->SetActorLocation(FVector(Location.X, Location.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.RareOre.Goto: miner at cell (%d, %d), rare vein %d at (%d, %d)."), Target.X, Target.Y, Id,
				RareVein->Cell.X, RareVein->Cell.Y);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs DigCommand(
		TEXT("rr.RareOre.Dig"),
		TEXT("rr.RareOre.Dig <id>: destroys rare vein <id> as the drone would at the end of its dig: the vein goes and its shard pops."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const FRRGridRareVein* RareVein = Grid ? Grid->GetRareVein(Id) : nullptr;
			const bool bDug = RareVein && !RareVein->bDug && Grid->DestroyCell(RareVein->Cell, ERRTerrainDamageSource::Drone);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.RareOre.Dig: rare vein %d %s."), Id, bDug ? TEXT("dug") : TEXT("refused"));
		}),
		ECVF_Cheat);
}

#endif
