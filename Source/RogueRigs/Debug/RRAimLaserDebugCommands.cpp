// Rogue Rigs - aim laser visual check command (debug only, compiled out of shipping): rr.Debug.AimAtBlock points the player miner's
// aim at the nearest barrel or rock wall, so a capture shows the aim laser end dot on it (task-561).

#include "CoreMinimal.h"
#include "Debug/RRCheats.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "World/RRWorld.h"

#if !UE_BUILD_SHIPPING

namespace RRAimLaserDebugCommands
{
	/** The barrel cell nearest to Location; false when the grid has none. */
	bool FindNearestBarrel(const ARRArenaGrid& Grid, const FVector& Location, FIntPoint& OutCell)
	{
		double BestDistance = TNumericLimits<double>::Max();
		bool bFound = false;
		const FIntPoint Size = Grid.GetGridSize();
		for (int32 Y = 0; Y < Size.Y; ++Y)
		{
			for (int32 X = 0; X < Size.X; ++X)
			{
				if (Grid.GetCellType(FIntPoint(X, Y)) != ERRCellType::Barrel)
				{
					continue;
				}
				const double Distance = FVector::DistSquared2D(Grid.GetCellCenter(X, Y), Location);
				if (Distance < BestDistance)
				{
					BestDistance = Distance;
					OutCell = FIntPoint(X, Y);
					bFound = true;
				}
			}
		}
		return bFound;
	}

	/**
	 * rr.Debug.AimAtBlock <barrel|rock> [Distance]: barrel: moves the player miner Distance uu (default 300) from the nearest barrel,
	 * on the first floor spot (turning by 30 degrees) with a clear line to it, and fixes the aim on it. rock: keeps the miner in
	 * place and fixes the aim on the nearest block within 1500 uu at least Distance (default 150) away, over 72 headings.
	 */
	FAutoConsoleCommandWithWorldAndArgs AimAtBlockCommand(
		TEXT("rr.Debug.AimAtBlock"),
		TEXT("rr.Debug.AimAtBlock <barrel|rock> [Distance]: fixes the player miner's aim on the nearest barrel (miner moved Distance uu from it, default 300) or the nearest rock at least Distance uu away (default 150) (visual checks of the aim laser dot)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateLambda([](const TArray<FString>& Args, UWorld* World)
		{
			World = World ? World : RRCheats::FindCheatWorld();
			ARRMiner* Miner = RRCheats::FindPlayerMiner(World);
			const ARRArenaGrid* Grid = World ? RRWorld::FindArenaGrid(World) : nullptr;
			if (!Miner || !Grid || Args.Num() < 1)
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.AimAtBlock <barrel|rock> [Distance]: needs a mode, a player miner and a grid."));
				return;
			}
			const bool bBarrel = Args[0].Equals(TEXT("barrel"), ESearchCase::IgnoreCase);
			const float Distance = Args.Num() > 1 ? FCString::Atof(*Args[1]) : (bBarrel ? 300.f : 150.f);
			if (bBarrel)
			{
				FIntPoint Cell;
				if (!FindNearestBarrel(*Grid, Miner->GetActorLocation(), Cell))
				{
					UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.AimAtBlock barrel: no barrel in the grid."));
					return;
				}
				const FVector Target = Grid->GetCellCenter(Cell.X, Cell.Y);
				for (int32 Turn = 0; Turn < 12; ++Turn)
				{
					const FVector Candidate = Target + FVector::XAxisVector.RotateAngleAxis(30.f * static_cast<float>(Turn), FVector::ZAxisVector) * Distance;
					const FVector ToBarrel = (Target - Candidate).GetSafeNormal2D();
					// Clear up to the barrel cell face (half a cell, plus a margin, short of its centre).
					const float Clear = Grid->GetClearDistance(Candidate, ToBarrel, Distance);
					if (Grid->IsBlockCell(Grid->GetCellAtWorld(Candidate)) || Clear < Distance - Grid->GetCellSize())
					{
						continue;
					}
					Miner->SetActorLocation(FVector(Candidate.X, Candidate.Y, Miner->GetActorLocation().Z), false, nullptr, ETeleportType::TeleportPhysics);
					Miner->SetDebugAimOverride(ToBarrel.Rotation().Yaw);
					UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.AimAtBlock barrel: cell (%d, %d), miner at %s, aim yaw %.1f."), Cell.X, Cell.Y,
						*Candidate.ToCompactString(), ToBarrel.Rotation().Yaw);
					return;
				}
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.AimAtBlock barrel: no floor spot %.0f uu from cell (%d, %d) with a clear line."), Distance, Cell.X, Cell.Y);
				return;
			}

			const FVector From = Miner->GetActorLocation();
			float BestClear = TNumericLimits<float>::Max();
			float BestYaw = 0.f;
			for (int32 Step = 0; Step < 72; ++Step)
			{
				const float Yaw = 5.f * static_cast<float>(Step);
				const float Clear = Grid->GetClearDistance(From, FRotator(0.f, Yaw, 0.f).Vector(), 1500.f);
				if (Clear >= Distance && Clear < 1500.f && Clear < BestClear)
				{
					BestClear = Clear;
					BestYaw = Yaw;
				}
			}
			if (BestClear == TNumericLimits<float>::Max())
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.AimAtBlock rock: no block between %.0f and 1500 uu."), Distance);
				return;
			}
			Miner->SetDebugAimOverride(BestYaw);
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.AimAtBlock rock: aim yaw %.1f, block at %.0f uu from %s."), BestYaw, BestClear, *From.ToCompactString());
		}),
		ECVF_Cheat);
}

#endif
