// Rogue Rigs - elite debug commands (task-555): spawn the elite now, set its health. The level choice is the rr.Elite.Force variable (RRRunFlowSubsystem.cpp).

#include "CoreMinimal.h"
#include "Engine/World.h"
#include "HAL/IConsoleManager.h"
#include "Enemies/RREnemy.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "RogueRigs.h"

#if !UE_BUILD_SHIPPING

namespace RREliteDebug
{
	/** rr.Elite.Skip: on an elite level (or with rr.Elite.Force 1), the alert jumps to the elite threshold and the elite spawns now. */
	static void Skip(const TArray<FString>& Args, UWorld* World)
	{
		URRRunFlowSubsystem* RunFlow = World ? World->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
		const ARREnemy* Elite = RunFlow ? RunFlow->SkipToElite() : nullptr;
		UE_LOG(LogRogueRigs, Log, TEXT("rr.Elite.Skip: %s."), Elite ? *FString::Printf(TEXT("elite %s at %s"), *Elite->GetName(), *Elite->GetActorLocation().ToCompactString())
			: TEXT("refused (no run flow, console level, or no cell)"));
	}

	/** rr.Elite.Health <fraction>: sets the living elite's health to that fraction of its maximum (default 0.1). */
	static void Health(const TArray<FString>& Args, UWorld* World)
	{
		URRRunFlowSubsystem* RunFlow = World ? World->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
		const float Fraction = Args.Num() > 0 ? FCString::Atof(*Args[0]) : 0.1f;
		const bool bDone = RunFlow && RunFlow->SetEliteHealthFraction(Fraction);
		UE_LOG(LogRogueRigs, Log, TEXT("rr.Elite.Health %.2f: %s."), Fraction, bDone ? TEXT("set") : TEXT("refused (no living elite)"));
	}

	/** rr.Elite.Place <X> <Y>: teleports the living elite to world X, Y (its height kept), for visual checks (task-556 lob capture). */
	static void Place(const TArray<FString>& Args, UWorld* World)
	{
		URRRunFlowSubsystem* RunFlow = World ? World->GetSubsystem<URRRunFlowSubsystem>() : nullptr;
		ARREnemy* Elite = RunFlow ? RunFlow->GetElite() : nullptr;
		if (!Elite || Args.Num() < 2)
		{
			UE_LOG(LogRogueRigs, Log, TEXT("rr.Elite.Place: refused (no living elite or missing X Y)."));
			return;
		}
		const FVector Location(FCString::Atof(*Args[0]), FCString::Atof(*Args[1]), Elite->GetActorLocation().Z);
		Elite->SetActorLocation(Location, false, nullptr, ETeleportType::TeleportPhysics);
		UE_LOG(LogRogueRigs, Log, TEXT("rr.Elite.Place: %s at %s."), *Elite->GetName(), *Elite->GetActorLocation().ToCompactString());
	}

	static FAutoConsoleCommandWithWorldAndArgs PlaceCommand(TEXT("rr.Elite.Place"),
		TEXT("rr.Elite.Place <X> <Y>: teleports the living elite to world X, Y, height kept (visual checks, task-556)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Place), ECVF_Cheat);

	static FAutoConsoleCommandWithWorldAndArgs SkipCommand(TEXT("rr.Elite.Skip"),
		TEXT("Elite level only (see rr.Elite.Force): the alert jumps to the elite threshold and the elite spawns now (task-555)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Skip), ECVF_Cheat);

	static FAutoConsoleCommandWithWorldAndArgs HealthCommand(TEXT("rr.Elite.Health"),
		TEXT("rr.Elite.Health <fraction 0..1>: sets the living elite's health to that fraction of its maximum (task-555)."),
		FConsoleCommandWithWorldAndArgsDelegate::CreateStatic(&Health), ECVF_Cheat);
}

#endif
