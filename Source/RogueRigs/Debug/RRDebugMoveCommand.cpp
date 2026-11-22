// Rogue Rigs - rr.Debug.Move (task-591): a held move input for the player miner in -game captures (walking into rock).

#include "CoreMinimal.h"

#if !UE_BUILD_SHIPPING

#include "Containers/Ticker.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "Grid/RRArenaGrid.h"
#include "HAL/IConsoleManager.h"
#include "Kismet/GameplayStatics.h"
#include "Player/RRMiner.h"
#include "RogueRigs.h"
#include "World/RRWorld.h"

namespace RRDebugMoveCommand
{
	namespace
	{
		FTSTicker::FDelegateHandle TickerHandle;
		FVector MoveDirection = FVector::ZeroVector;
		float RemainingSeconds = 0.f;

		ARRMiner* FindPlayerMiner()
		{
			UWorld* World = GEngine && GEngine->GameViewport ? GEngine->GameViewport->GetWorld() : nullptr;
			return World ? Cast<ARRMiner>(UGameplayStatics::GetPlayerPawn(World, 0)) : nullptr;
		}

		void Stop()
		{
			if (TickerHandle.IsValid())
			{
				FTSTicker::GetCoreTicker().RemoveTicker(TickerHandle);
				TickerHandle.Reset();
			}
			MoveDirection = FVector::ZeroVector;
		}

		/** Feeds the held direction as a full stick move (screen axes of ARRMiner::ApplyMoveInput) once per frame. */
		bool TickMove(float DeltaSeconds)
		{
			ARRMiner* Miner = FindPlayerMiner();
			RemainingSeconds -= DeltaSeconds;
			if (Miner == nullptr || RemainingSeconds <= 0.f)
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.Move: done."));
				TickerHandle.Reset();
				MoveDirection = FVector::ZeroVector;
				return false;
			}
			const FVector Up = Miner->GetScreenUpDirection();
			const FVector Right = FVector::CrossProduct(FVector::UpVector, Up);
			Miner->ApplyMoveInput(FVector2D(FVector::DotProduct(MoveDirection, Right), FVector::DotProduct(MoveDirection, Up)));
			return true;
		}

		/** Axis direction (unit, Z = 0) from the miner cell toward the nearest diggable block in its row or column, within 10 cells; zero when none. */
		FVector NearestRockAxis(const ARRMiner* Miner)
		{
			const ARRArenaGrid* Grid = RRWorld::FindArenaGrid(Miner->GetWorld());
			if (Grid == nullptr)
			{
				return FVector::ZeroVector;
			}
			const FIntPoint Center = Grid->GetCellAtWorld(Miner->GetActorLocation());
			static const FIntPoint Sides[] = { FIntPoint(1, 0), FIntPoint(-1, 0), FIntPoint(0, 1), FIntPoint(0, -1) };
			int32 BestSteps = TNumericLimits<int32>::Max();
			FVector Best = FVector::ZeroVector;
			for (const FIntPoint& Side : Sides)
			{
				for (int32 Steps = 1; Steps <= 10 && Steps < BestSteps; ++Steps)
				{
					if (Grid->IsDiggableCell(Center + Side * Steps))
					{
						BestSteps = Steps;
						Best = FVector(Side.X, Side.Y, 0.0);
						break;
					}
				}
			}
			return Best;
		}
	}

	/**
	 * rr.Debug.Move <WorldYaw|rock|off> [Seconds=3] [aimaway]: holds a full move input for the player miner (world yaw 0 = +X,
	 * 90 = +Y), or toward the nearest diggable block in its row or column ("rock"); "aimaway" also fixes the aim (rr.Debug.Aim) to the
	 * opposite yaw, so the miner backs into the rock. Visual checks only.
	 */
	FAutoConsoleCommand MoveCommand(
		TEXT("rr.Debug.Move"),
		TEXT("rr.Debug.Move <WorldYaw|rock|off> [Seconds=3] [aimaway]: holds a full move input for the player miner toward that world yaw, or toward the nearest diggable block in its row or column; aimaway fixes the aim the opposite way (backing into rock, visual checks)."),
		FConsoleCommandWithArgsDelegate::CreateLambda([](const TArray<FString>& Args)
		{
			Stop();
			ARRMiner* Miner = FindPlayerMiner();
			if (Args.Num() == 0 || Args[0].Equals(TEXT("off"), ESearchCase::IgnoreCase) || Miner == nullptr)
			{
				UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.Move: off%s."), Miner ? TEXT("") : TEXT(" (no player miner)"));
				return;
			}
			MoveDirection = Args[0].Equals(TEXT("rock"), ESearchCase::IgnoreCase)
				? NearestRockAxis(Miner)
				: FRotator(0.0, FCString::Atof(*Args[0]), 0.0).Vector();
			if (MoveDirection.IsNearlyZero())
			{
				UE_LOG(LogRogueRigs, Warning, TEXT("rr.Debug.Move: no rock within 10 cells."));
				return;
			}
			RemainingSeconds = Args.Num() > 1 ? FCString::Atof(*Args[1]) : 3.f;
			const float Yaw = MoveDirection.Rotation().Yaw;
			if (Args.Num() > 2 && Args[2].Equals(TEXT("aimaway"), ESearchCase::IgnoreCase))
			{
				Miner->SetDebugAimOverride(Yaw + 180.f);
			}
			TickerHandle = FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateStatic(&TickMove));
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Debug.Move: yaw %.0f for %.1f s%s."), Yaw, RemainingSeconds, Args.Num() > 2 ? TEXT(", aim away") : TEXT(""));
		}),
		ECVF_Cheat);
}

#endif // !UE_BUILD_SHIPPING
