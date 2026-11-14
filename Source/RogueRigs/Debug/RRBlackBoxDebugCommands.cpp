// Rogue Rigs - black box console commands for captures (debug only, compiled out of shipping, task-558): rr.SecondaryObjective.Force
// chooses the secondary objective of the next grid builds, rr.BlackBox.List logs the black boxes, rr.BlackBox.Goto <id> moves the
// miner to the floor nearest to a black box, rr.BlackBox.Reach <id> clears a corridor through the rock to it and puts the miner
// against it so the drone digs it out.

#include "CoreMinimal.h"
#include "Components/CapsuleComponent.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "World/RRWorld.h"

#if !UE_BUILD_SHIPPING

namespace RRBlackBoxCommands
{
	TAutoConsoleVariable<int32> CVarForceSecondaryObjective(
		TEXT("rr.SecondaryObjective.Force"), 0,
		TEXT("Secondary objective of the next grid builds (read by ARRArenaGrid::ChooseSecondaryObjective): 0 drawn (default), 1 armored crates, 2 black boxes, 3 special barrels. ")
		TEXT("Applies to the next builds (a run level); for the first level of a -game run use the command line switch -RRSecondaryObjective=2."),
		ECVF_Cheat);

	ARRArenaGrid* FindGrid(UWorld*& World)
	{
		World = World ? World : RRCheats::FindCheatWorld();
		return World ? RRWorld::FindArenaGrid(World) : nullptr;
	}

	/** Straight corridor 2 cells wide from black box Id to the first open floor: direction and the rock cells to clear (empty when none). */
	bool FindCorridor(const ARRArenaGrid* Grid, int32 Id, FIntPoint& OutDirection, TArray<FIntPoint>& OutCells)
	{
		const FRRGridBlackBox* BlackBox = Grid->GetBlackBox(Id);
		if (!BlackBox)
		{
			return false;
		}
		const FIntPoint Min = BlackBox->MinCell;
		static const FIntPoint Directions[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
		int32 Best = MAX_int32;
		for (const FIntPoint& Direction : Directions)
		{
			// The two lanes leaving the 2 x 2 on that side.
			const FIntPoint Lanes[2] = {
				Direction.X != 0 ? FIntPoint(Direction.X > 0 ? Min.X + 1 : Min.X, Min.Y) : FIntPoint(Min.X, Direction.Y > 0 ? Min.Y + 1 : Min.Y),
				Direction.X != 0 ? FIntPoint(Direction.X > 0 ? Min.X + 1 : Min.X, Min.Y + 1) : FIntPoint(Min.X + 1, Direction.Y > 0 ? Min.Y + 1 : Min.Y) };
			TArray<FIntPoint> Cells;
			bool bOpen = false;
			for (int32 Step = 1; Step <= 40 && !bOpen; ++Step)
			{
				bool bBothOpen = true;
				for (const FIntPoint& Lane : Lanes)
				{
					const FIntPoint Cell = Lane + Direction * Step;
					const ERRCellType Type = Grid->GetCellType(Cell);
					if (Type == ERRCellType::Void || Type == ERRCellType::Barrel || Type == ERRCellType::ArmoredCrate || Type == ERRCellType::BlackBox)
					{
						Step = 41;
						bBothOpen = false;
						break;
					}
					if (Grid->IsBlockCell(Cell))
					{
						Cells.Add(Cell);
						bBothOpen = false;
					}
				}
				bOpen = bBothOpen && Step <= 40;
			}
			if (bOpen && Cells.Num() < Best)
			{
				Best = Cells.Num();
				OutDirection = Direction;
				OutCells = Cells;
			}
		}
		return Best != MAX_int32;
	}

	FAutoConsoleCommandWithWorldAndArgs ListCommand(
		TEXT("rr.BlackBox.List"),
		TEXT("rr.BlackBox.List: logs every black box of the level (id, cells, centre, burial depth, opened) and the secondary objective counter."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const ARRArenaGrid* Grid = FindGrid(World);
			if (!Grid)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.List: no grid."));
				return;
			}
			for (int32 Id = 0; Id < Grid->GetBlackBoxCount(); ++Id)
			{
				const FRRGridBlackBox* BlackBox = Grid->GetBlackBox(Id);
				const FVector Center = Grid->GetBlackBoxCenter(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.List: black box %d cells (%d, %d) centre (%.0f, %.0f) burial depth %d, %s."), Id, BlackBox->MinCell.X,
					BlackBox->MinCell.Y, Center.X, Center.Y, BlackBox->BurialDepth, BlackBox->bOpened ? TEXT("opened") : TEXT("buried"));
			}
			if (const URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.List: objective '%s', completed %d."), *Objective->GetCounterText().ToString(), Objective->IsCompleted() ? 1 : 0);
			}
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.BlackBox.Goto"),
		TEXT("rr.BlackBox.Goto <id>: moves the player miner onto the open floor at the end of the shortest straight way out of black box <id> (the wall it is buried in)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			FIntPoint Direction;
			TArray<FIntPoint> Cells;
			if (!Grid || !Miner || !FindCorridor(Grid, Id, Direction, Cells))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.Goto: refused (no grid, no miner, no black box %d or no way out)."), Id);
				return;
			}
			// Two cells past the last rock of the corridor, on its axis.
			const FIntPoint Last = Cells.Num() > 0 ? Cells.Last() : Grid->GetBlackBox(Id)->MinCell;
			const FIntPoint Floor = Last + Direction * 2;
			const FVector Target = Grid->GetCellCenter(Floor.X, Floor.Y);
			Miner->SetActorLocation(FVector(Target.X, Target.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.Goto: miner at cell (%d, %d), %d rock cell(s) between it and black box %d."), Floor.X, Floor.Y, Cells.Num(), Id);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs ReachCommand(
		TEXT("rr.BlackBox.Reach"),
		TEXT("rr.BlackBox.Reach <id>: destroys the rock of the shortest straight corridor (2 cells wide) from black box <id> to open floor and puts the player miner against it, so the drone digs it out."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = FindGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			FIntPoint Direction;
			TArray<FIntPoint> Cells;
			if (!Grid || !Miner || !FindCorridor(Grid, Id, Direction, Cells))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.Reach: refused (no grid, no miner, no black box %d or no way out)."), Id);
				return;
			}
			for (const FIntPoint& Cell : Cells)
			{
				Grid->DestroyCell(Cell, ERRTerrainDamageSource::Drone);
			}
			// Miner in the first corridor cell, between its two lanes, the capsule touching the wreck face.
			const FIntPoint Min = Grid->GetBlackBox(Id)->MinCell;
			const FVector Center = Grid->GetBlackBoxCenter(Id);
			const double Half = Grid->GetCellSize();
			const double Radius = Miner->GetCapsuleComponent() ? Miner->GetCapsuleComponent()->GetScaledCapsuleRadius() : 30.0;
			const FVector Dir(Direction.X, Direction.Y, 0.0);
			const FVector Destination = Center + Dir * (Half + Radius + 1.0);
			Miner->SetActorLocation(FVector(Destination.X, Destination.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			Miner->SetActorRotation(FRotator(0.f, (-Dir).Rotation().Yaw, 0.f));
			UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.Reach: %d rock cell(s) cleared toward (%d, %d), miner against black box %d at (%d, %d)."), Cells.Num(),
				Direction.X, Direction.Y, Id, Min.X, Min.Y);
		}),
		ECVF_Cheat);
}

#endif
