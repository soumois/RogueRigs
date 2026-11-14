// Rogue Rigs - automation tests of the run flow (RogueRigs.RunFlow.*: alert, pause, extraction) and the console objective (RogueRigs.Console.*: drop, marked rocks, hack, drain).

#include "CoreMinimal.h"
#include "Misc/AutomationTest.h"

#if WITH_DEV_AUTOMATION_TESTS

#include "AbilitySystemComponent.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Damage/RRGE_DamageFlat.h"
#include "Drone/RRDrone.h"
#include "Components/CapsuleComponent.h"
#include "Enemies/RRChaser.h"
#include "Enemies/RRHeavy.h"
#include "Enemies/RRShooter.h"
#include "HAL/IConsoleManager.h"
#include "Misc/ScopeExit.h"
#include "Upgrades/RRUpgradeComponent.h"
#include "FlowField/RREnemyMovementComponent.h"
#include "FlowField/RRFlowFieldSubsystem.h"
#include "GAS/RRGameplayTags.h"
#include "Objectives/RRBonusChest.h"
#include "Objectives/RRConsole.h"
#include "Objectives/RRLandingFootprint.h"
#include "Objectives/RRRunFlowSubsystem.h"
#include "Tests/RRTestEventRecorder.h"
#include "Tests/RRTestAccess.h"
#include "Tests/RRTestHarness.h"
#include "UObject/StrongObjectPtr.h"
#include "Weapons/RRAutoFireComponent.h"
#include "Weapons/RRWeapon.h"

namespace RRRunFlowTests
{
	/** Walkable start cell of the miner on arena_m1_fine (the fine cell of the legacy start (40, 40), the layout spawn). */
	const FIntPoint RunMinerCell = RRTestHarness::FineCell(FIntPoint(40, 40));

	/** Floor anchor cell of arena_m1_fine whose 2 x 2 footprint is open floor, rock (129, 115) 4.3 cells from the zone centre (125.5, 117.5); the zone centre is 5.70 cells from RunMinerCell, so inside the 7-cell zone. */
	const FIntPoint RunHackConsoleCell(125, 117);

	/** Zone radius of the console in cells, also its marking radius (objective-console, owner 2026-10-13: 7 of 67 uu); the test checks marks against it independently. */
	constexpr int32 RunZoneRadiusCells = 7;

	/** Grid, miner (weapons stopped) and run flow of a test world. */
	struct FRunSetup
	{
		ARRArenaGrid* Grid = nullptr;
		ARRMiner* Miner = nullptr;
		URRRunFlowSubsystem* RunFlow = nullptr;
	};

	/** Spawns the grid and the miner on Cell, stops its weapons and sets the run flow to the default config with Seed. */
	bool SetUpRun(FAutomationTestBase& Test, const RRTestHarness::FTestWorld& TestWorld, FRunSetup& Out, FIntPoint Cell = RunMinerCell, int32 Seed = 20261003)
	{
		Out.Grid = RRTestHarness::SpawnFineGrid(Test, TestWorld);
		Out.Miner = Out.Grid ? RRTestHarness::SpawnMiner(Test, TestWorld, Out.Grid, Cell) : nullptr;
		Out.RunFlow = TestWorld.Get()->GetSubsystem<URRRunFlowSubsystem>();
		if (!Out.Miner || !Test.TestNotNull(TEXT("run flow subsystem"), Out.RunFlow))
		{
			return false;
		}
		for (ARRWeapon* Weapon : Out.Miner->GetWeapons())
		{
			if (IsValid(Weapon) && Weapon->GetAutoFireComponent())
			{
				Weapon->GetAutoFireComponent()->StopFiring();
			}
		}
		Out.RunFlow->SetConfig(FRRRunFlowConfig());
		Out.RunFlow->SetRandomSeed(Seed);
		return true;
	}

	/** Ticks until the run flow has a console (at most MaxFrames). Returns the frames ticked, -1 on timeout. */
	int32 TickUntilConsole(const RRTestHarness::FTestWorld& TestWorld, const URRRunFlowSubsystem* RunFlow, int32 MaxFrames)
	{
		for (int32 Frame = 1; Frame <= MaxFrames; ++Frame)
		{
			TestWorld.Tick();
			if (RunFlow->GetConsole())
			{
				return Frame;
			}
		}
		return -1;
	}

	// Protected-member accessors: Tests/RRTestAccess.h.
	using namespace RRTestAccess;

	/** True for the block types a console marks by default. */
	bool IsMarkableType(ERRCellType Type)
	{
		return Type == ERRCellType::Rock || Type == ERRCellType::Ore || Type == ERRCellType::HealOre || Type == ERRCellType::SpecialOre;
	}
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRunFlowAlertTest, "RogueRigs.RunFlow.AlertFromTimeAndKills",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRunFlowAlertTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	FTestWorld TestWorld(TEXT("RRRunFlowAlertWorld"));
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	URRRunFlowSubsystem* RunFlow = Setup.RunFlow;
	const FRRRunFlowConfig& Config = RunFlow->GetConfig();
	TestEqual(TEXT("fill 240 s"), Config.AlertFillSeconds, 240.f);
	TestEqual(TEXT("kill 0.5 s"), Config.KillAlertSeconds, 0.5f);
	TestEqual(TEXT("console at 0.4"), Config.ConsoleAlertThreshold, 0.4f);
	TestEqual(TEXT("console 36 cells min (12 of 200 uu)"), Config.ConsoleMinDistanceCells, 36.f);
	TestEqual(TEXT("console 60 cells max (20 of 200 uu)"), Config.ConsoleMaxDistanceCells, 60.f);
	TestEqual(TEXT("alert starts at 0"), RunFlow->GetAlert(), 0.f);

	// Time alone: 60 frames = 1 s of alert.
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNearlyEqual(TEXT("1 s after 60 frames"), RunFlow->GetAlertSeconds(), 1.f, 1e-3f);
	TestNearlyEqual(TEXT("alert = 1 / 240"), RunFlow->GetAlert(), 1.f / 240.f, 1e-5f);
	TestEqual(TEXT("filling"), RunFlow->GetPhase(), ERRRunPhase::Filling);

	// A real kill: a chaser killed by a flat hit from the miner adds 0.5 s.
	UClass* ChaserClass = ARRChaser::StaticClass();
	ARRChaser* Chaser = TestWorld.Spawn<ARRChaser>(ChaserClass, Setup.Grid->GetCellCenter(133, 124) + FVector(0.f, 0.f, 100.f));
	if (!TestNotNull(TEXT("chaser spawned"), Chaser))
	{
		return false;
	}
	Chaser->GetEnemyMovement()->SetMovementEnabled(false);
	const float BeforeKill = RunFlow->GetAlertSeconds();
	UAbilitySystemComponent* MinerASC = Setup.Miner->GetAbilitySystemComponent();
	FGameplayEffectSpecHandle Spec = MinerASC->MakeOutgoingSpec(URRGE_DamageFlat::StaticClass(), 1.f, MinerASC->MakeEffectContext());
	Spec.Data->SetSetByCallerMagnitude(RRGameplayTags::Data_Damage, 1000.f);
	MinerASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, Chaser->GetAbilitySystemComponent());
	TestTrue(TEXT("chaser dead"), Chaser->IsDead());
	TestEqual(TEXT("one kill"), RunFlow->GetKillCount(), 1);
	TestNearlyEqual(TEXT("kill adds 0.5 s"), RunFlow->GetAlertSeconds() - BeforeKill, 0.5f, 1e-4f);

	// A self-instigated death (kamikaze fuse) is not a kill.
	RunFlow->NotifyEnemyKilled(Chaser, Chaser);
	TestEqual(TEXT("own fuse: no kill"), RunFlow->GetKillCount(), 1);
	TestNearlyEqual(TEXT("own fuse: no alert"), RunFlow->GetAlertSeconds() - BeforeKill, 0.5f, 1e-4f);

	// A kill never jumps over the console threshold; the console drops on the next tick.
	RunFlow->SetAlert(0.399f);
	RunFlow->NotifyEnemyKilled(nullptr, nullptr);
	TestNearlyEqual(TEXT("kill clamped to the threshold"), RunFlow->GetAlert(), 0.4f, 1e-6f);
	TestNull(TEXT("no console before the tick"), RunFlow->GetConsole());
	TestWorld.Tick();
	TestNotNull(TEXT("console dropped on the next tick"), RunFlow->GetConsole());
	TestEqual(TEXT("objective pending"), RunFlow->GetPhase(), ERRRunPhase::ObjectivePending);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRunFlowPauseTest, "RogueRigs.RunFlow.PausedWhileConsolePending",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRunFlowPauseTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	FTestWorld TestWorld(TEXT("RRRunFlowPauseWorld"));
	TStrongObjectPtr<URRTestEventRecorder> Recorder(NewObject<URRTestEventRecorder>());
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	URRRunFlowSubsystem* RunFlow = Setup.RunFlow;
	RunFlow->OnExtractionReady.AddDynamic(Recorder.Get(), &URRTestEventRecorder::HandleExtractionReady);

	// 0.399 -> 0.4 takes 0.24 s of fill time (14.4 frames).
	RunFlow->SetAlert(0.399f);
	const int32 DropFrame = TickUntilConsole(TestWorld, RunFlow, 60);
	TestTrue(TEXT("console dropped within 15 frames"), DropFrame >= 14 && DropFrame <= 16);
	ARRConsole* Console = RunFlow->GetConsole();
	if (!TestNotNull(TEXT("console"), Console))
	{
		return false;
	}
	TestNearlyEqual(TEXT("alert clamped at 0.4"), RunFlow->GetAlert(), 0.4f, 1e-6f);
	TestTrue(TEXT("objective pending"), RunFlow->HasPendingObjective());

	// Paused: neither time nor kills move the bar.
	for (int32 Frame = 0; Frame < 120; ++Frame)
	{
		TestWorld.Tick();
	}
	RunFlow->NotifyEnemyKilled(nullptr, nullptr);
	TestNearlyEqual(TEXT("paused 2 s and a kill: still 0.4"), RunFlow->GetAlert(), 0.4f, 1e-6f);
	TestEqual(TEXT("the kill is still counted"), RunFlow->GetKillCount(), 1);

	// Completion unpauses: 60 frames later the bar moved 1 s.
	Console->ForceComplete();
	TestTrue(TEXT("console complete"), Console->IsComplete());
	TestFalse(TEXT("nothing pending"), RunFlow->HasPendingObjective());
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNearlyEqual(TEXT("alert resumed: 96 + 1 s"), RunFlow->GetAlertSeconds(), 97.f, 1e-3f);
	TestEqual(TEXT("filling again"), RunFlow->GetPhase(), ERRRunPhase::Filling);

	// Full bar with nothing pending: extraction ready once.
	RunFlow->SetAlert(0.999f);
	int32 ReadyFrame = -1;
	for (int32 Frame = 1; Frame <= 60 && ReadyFrame < 0; ++Frame)
	{
		TestWorld.Tick();
		if (RunFlow->IsExtractionReady())
		{
			ReadyFrame = Frame;
		}
	}
	TestTrue(TEXT("extraction ready within 15 frames"), ReadyFrame >= 14 && ReadyFrame <= 16);
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("extraction event once"), Recorder->GetExtractionReadyCount(), 1);
	TestEqual(TEXT("phase extraction ready"), RunFlow->GetPhase(), ERRRunPhase::ExtractionReady);
	TestEqual(TEXT("alert 1"), RunFlow->GetAlert(), 1.f);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRunFlowExtractionWaitsTest, "RogueRigs.RunFlow.ExtractionWaitsForObjective",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRunFlowExtractionWaitsTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	FTestWorld TestWorld(TEXT("RRRunFlowExtractionWorld"));
	TStrongObjectPtr<URRTestEventRecorder> Recorder(NewObject<URRTestEventRecorder>());
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	URRRunFlowSubsystem* RunFlow = Setup.RunFlow;
	RunFlow->OnExtractionReady.AddDynamic(Recorder.Get(), &URRTestEventRecorder::HandleExtractionReady);
	RunFlow->SetAlert(0.399f);
	if (!TestTrue(TEXT("console dropped"), TickUntilConsole(TestWorld, RunFlow, 60) > 0))
	{
		return false;
	}

	// Bar forced full while the console is pending: no extraction.
	RunFlow->SetAlert(1.f);
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestFalse(TEXT("no extraction while the console is pending"), RunFlow->IsExtractionReady());
	TestEqual(TEXT("no extraction event"), Recorder->GetExtractionReadyCount(), 0);
	TestEqual(TEXT("still pending"), RunFlow->GetPhase(), ERRRunPhase::ObjectivePending);

	RunFlow->GetConsole()->ForceComplete();
	TestWorld.Tick();
	TestTrue(TEXT("extraction once the console is hacked"), RunFlow->IsExtractionReady());
	TestEqual(TEXT("extraction event once"), Recorder->GetExtractionReadyCount(), 1);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRConsoleDropTest, "RogueRigs.Console.DropPlacementAndMarks",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRConsoleDropTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	const int32 Seeds[] = { 1, 20261003, 777 };
	for (const int32 Seed : Seeds)
	{
		FTestWorld TestWorld(TEXT("RRConsoleDropWorld"));
		FRunSetup Setup;
		if (!SetUpRun(*this, TestWorld, Setup, RunMinerCell, Seed))
		{
			return false;
		}
		ARRConsole* Console = Setup.RunFlow->SkipToConsole();
		if (!TestNotNull(*FString::Printf(TEXT("seed %d: console"), Seed), Console))
		{
			return false;
		}
		ARRArenaGrid* Grid = Setup.Grid;
		const FIntPoint Cell = Console->GetCell();
		const float Distance = FMath::Sqrt(static_cast<float>(FMath::Square(Cell.X - RunMinerCell.X) + FMath::Square(Cell.Y - RunMinerCell.Y)));
		AddInfo(FString::Printf(TEXT("seed %d: console on (%d, %d), %.2f cells, %d marked rocks."), Seed, Cell.X, Cell.Y, Distance, Console->GetMarkedRockCount()));
		TestEqual(*FString::Printf(TEXT("seed %d: floor cell"), Seed), Grid->GetCellType(Cell), ERRCellType::Floor);
		TestTrue(*FString::Printf(TEXT("seed %d: 36 to 60 cells away"), Seed), Distance >= 36.f && Distance <= 60.f);
		URRFlowFieldSubsystem* FlowField = TestWorld.Get()->GetSubsystem<URRFlowFieldSubsystem>();
		TestTrue(*FString::Printf(TEXT("seed %d: reachable"), Seed), FlowField && FlowField->GetCellDistance(Cell) >= 0);
		TestTrue(*FString::Printf(TEXT("seed %d: at the footprint centre"), Seed), Console->GetActorLocation().Equals(RRLandingFootprint::GetCenter(Grid, Cell, Console->GetFootprintCells()), 0.1));
		TArray<FIntPoint> FootprintCells;
		RRLandingFootprint::GetCells(Cell, Console->GetFootprintCells(), FootprintCells);
		TestEqual(*FString::Printf(TEXT("seed %d: 3 x 3 footprint (task-311-01)"), Seed), FootprintCells.Num(), 9);
		for (const FIntPoint& FootprintCell : FootprintCells)
		{
			TestTrue(*FString::Printf(TEXT("seed %d: footprint cell (%d, %d) is reachable floor"), Seed, FootprintCell.X, FootprintCell.Y),
				Grid->GetCellType(FootprintCell) == ERRCellType::Floor && FlowField && FlowField->GetCellDistance(FootprintCell) >= 0);
		}
		TestNearlyEqual(*FString::Printf(TEXT("seed %d: alert at 0.4"), Seed), Setup.RunFlow->GetAlert(), 0.4f, 1e-6f);

		// Marked = every rock-type block (Duskite deposits included) whose centre is within the 7-cell zone of the footprint centre
		// (the footprint centre: MinCell + (Size - 1) / 2 on X and Y, the anchor cell centre for the 3 x 3 footprint, task-311-01), nothing else.
		const FIntPoint RunFootprint = Console->GetFootprintCells();
		const FIntPoint RunMinCell = RRLandingFootprint::GetMinCell(Cell, RunFootprint);
		const double CentreDX = RunMinCell.X + 0.5 * (RunFootprint.X - 1) - Cell.X;
		const double CentreDY = RunMinCell.Y + 0.5 * (RunFootprint.Y - 1) - Cell.Y;
		int32 Expected = 0;
		int32 DepositMarked = 0;
		const int32 Scan = RunZoneRadiusCells + 2;
		for (int32 DY = -Scan; DY <= Scan; ++DY)
		{
			for (int32 DX = -Scan; DX <= Scan; ++DX)
			{
				const FIntPoint Near(Cell.X + DX, Cell.Y + DY);
				const double OffsetX = DX - CentreDX;
				const double OffsetY = DY - CentreDY;
				const bool bShouldMark = OffsetX * OffsetX + OffsetY * OffsetY <= RunZoneRadiusCells * RunZoneRadiusCells && IsMarkableType(Grid->GetCellType(Near));
				DepositMarked += bShouldMark && Grid->IsTableDepositCell(Near) ? 1 : 0;
				Expected += bShouldMark ? 1 : 0;
				TestEqual(*FString::Printf(TEXT("seed %d: (%d, %d) marked"), Seed, Near.X, Near.Y), Grid->IsCellMarked(Near), bShouldMark);
				// Outline data: on the per-cell rendering instance when there is one (ore crystals, task-230-08), and on the marked
				// quadrant of the 4 corner rock pieces of every marked cell (task-230-08).
				if (bShouldMark && RRRunFlowTests::FGridAccess::CellComponent(Grid, Near))
				{
					TestEqual(*FString::Printf(TEXT("seed %d: (%d, %d) outline data"), Seed, Near.X, Near.Y), RRRunFlowTests::FGridAccess::GetMarkedData(Grid, Near), 1.f);
				}
				if (bShouldMark)
				{
					TestEqual(*FString::Printf(TEXT("seed %d: (%d, %d) piece outline data"), Seed, Near.X, Near.Y), RRRunFlowTests::FGridAccess::GetPieceMarkedData(Grid, Near), 1.f);
				}
			}
		}
		AddInfo(FString::Printf(TEXT("seed %d: %d marked Duskite deposit block(s)."), Seed, DepositMarked));
		TestEqual(*FString::Printf(TEXT("seed %d: marked count"), Seed), Console->GetMarkedRockCount(), Expected);
		TestEqual(*FString::Printf(TEXT("seed %d: grid marked count"), Seed), Grid->GetMarkedCells().Num(), Expected);
		TestTrue(*FString::Printf(TEXT("seed %d: rocks to clear (cells with rocks preferred)"), Seed), Expected > 0);
		TestEqual(*FString::Printf(TEXT("seed %d: locked"), Seed), Console->GetConsoleState(), ERRConsoleState::Locked);

		// A second skip returns the same console.
		TestTrue(*FString::Printf(TEXT("seed %d: one console"), Seed), Setup.RunFlow->SkipToConsole() == Console);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRConsoleHackTest, "RogueRigs.Console.HackRules",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRConsoleHackTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	FTestWorld TestWorld(TEXT("RRConsoleHackWorld"));
	TStrongObjectPtr<URRTestEventRecorder> Recorder(NewObject<URRTestEventRecorder>());
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	Setup.RunFlow->SetRunFlowEnabled(false);
	ARRArenaGrid* Grid = Setup.Grid;
	ARRMiner* Miner = Setup.Miner;
	ARRDrone* Drone = Miner->GetDrone();
	if (!TestNotNull(TEXT("drone"), Drone))
	{
		return false;
	}

	ARRConsole* Console = TestWorld.Spawn<ARRConsole>(ARRConsole::StaticClass(), Grid->GetCellCenter(RunHackConsoleCell.X, RunHackConsoleCell.Y));
	if (!TestNotNull(TEXT("console spawned"), Console))
	{
		return false;
	}
	Console->OnConsoleStateChanged.AddDynamic(Recorder.Get(), &URRTestEventRecorder::HandleConsoleStateChanged);
	Console->InitializeConsole(Grid, Miner, RunHackConsoleCell);
	TestEqual(TEXT("hack 10 s"), Console->GetHackDuration(), 10.f);
	TestEqual(TEXT("drain 5 %/s"), Console->GetDrainPerSecond(), 0.05f);
	TestEqual(TEXT("zone 7 cells"), Console->GetZoneRadius(), 7.f * Grid->GetCellSize());
	TestTrue(TEXT("rock (129, 115) marked"), Grid->IsCellMarked(FineRockCell));
	const TArray<FIntPoint> Marked = Console->GetMarkedRocks();
	AddInfo(FString::Printf(TEXT("%d marked rocks around (125, 117)."), Marked.Num()));
	if (!TestTrue(TEXT("rocks marked"), Marked.Num() > 0))
	{
		return false;
	}

	// Locked: the miner is in the zone but the drone does not hack.
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("miner in the zone"), Console->IsMinerInZone());
	TestEqual(TEXT("locked"), Console->GetConsoleState(), ERRConsoleState::Locked);
	TestTrue(TEXT("drone not hacking while locked"), Drone->GetState() != ERRDroneState::Hack);
	TestEqual(TEXT("no progress while locked"), Console->GetHackProgress(), 0.f);

	// Clearing the rocks: the count follows, the marks leave the grid.
	for (int32 Index = 0; Index < Marked.Num() - 1; ++Index)
	{
		Grid->DestroyCell(Marked[Index], ERRTerrainDamageSource::Drone);
		TestFalse(TEXT("destroyed rock unmarked"), Grid->IsCellMarked(Marked[Index]));
	}
	TestWorld.Tick();
	TestEqual(TEXT("one marked rock left"), Console->GetMarkedRockCount(), 1);
	TestEqual(TEXT("still locked"), Console->GetConsoleState(), ERRConsoleState::Locked);
	Grid->DestroyCell(Marked.Last(), ERRTerrainDamageSource::Drone);
	TestWorld.Tick();
	TestEqual(TEXT("no marked rock left"), Console->GetMarkedRockCount(), 0);
	TestEqual(TEXT("hacking"), Console->GetConsoleState(), ERRConsoleState::Hacking);
	TestEqual(TEXT("drone in Hack"), Drone->GetState(), ERRDroneState::Hack);
	TestTrue(TEXT("drone linked to the console"), Drone->GetHackTarget() == Console);

	// One target at a time, no dig meanwhile.
	TestFalse(TEXT("no dig while hacking"), Drone->RequestArcDig(Grid, FVector::ForwardVector));
	TestFalse(TEXT("no second hack target"), Drone->StartHack(Grid));
	TestEqual(TEXT("still in Hack"), Drone->GetState(), ERRDroneState::Hack);

	// 300 frames of hacking (the first was the frame the rocks cleared) = 5 s = half the gauge.
	for (int32 Frame = 1; Frame < 300; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNearlyEqual(TEXT("half after 5 s"), Console->GetHackProgress(), 0.5f, 0.002f);

	// Miner leaves: the drone follows him, progress drains 5 %/s.
	const FVector InZone = Miner->GetActorLocation();
	Miner->SetActorLocation(InZone + FVector(0.f, 8.f * Grid->GetCellSize(), 0.f));
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestFalse(TEXT("miner out of the zone"), Console->IsMinerInZone());
	TestEqual(TEXT("idle"), Console->GetConsoleState(), ERRConsoleState::Idle);
	TestEqual(TEXT("drone back to Orbit"), Drone->GetState(), ERRDroneState::Orbit);
	TestNull(TEXT("drone unlinked"), Drone->GetHackTarget());
	TestNearlyEqual(TEXT("drained 5 % in 1 s"), Console->GetHackProgress(), 0.45f, 0.002f);

	// Back in: 0.55 of the gauge left = 5.5 s = 330 frames.
	Miner->SetActorLocation(InZone);
	int32 CompleteFrame = -1;
	for (int32 Frame = 1; Frame <= 800 && CompleteFrame < 0; ++Frame)
	{
		TestWorld.Tick();
		if (Console->IsComplete())
		{
			CompleteFrame = Frame;
		}
	}
	AddInfo(FString::Printf(TEXT("complete %d frames after coming back."), CompleteFrame));
	TestTrue(TEXT("complete after 330 frames (+-2)"), FMath::Abs(CompleteFrame - 330) <= 2);
	TestEqual(TEXT("progress 1"), Console->GetHackProgress(), 1.f);
	TestEqual(TEXT("drone released"), Drone->GetState(), ERRDroneState::Orbit);
	for (int32 Frame = 0; Frame < 30; ++Frame)
	{
		TestWorld.Tick();
	}
	TestEqual(TEXT("complete is final"), Console->GetConsoleState(), ERRConsoleState::Complete);
	TestEqual(TEXT("drone stays free"), Drone->GetState(), ERRDroneState::Orbit);

	const TArray<ERRConsoleState> ExpectedStates = { ERRConsoleState::Locked, ERRConsoleState::Hacking, ERRConsoleState::Idle, ERRConsoleState::Hacking, ERRConsoleState::Complete };
	TestTrue(TEXT("state sequence Locked, Hacking, Idle, Hacking, Complete"), Recorder->GetConsoleStates() == ExpectedStates);
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRConsoleDroneAtDataSocketTest, "RogueRigs.Console.DroneAtDataSocket",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRConsoleDroneAtDataSocketTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	// Console (task-313-01, owner decision 13): the drone hovers HackSocketStandoff (70 uu) in front of the data socket, along
	// its facing (+Y in Mesh space), HackSocketHeightOffset (20 uu) above it. The bare C++ console has Mesh scale 1, so the
	// socket is the actor location + DataSocketOffset (12.5, 30, 46).
	{
		FTestWorld TestWorld(TEXT("RRConsoleDroneSocketWorld"));
		FRunSetup Setup;
		if (!SetUpRun(*this, TestWorld, Setup))
		{
			return false;
		}
		Setup.RunFlow->SetRunFlowEnabled(false);
		ARRArenaGrid* Grid = Setup.Grid;
		ARRDrone* Drone = Setup.Miner->GetDrone();
		ARRConsole* Console = TestWorld.Spawn<ARRConsole>(ARRConsole::StaticClass(), Grid->GetCellCenter(RunHackConsoleCell.X, RunHackConsoleCell.Y));
		if (!TestNotNull(TEXT("drone"), Drone) || !TestNotNull(TEXT("console spawned"), Console))
		{
			return false;
		}
		Console->InitializeConsole(Grid, Setup.Miner, RunHackConsoleCell);
		for (const FIntPoint& Cell : Console->GetMarkedRocks())
		{
			Grid->DestroyCell(Cell, ERRTerrainDamageSource::Drone);
		}
		FVector Socket;
		FVector Facing;
		TestTrue(TEXT("console has a data socket"), Console->GetHackDataSocket(Socket, Facing));
		TestTrue(TEXT("socket = location + offset at scale 1"), Socket.Equals(Console->GetActorLocation() + FVector(12.5, 30.0, 46.0), 0.01));
		TestTrue(TEXT("socket faces +Y"), Facing.Equals(FVector(0.0, 1.0, 0.0), 0.001));
		for (int32 Frame = 0; Frame < 180; ++Frame)
		{
			TestWorld.Tick();
		}
		TestEqual(TEXT("drone in Hack"), Drone->GetState(), ERRDroneState::Hack);
		const FVector Expected = Socket + Facing * 70.0 + FVector(0.0, 0.0, 20.0);
		const FVector DroneLocation = Drone->GetActorLocation();
		AddInfo(FString::Printf(TEXT("drone %s, expected hover %s"), *DroneLocation.ToString(), *Expected.ToString()));
		TestTrue(TEXT("drone in front of the socket (2D, 5 uu)"), FVector::Dist2D(DroneLocation, Expected) < 5.0);
		TestTrue(TEXT("drone at the socket height (5 uu)"), FMath::Abs(DroneLocation.Z - Expected.Z) < 5.0);
	}

	// Bonus chest: no data socket, the default hover HackHoverDistance (100 uu) from the chest toward the miner is unchanged.
	{
		FTestWorld TestWorld(TEXT("RRChestDroneSocketWorld"));
		FRunSetup Setup;
		if (!SetUpRun(*this, TestWorld, Setup))
		{
			return false;
		}
		Setup.RunFlow->SetRunFlowEnabled(false);
		ARRArenaGrid* Grid = Setup.Grid;
		ARRMiner* Miner = Setup.Miner;
		ARRDrone* Drone = Miner->GetDrone();
		const FVector ChestLocation = Grid->GetCellCenter(RunHackConsoleCell.X, RunHackConsoleCell.Y) + FVector(0.5 * Grid->GetCellSize(), 0.5 * Grid->GetCellSize(), 0.0);
		ARRBonusChest* Chest = TestWorld.Spawn<ARRBonusChest>(ARRBonusChest::StaticClass(), ChestLocation);
		if (!TestNotNull(TEXT("drone"), Drone) || !TestNotNull(TEXT("chest spawned"), Chest))
		{
			return false;
		}
		Chest->InitializeConsole(Grid, Miner, RunHackConsoleCell);
		FVector Socket;
		FVector Facing;
		TestFalse(TEXT("chest has no data socket"), Chest->GetHackDataSocket(Socket, Facing));
		for (int32 Frame = 0; Frame < 180; ++Frame)
		{
			TestWorld.Tick();
		}
		if (!TestEqual(TEXT("drone in Hack on the chest"), Drone->GetState(), ERRDroneState::Hack))
		{
			return false;
		}
		const double Distance = FVector::Dist2D(Drone->GetActorLocation(), Chest->GetActorLocation());
		const FVector ToDrone = (Drone->GetActorLocation() - Chest->GetActorLocation()).GetSafeNormal2D();
		const FVector ToMiner = (Miner->GetActorLocation() - Chest->GetActorLocation()).GetSafeNormal2D();
		AddInfo(FString::Printf(TEXT("chest hover %.1f uu from the chest, dot toward the miner %.3f"), Distance, ToDrone | ToMiner));
		TestTrue(TEXT("chest hover 100 uu from the chest (5 uu)"), FMath::Abs(Distance - 100.0) < 5.0);
		TestTrue(TEXT("chest hover toward the miner"), (ToDrone | ToMiner) > 0.99);
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRunFlowEliteTest, "RogueRigs.RunFlow.EliteObjective",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRunFlowEliteTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	// task-555: an elite level (forced here, the test world has no run) has the elite at 0.8 instead of the console at 0.4.
	IConsoleVariable* Force = IConsoleManager::Get().FindConsoleVariable(TEXT("rr.Elite.Force"));
	if (!TestNotNull(TEXT("rr.Elite.Force"), Force))
	{
		return false;
	}
	const int32 PreviousForce = Force->GetInt();
	Force->Set(1, ECVF_SetByConsole);
	ON_SCOPE_EXIT { Force->Set(PreviousForce, ECVF_SetByConsole); };
	// task-556: the draw picks the heavy or the shooter; this test checks the heavy.
	IConsoleVariable* Kind = IConsoleManager::Get().FindConsoleVariable(TEXT("rr.Elite.Kind"));
	if (!TestNotNull(TEXT("rr.Elite.Kind"), Kind))
	{
		return false;
	}
	const int32 PreviousKind = Kind->GetInt();
	Kind->Set(0, ECVF_SetByConsole);
	ON_SCOPE_EXIT { Kind->Set(PreviousKind, ECVF_SetByConsole); };

	FTestWorld TestWorld(TEXT("RRRunFlowEliteWorld"));
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	URRRunFlowSubsystem* RunFlow = Setup.RunFlow;
	const FRRRunFlowConfig& Config = RunFlow->GetConfig();
	TestTrue(TEXT("elite levels 2 and 4"), Config.EliteLevels == TArray<int32>({ 2, 4 }));
	TestEqual(TEXT("elite at 0.8"), Config.EliteAlertThreshold, 0.8f);
	if (!TestEqual(TEXT("two elite kinds (heavy, shooter)"), Config.EliteKinds.Num(), 2))
	{
		return false;
	}
	TestTrue(TEXT("elite objective"), RunFlow->IsEliteObjective());
	const TArray<FRRAlertBarEvent>& Icons = RunFlow->GetAlertBarEvents();
	TestTrue(TEXT("first icon is the elite at 0.8"), Icons.Num() > 0 && Icons[0].Type == ERRAlertBarEventType::Elite && FMath::IsNearlyEqual(Icons[0].Position, 0.8f));

	// The bar passes 0.4 (no console) and stops at 0.8 with the elite.
	RunFlow->SetAlert(0.799f);
	ARREnemy* Elite = nullptr;
	for (int32 Frame = 0; Frame < 60 && !Elite; ++Frame)
	{
		TestWorld.Tick();
		Elite = RunFlow->GetElite();
	}
	if (!TestNotNull(TEXT("elite arrived"), Elite))
	{
		return false;
	}
	TestNull(TEXT("no console"), RunFlow->GetConsole());
	TestNearlyEqual(TEXT("alert clamped at 0.8"), RunFlow->GetAlert(), 0.8f, 1e-6f);
	TestTrue(TEXT("objective pending"), RunFlow->HasPendingObjective());
	TestTrue(TEXT("a heavy"), Elite->IsA<ARRHeavy>());
	TestTrue(TEXT("elite flag"), Elite->IsElite());
	TestEqual(TEXT("health 6000"), Elite->GetMaxHealth(), 6000.f);
	TestEqual(TEXT("immune to knockback"), Elite->GetKnockbackResistance(), 1.f);
	FRREnemyStatsRow HeavyRow;
	ARREnemy::LoadStatsRow(TEXT("Heavy"), HeavyRow);
	TestNearlyEqual(TEXT("slam radius x1.5"), Cast<ARRHeavy>(Elite)->GetSlamRadius(), HeavyRow.AttackRange * 1.5f, 0.01f);
	TestEqual(TEXT("damage unchanged"), Elite->GetStats().Damage, HeavyRow.Damage);
	TestEqual(TEXT("root capsule unchanged (24 uu)"), Elite->GetCapsuleComponent()->GetUnscaledCapsuleRadius(), 24.f);
	TestEqual(TEXT("visual scale 1.5"), Elite->GetEliteVisualScale(), 1.5f);
	ERRLocatorTarget Target;
	FVector TargetLocation;
	TestTrue(TEXT("locator on the elite"), RunFlow->GetLocatorTarget(Target, TargetLocation) && Target == ERRLocatorTarget::Elite);
	float Health = 0.f;
	float MaxHealth = 0.f;
	TestTrue(TEXT("elite health readable"), RunFlow->GetEliteHealth(Health, MaxHealth) && Health == 6000.f && MaxHealth == 6000.f);
	TestEqual(TEXT("name ELITE HEAVY"), RunFlow->GetEliteDisplayName().ToString(), FString(TEXT("ELITE HEAVY")));

	// Paused while it lives.
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestNearlyEqual(TEXT("paused 1 s: still 0.8"), RunFlow->GetAlert(), 0.8f, 1e-6f);

	// Killed: the bar resumes and the open chest drops with the elite rarity source.
	UAbilitySystemComponent* MinerASC = Setup.Miner->GetAbilitySystemComponent();
	FGameplayEffectSpecHandle Spec = MinerASC->MakeOutgoingSpec(URRGE_DamageFlat::StaticClass(), 1.f, MinerASC->MakeEffectContext());
	Spec.Data->SetSetByCallerMagnitude(RRGameplayTags::Data_Damage, 100000.f);
	MinerASC->ApplyGameplayEffectSpecToTarget(*Spec.Data, Elite->GetAbilitySystemComponent());
	TestTrue(TEXT("elite dead"), Elite->IsDead());
	TestWorld.Tick();
	TestEqual(TEXT("elite killed"), RunFlow->GetEliteState(), ERREliteState::Killed);
	TestFalse(TEXT("nothing pending"), RunFlow->HasPendingObjective());
	TestNull(TEXT("no living elite"), RunFlow->GetElite());
	ARRBonusChest* Chest = RunFlow->GetEliteChest();
	if (!TestNotNull(TEXT("elite chest"), Chest))
	{
		return false;
	}
	TestTrue(TEXT("chest open"), Chest->IsComplete());
	TestEqual(TEXT("elite rarity source"), Chest->GetRewardSource(), ERRUpgradeSource::Elite);
	TestTrue(TEXT("chest away from the miner's chest icon"), RunFlow->GetBonusChest() != Chest);
	for (int32 Frame = 0; Frame < 60; ++Frame)
	{
		TestWorld.Tick();
	}
	TestTrue(TEXT("reward granted at the lid opening"), Chest->WasRewardGranted());
	TestEqual(TEXT("5 ore chunks"), Chest->GetOreChunkCount(), 5);
	TestTrue(TEXT("alert resumed"), RunFlow->GetAlert() > 0.8f);
	const TArray<FRRAlertBarEvent>& DoneIcons = RunFlow->GetAlertBarEvents();
	TestTrue(TEXT("elite icon done"), DoneIcons.Num() > 0 && DoneIcons[0].Type == ERRAlertBarEventType::Elite && DoneIcons[0].bDone);

	// Elite rarity weights: purple 75, yellow 25 at luck 0.
	if (const URRUpgradeComponent* Upgrades = Setup.Miner->FindComponentByClass<URRUpgradeComponent>())
	{
		const TArray<float> Weights = Upgrades->GetTierWeights(0.f, ERRUpgradeSource::Elite);
		TestTrue(TEXT("elite weights 0, 0, 0, 0.75, 0.25"), Weights.Num() == 5 && Weights[0] == 0.f && Weights[1] == 0.f && Weights[2] == 0.f
			&& FMath::IsNearlyEqual(Weights[3], 0.75f) && FMath::IsNearlyEqual(Weights[4], 0.25f));
	}
	return true;
}

IMPLEMENT_SIMPLE_AUTOMATION_TEST(FRRRunFlowEliteShooterTest, "RogueRigs.RunFlow.EliteShooterKind",
	EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FRRRunFlowEliteShooterTest::RunTest(const FString& Parameters)
{
	using namespace RRTestHarness;
	using namespace RRRunFlowTests;

	// task-556: the second elite kind is the shooter, same health and scale rule, named ELITE SHOOTER; the draw reaches both kinds.
	IConsoleVariable* Force = IConsoleManager::Get().FindConsoleVariable(TEXT("rr.Elite.Force"));
	IConsoleVariable* Kind = IConsoleManager::Get().FindConsoleVariable(TEXT("rr.Elite.Kind"));
	if (!TestNotNull(TEXT("rr.Elite.Force"), Force) || !TestNotNull(TEXT("rr.Elite.Kind"), Kind))
	{
		return false;
	}
	const int32 PreviousForce = Force->GetInt();
	const int32 PreviousKind = Kind->GetInt();
	Force->Set(1, ECVF_SetByConsole);
	Kind->Set(1, ECVF_SetByConsole);
	ON_SCOPE_EXIT
	{
		Force->Set(PreviousForce, ECVF_SetByConsole);
		Kind->Set(PreviousKind, ECVF_SetByConsole);
	};

	FTestWorld TestWorld(TEXT("RRRunFlowEliteShooterWorld"));
	FRunSetup Setup;
	if (!SetUpRun(*this, TestWorld, Setup))
	{
		return false;
	}
	URRRunFlowSubsystem* RunFlow = Setup.RunFlow;
	const FRRRunFlowConfig& Config = RunFlow->GetConfig();
	if (!TestEqual(TEXT("two elite kinds"), Config.EliteKinds.Num(), 2))
	{
		return false;
	}
	TestTrue(TEXT("kind 0 is the heavy"), Config.EliteKinds[0].EnemyClass == ARRHeavy::StaticClass());
	TestTrue(TEXT("kind 1 is the shooter"), Config.EliteKinds[1].EnemyClass == ARRShooter::StaticClass());
	TestEqual(TEXT("same health as the heavy"), Config.EliteKinds[1].MaxHealth, Config.EliteKinds[0].MaxHealth);

	RunFlow->SetAlert(0.799f);
	ARREnemy* Elite = nullptr;
	for (int32 Frame = 0; Frame < 60 && !Elite; ++Frame)
	{
		TestWorld.Tick();
		Elite = RunFlow->GetElite();
	}
	if (!TestNotNull(TEXT("elite arrived"), Elite))
	{
		return false;
	}
	TestTrue(TEXT("a shooter"), Elite->IsA<ARRShooter>());
	TestTrue(TEXT("elite flag"), Elite->IsElite());
	TestEqual(TEXT("health 6000"), Elite->GetMaxHealth(), 6000.f);
	TestEqual(TEXT("immune to knockback"), Elite->GetKnockbackResistance(), 1.f);
	TestEqual(TEXT("visual scale 1.5"), Elite->GetEliteVisualScale(), 1.5f);
	TestEqual(TEXT("root capsule unchanged (terrain radius 24 uu, like the heavy)"), Elite->GetCapsuleComponent()->GetUnscaledCapsuleRadius(), 24.f);
	FRREnemyStatsRow ShooterRow;
	ARREnemy::LoadStatsRow(TEXT("Shooter"), ShooterRow);
	TestEqual(TEXT("firing range unchanged"), Elite->GetStats().AttackRange, ShooterRow.AttackRange);
	TestEqual(TEXT("damage unchanged"), Elite->GetStats().Damage, ShooterRow.Damage);
	TestEqual(TEXT("name ELITE SHOOTER"), RunFlow->GetEliteDisplayName().ToString(), FString(TEXT("ELITE SHOOTER")));
	TestNearlyEqual(TEXT("alert paused at 0.8"), RunFlow->GetAlert(), 0.8f, 1e-6f);

	// The random draw (rr.Elite.Kind -1) reaches both kinds: the same RandRange over the two entries.
	FRandomStream Stream(556);
	bool bDrawn[2] = { false, false };
	for (int32 Draw = 0; Draw < 64; ++Draw)
	{
		bDrawn[Stream.RandRange(0, Config.EliteKinds.Num() - 1)] = true;
	}
	TestTrue(TEXT("random draw reaches the heavy and the shooter"), bDrawn[0] && bDrawn[1]);
	return true;
}

#endif // WITH_DEV_AUTOMATION_TESTS
