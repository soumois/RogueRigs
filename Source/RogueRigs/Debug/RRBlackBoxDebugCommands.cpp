// Rogue Rigs - black box console commands for captures (debug only, compiled out of shipping, task-558): rr.SecondaryObjective.Force
// chooses the secondary objective of the next grid builds, rr.BlackBox.List logs the black boxes, rr.BlackBox.Goto <id> moves the
// miner to the floor nearest to a black box, rr.BlackBox.Damage <id> [amount] deals shot damage to it (task-577).

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Objectives/RRSecondaryObjectiveSubsystem.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"

#if !UE_BUILD_SHIPPING

namespace RRBlackBoxCommands
{
	TAutoConsoleVariable<int32> CVarForceSecondaryObjective(
		TEXT("rr.SecondaryObjective.Force"), 0,
		TEXT("Secondary objective of the next grid builds (read by ARRArenaGrid::ChooseSecondaryObjective): 0 drawn (default), 1 armored crates, 2 black boxes, 3 special barrels, 4 rare ore. ")
		TEXT("Applies to the next builds (a run level); for the first level of a -game run use the command line switch -RRSecondaryObjective=2."),
		ECVF_Cheat);

	/** Straight corridor 2 cells wide from black box Id to the first open floor: direction and the rock cells to clear (empty when none). */
	bool FindCorridor(const ARRArenaGrid* Grid, int32 Id, FIntPoint& OutDirection, TArray<FIntPoint>& OutCells, int32 OnlySide = INDEX_NONE)
	{
		const FRRGridBlackBox* BlackBox = Grid->GetBlackBox(Id);
		if (!BlackBox)
		{
			return false;
		}
		const FIntPoint Min = BlackBox->MinCell;
		const int32 Last = Grid->GetBlackBoxCells() - 1;
		static const FIntPoint Directions[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
		int32 Best = MAX_int32;
		for (int32 Side = 0; Side < 4; ++Side)
		{
			const FIntPoint& Direction = Directions[Side];
			if (OnlySide != INDEX_NONE && Side != OnlySide)
			{
				continue;
			}
			// Two lanes leaving the square on that side (its first two rows or columns).
			const FIntPoint Lanes[2] = {
				Direction.X != 0 ? FIntPoint(Direction.X > 0 ? Min.X + Last : Min.X, Min.Y) : FIntPoint(Min.X, Direction.Y > 0 ? Min.Y + Last : Min.Y),
				Direction.X != 0 ? FIntPoint(Direction.X > 0 ? Min.X + Last : Min.X, Min.Y + 1) : FIntPoint(Min.X + 1, Direction.Y > 0 ? Min.Y + Last : Min.Y) };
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
		TEXT("rr.BlackBox.List: logs every black box of the level (id, cells, centre, health, destroyed) and the secondary objective counter."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			const ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			if (!Grid)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.List: no grid."));
				return;
			}
			for (int32 Id = 0; Id < Grid->GetBlackBoxCount(); ++Id)
			{
				const FRRGridBlackBox* BlackBox = Grid->GetBlackBox(Id);
				const FVector Center = Grid->GetBlackBoxCenter(Id);
				UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.List: black box %d cells (%d, %d) centre (%.0f, %.0f) health %.0f / %.0f, %s."), Id, BlackBox->MinCell.X,
					BlackBox->MinCell.Y, Center.X, Center.Y, BlackBox->Health, BlackBox->MaxHealth, BlackBox->bOpened ? TEXT("destroyed") : TEXT("standing"));
			}
			if (const URRSecondaryObjectiveSubsystem* Objective = World->GetSubsystem<URRSecondaryObjectiveSubsystem>())
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.List: objective '%s', completed %d."), *Objective->GetCounterText().ToString(), Objective->IsCompleted() ? 1 : 0);
			}
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs GotoCommand(
		TEXT("rr.BlackBox.Goto"),
		TEXT("rr.BlackBox.Goto <id> [cells=3] [side 0..3 = +X, -X, +Y, -Y]: moves the player miner onto the floor <cells> cells from black box <id>, on the given side or the side of the shortest straight way out, facing it."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const int32 Gap = Args.Num() > 1 ? FMath::Max(FCString::Atoi(*Args[1]), 1) : 3;
			const int32 Side = Args.Num() > 2 ? FMath::Clamp(FCString::Atoi(*Args[2]), 0, 3) : INDEX_NONE;
			FIntPoint Direction;
			TArray<FIntPoint> Cells;
			if (!Grid || !Miner || !FindCorridor(Grid, Id, Direction, Cells, Side))
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.Goto: refused (no grid, no miner, no black box %d or no way out)."), Id);
				return;
			}
			// From the box centre: half its side (BlackBoxCells / 2 cells) to its face, then Gap cells past the last rock of the way out.
			const FVector Dir(Direction.X, Direction.Y, 0.0);
			const FVector Target = Grid->GetBlackBoxCenter(Id) + Dir * (Grid->GetCellSize() * (0.5 * Grid->GetBlackBoxCells() + Cells.Num() + Gap - 0.5));
			Miner->SetActorLocation(FVector(Target.X, Target.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
			Miner->SetActorRotation(FRotator(0.f, (-Dir).Rotation().Yaw, 0.f));
			UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.Goto: miner %d cell(s) from black box %d toward (%d, %d), %d rock cell(s) on the way, aim yaw %.0f."), Gap, Id,
				Direction.X, Direction.Y, Cells.Num(), (-Dir).Rotation().Yaw);
		}),
		ECVF_Cheat);

	FAutoConsoleCommandWithWorldAndArgs DamageCommand(
		TEXT("rr.BlackBox.Damage"),
		TEXT("rr.BlackBox.Damage <id> [amount=25]: deals <amount> shot damage to black box <id> (task-577: damage number, white flash, health bar; destroyed at 0)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			ARRArenaGrid* Grid = RRCheats::FindCheatGrid(World);
			const int32 Id = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			const float Amount = Args.Num() > 1 ? FCString::Atof(*Args[1]) : 25.f;
			const FRRGridBlackBox* BlackBox = Grid ? Grid->GetBlackBox(Id) : nullptr;
			if (!BlackBox || BlackBox->bOpened)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.BlackBox.Damage: refused (no grid, no black box %d or already destroyed)."), Id);
				return;
			}
			const bool bDestroyed = Grid->DamageBlackBox(Id, Amount, ERRTerrainDamageSource::Shot);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.BlackBox.Damage: black box %d took %.0f, health %.0f / %.0f%s."), Id, Amount, Grid->GetBlackBox(Id)->Health,
				Grid->GetBlackBox(Id)->MaxHealth, bDestroyed ? TEXT(", destroyed") : TEXT(""));
		}),
		ECVF_Cheat);
}

#endif
